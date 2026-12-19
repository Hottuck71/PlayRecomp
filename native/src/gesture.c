/* Wii Remote motions for players without one: the keyboard, the mouse, and gamepads without motion sensors.

   Wii Play's games are played pointing, which the mouse, a stick or a gyro does as it is. Five also want the remote
   moved, and a key or button here makes that motion, worked out per game (disc.c says which one is being played):

     Pose Mii      twist the remote to spin the Mii: A and D (or the left and right arrows, a gamepad's left stick or
                   its bumpers) turn it, and it stays where it was turned to.
     Laser Hockey  twist the mallet: the same keys, springing back straight when let go.
     Billiards     hold B on the cue ball and move the remote back, then forward to strike: hold Space (a gamepad's
                   left bumper) to draw the cue back, longer for a harder shot, and let go to strike. It holds B too.
     Fishing       W and S reach the rod out over the pond and back; Space (the left bumper) pulls it up sharply.
     Charge!       the remote held sideways, like handlebars: up and down (or W and S) lean forward to run and back
                   to slow, left and right (or A and D) steer, Space (the left bumper) jumps.

   Everything is counted in video fields from what the player holds, so online every PC makes the same motion from
   the same inputs (net.c sends the result, not the keys). The accelerometer's axes: +x the remote's left side, +y
   from the tip to the base, +z out of its face; lying flat it reads (0, 0, 1 g). */
#include <math.h>
#include <string.h>
#include "gesture.h"

#define BTN_B 0x0004u
#define PI 3.14159265f

enum { NONE, CUE_BACK, CUE_STRIKE, PULL, JUMP };

static const char* const kGames[] = {"menu", "Shooting Range", "Find Mii", "Table Tennis", "Pose Mii", "Laser Hockey",
                                     "Billiards", "Fishing", "Charge!", "Tanks!"};
const char* game_name(int game) { return game >= 0 && game < GAME_COUNT ? kGames[game] : "?"; }

#define POSE_TURN (0.8f / 60.0f)  /* radians a field: the Mii spins four times as far as the remote (measured), so a
                                     full turn takes about two seconds */
#define HOCKEY_TWIST 0.9f         /* radians, held all the way */
#define HOCKEY_EASE 0.18f
#define CUE_BACK_FIELDS 60.0f     /* the cue drawn all the way back */
#define CUE_STRIKE_FIELDS 8
#define PULL_FIELDS 20
#define LEAN 0.75f                /* Charge!: radians leant forward, flat out */
#define STEER 0.55f
#define LEAN_EASE 0.15f
#define SIDEWAYS_FIELDS 90        /* after the last steering key, until it points at the screen again for the menus */
#define JUMP_FIELDS 14

static float clamp1(float v) { return v < -1 ? -1 : v > 1 ? 1 : v; }

static void start(Gesture* g, int kind) {
    g->kind = kind;
    g->at = 0;
}

void gesture_step(Gesture* g, const GestureKeys* in, int game, GestureOut* out) {
    memset(out, 0, sizeof *out);
    int pressed = in->swing && !g->last.swing;
    float bumpers = (float)(in->alt != 0) - (float)(in->swing != 0);

    switch (game) {
    case GAME_POSE_MII:
        g->roll -= POSE_TURN * clamp1 /* right keys turn it clockwise on the screen (measured) */
                  (in->twist + in->side + bumpers);
        if (g->roll > PI) g->roll -= 2 * PI;
        if (g->roll < -PI) g->roll += 2 * PI;
        out->posed = 1;
        out->roll = g->roll;
        break;
    case GAME_HOCKEY:
        g->roll += (-HOCKEY_TWIST * clamp1(in->twist + in->side + bumpers) - g->roll) * HOCKEY_EASE;
        out->posed = 1;
        out->roll = g->roll;
        break;
    case GAME_BILLIARDS:
        if (!g->kind && pressed) start(g, CUE_BACK);
        out->reach = in->push;
        if (g->kind == CUE_BACK) {
            float t = (float)g->at / CUE_BACK_FIELDS;
            g->reach = t < 1 ? t : 1;
            out->reach = -g->reach;
            out->hold = BTN_B;
            g->at++;
            if (!in->swing) start(g, CUE_STRIKE);
        } else if (g->kind == CUE_STRIKE) {
            out->reach = 0.3f + 0.7f * g->reach;
            out->hold = BTN_B;
            /* pushed towards the TV: speeding up, then stopping (y runs from the tip to the base) */
            out->remote[1] = (g->at < CUE_STRIKE_FIELDS / 2 ? -1.0f : 1.0f) * (0.5f + 2.5f * g->reach);
            if (++g->at >= CUE_STRIKE_FIELDS) g->kind = NONE;
        }
        break;
    case GAME_FISHING:
        out->reach = in->push * (in->push < 0 ? 0.4f : 1.0f); /* further back, the game asks to come closer */
        if (!g->kind && pressed) start(g, PULL);
        if (g->kind == PULL) { /* up and back */
            float k = sinf(PI * ((float)g->at + 0.5f) / PULL_FIELDS);
            out->reach = -0.4f;
            out->posed = 1;
            out->pitch = 0.9f * k;
            out->remote[2] = g->at < PULL_FIELDS / 2 ? 2.0f * k : 0;
            if (++g->at >= PULL_FIELDS) g->kind = NONE;
        }
        break;
    case GAME_CHARGE: {
        float lean = clamp1(in->ahead + in->push), steer = clamp1(in->side + in->twist);
        if (lean || steer || pressed) g->sideways = SIDEWAYS_FIELDS;
        else if (g->sideways) g->sideways = in->moving && g->sideways > 2 ? g->sideways - 2 : g->sideways - 1;
        g->roll += (LEAN * lean - g->roll) * LEAN_EASE;   /* the far side down: leaning forward */
        g->pitch += (STEER * steer - g->pitch) * LEAN_EASE; /* the tip, on the left, up: steering right */
        out->posed = 1;
        out->roll = g->roll;
        out->pitch = g->pitch;
        out->away = g->sideways > 0;
        if (!g->kind && pressed) start(g, JUMP);
        if (g->kind == JUMP) {
            out->remote[2] = g->at < JUMP_FIELDS / 2 ? 2.2f : -1.2f;
            if (++g->at >= JUMP_FIELDS) g->kind = NONE;
        }
        break;
    }
    default:
        g->kind = NONE;
        g->roll = g->pitch = 0;
        g->sideways = 0;
        break;
    }

    /* The mouse with its middle button held: the remote follows the hand. Its acceleration is the change in the
       mouse's speed; a flick of half the window in a tenth of a second is a firm swing. */
    if (in->drag) {
        float vx = in->mx - g->last.mx, vy = in->my - g->last.my;
        if (g->mouse_known) {
            float k = 14.0f;
            out->remote[0] += -(vx - g->vx) * k; /* the window's right is the remote's -x */
            out->remote[2] += -(vy - g->vy) * k; /* and its down is the remote's -z */
            out->remote[1] -= (fabsf(vx) + fabsf(vy)) * 4.0f; /* a swing also carries the remote out, tip first */
        }
        g->vx = vx;
        g->vy = vy;
        g->mouse_known = 1;
    } else {
        g->mouse_known = 0;
        g->vx = g->vy = 0;
    }
    g->last = *in;
}
