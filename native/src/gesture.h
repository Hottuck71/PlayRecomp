/* Wii Remote motions for players without one: see gesture.c. */
#ifndef GESTURE_H
#define GESTURE_H
#include "host.h"

/* The game being played, from the files loaded last (disc.c). */
enum {
    GAME_MENU, GAME_SHOOTING, GAME_FIND_MII, GAME_TABLE_TENNIS, GAME_POSE_MII, GAME_HOCKEY, GAME_BILLIARDS, GAME_FISHING,
    GAME_CHARGE, GAME_TANKS, GAME_COUNT
};
int disc_game(void);
const char* game_name(int game);

/* What the player holds down this field. */
typedef struct {
    int swing;    /* Space, a gamepad's left bumper: the game's action (strike, pull back, jump), or a twist left */
    int alt;      /* V, a gamepad's right bumper: a twist right */
    int left;     /* F */
    int drag;     /* the mouse's middle button: while held, moving the mouse moves the remote */
    int guard;    /* G, a gamepad's d-pad up */
    int guard_low; /* T, a gamepad's d-pad down */
    float side, ahead; /* the d-pad (arrow keys, a gamepad's left stick): right and up positive */
    float twist;  /* A and D: -1 left to 1 right */
    float push;   /* S and W: -1 back to 1 towards the TV */
    int moving;   /* the mouse moved within the last second */
    float mx, my; /* the mouse, -1 to 1 across the window (y down) */
} GestureKeys;

typedef struct {
    int kind, at;      /* the gesture playing and its field (0 = idle) */
    float roll, pitch; /* how the remote is held */
    float reach;       /* Billiards: how far the hand was pulled back as the key was let go */
    int sideways;      /* Charge!: fields left of holding it sideways, pointing away from the screen */
    GestureKeys last;
    float vx, vy;      /* the mouse's speed last field */
    int mouse_known;
} Gesture;

typedef struct {
    float remote[3];  /* acceleration to add, in g, in the accelerometer's axes: +x left, +y tip to base, +z up */
    float nunchuk[3]; /* the same for the Nunchuk */
    u32 hold;         /* Wii Remote buttons the gesture holds down */
    u32 drop;         /* buttons it lets go of */
    int posed;        /* pitch and roll below are how the remote is held, instead of the keys' own tilt */
    float pitch, roll; /* radians: tip up, and clockwise as the player sees it */
    float reach;      /* the hand towards the TV: -1 pulled back, 1 pushed out */
    int away;         /* the remote isn't pointing at the screen */
} GestureOut;

/* Once a field: advances one player's gesture from what they hold, for the game being played. */
void gesture_step(Gesture* g, const GestureKeys* in, int game, GestureOut* out);

#endif
