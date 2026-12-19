PlayRecomp
==========
Play your own copy of Wii Play on a Windows 10 or 11 PC.
Built on PlayRecomp's, ResortRecomp's, PartyRecomp's and Party9Recomp's
launcher and runtime by Lane Carle (crazyman12).

PlayRecomp contains NO part of the game: no code, no pictures, no sounds,
nothing made from them. You need your own Wii Play disc (USA, RHAE01,
revision 1), copied to your PC as a disc image, and Dolphin installed (only
its DolphinTool is used, to extract the disc). The launcher then translates
your copy into a PC program and builds it, here, on your own PC.

Wii Play belongs to its makers. PlayRecomp isn't made, sponsored, or
endorsed by Nintendo or anyone else who made the game.

STATUS: EARLY VERSION (0.1.0). See "WHAT'S BEEN TESTED" at the end.


FIRST TIME
----------
1. Keep this folder somewhere with about 2 GB free (not inside Program Files).
2. Open Launcher.exe.
3. Play tab: pick your disc image, and DolphinTool.exe from your Dolphin
   folder under "Disc tools". Press "Set up the game".
4. Wait. The disc is extracted (a minute), then the game's code is
   translated and built with the compiler in the builder folder: about
   5 minutes.
5. Press Play.

CONTROLLERS AND MULTIPLAYER
---------------------------
Up to four players. Wii Remotes take player 1, 2, 3 and 4 first, then
Joy-Cons and gamepads, in the order they connect (even mid-game). The
keyboard and mouse always play as player 1 too.

Wii Remotes: pair each one once (Launcher > Wii Remote tab), then play as on
the Wii. No sensor bar is needed: a Wii Remote Plus or MotionPlus points with
its gyro. Hold it still for a moment after it connects, then point at the
middle of the screen and press A to centre it. C re-centres, F9 / F10 flip
left-right / up-down. A plain Wii Remote points by tilting it.

Nintendo Switch Joy-Cons: pair them once (Launcher > Joy-Con tab: hold the
sync button on the rail until the lights move, then click "The lights are
moving"). Each is a Wii Remote of its own: two people can play with one pair.
Hold it upright, its top towards the screen:
  right: A = A   ZR = B   stick = d-pad   Y = 1   B = 2   X = -   + = +
  left:  right arrow = A   ZL = B   left arrow = 1   down arrow = 2
  R, L or pressing the stick re-centres the pointer

Gamepads (Xbox, PlayStation, Switch Pro and others):
  A = A   B or right trigger = B   X = 1   Y = 2   Start = +   Back = -
  Guide/PS/Home = HOME   d-pad or left stick = d-pad
  right stick = pointer (click it to centre); a pad with a gyro points by
  turning it.   BUMPERS = the game's motion (see below)

Keyboard and mouse:
  mouse = pointer, left click = A, right click = B
  Z = A   X = B   1, 2   Enter = +   Backspace = -   H = HOME   arrows = d-pad
  N plugs the Nunchuk in or takes it out, I J K L its stick, Q = C, E = Z

Game by game, without a real remote:
  Shooting Range, Find Mii, Table Tennis   just point
  Pose Mii, Laser Hockey   A and D turn the Mii or the paddle
  Billiards   point at the cue ball, hold SPACE to pull the cue back, let go
              to strike
  Fishing     W and S lower and raise the rod, SPACE pulls the fish up
  Charge!     A and D lean, W speeds up, S slows down, SPACE jumps
  Tanks!      point to aim, B fires, A lays a mine, the arrows drive

THE MOUSE AS THE POINTER
Move the mouse over the game window and it points for player 1, even with a
Wii Remote or gamepad in player 1's hands. It keeps the pointer while you
hold it still, until the remote or pad itself points somewhere else; move the
mouse again to take the pointer back.

THE FIRST TIME YOU PLAY: STUTTER
--------------------------------
The first time each scene appears, your graphics card has to prepare the
shaders it draws with, and the game waits for them. They're kept (in
%APPDATA%\Wii Play Recomp), so from then on that scene loads and plays
smoothly.

ONLINE
------
Launcher > Online. Everyone plays the host's game and save; only controller
input travels, so it stays smooth. Input delay is measured when everyone has
joined: about 50 ms on a home network. Each PC plays as one player.
The easiest way is a relay server (no port forwarding for anyone but the
relay's computer). It runs on Ubuntu or Windows: see relay\SERVER-SETUP.txt,
or on Windows just double-click relay\Start relay.bat. A relay you already
run for another of these games works for Wii Play too.

YOUR SAVE
---------
Kept in the "save" folder here. Play tab > Save data exports and imports it.

WHAT'S IN THIS FOLDER
---------------------
Launcher.exe            the launcher
PairRemote.exe          pairs a Wii Remote with Windows
PairJoyCon.exe          pairs Nintendo Switch Joy-Cons with Windows
builder\                the translator (DolRecomp), the runtime as source,
                        the graphics library, and a C compiler (GCC)
relay\                  the online room server, and how to run it
licenses\               the licence of every part (GPL-3.0)
*.dll                   libraries the game and launcher use
After setting up, you'll also have: game\ (your extracted disc),
PlayRecomp-Game.exe (your build), save\, and build-log.txt.
Don't share those: they're made from your copy of the game.

WHAT'S BEEN TESTED
------------------
Played by test scripts on this build:
- Boot, the health screen, the title, the menus, Mii select, saving.
- All nine games: Shooting Range, Find Mii, Table Tennis, Pose Mii, Laser
  Hockey, Billiards, Fishing, Charge! and Tanks!.
- Online: two players through a relay in Tanks!, with 0 desyncs in 6,600
  fields and both players' pictures identical.

Not yet tried: a full game with a real Wii Remote or Joy-Cons. Please report
anything that goes wrong.
