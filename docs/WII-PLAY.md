# What's different about Wii Play

PlayRecomp is SportsRecomp's launcher and runtime, moved to Wii Play (USA, revision 1, RHAE01). The two games come from
the same studio and the same months of 2006, share an engine (its classes are named "RP", and the save file is
`RPParty.dat`) and nearly the same SDK, so most of [SportsRecomp's
notes](https://github.com/Hottuck71/SportsRecomp/blob/main/docs/WII-SPORTS.md) hold here too: the old Wii Remote stack,
the Miis' light maps, the copy stamps. This page is what had to change.

## Addresses

Found again in Wii Play's `main.dol` by matching function bodies against Wii Sports's (`scripts/port_addresses.py`), the
rest by hand (`scripts/dolhunt.py`): `native/replacements.txt`, the `#define`s at the top of `native/src/audio.c` and
`fake_remote.c`, and the hooks in `native/src/main.c`.

## The motions (gesture.c)

The game of the nine being played is told by the files it loads (`disc.c`), and a key or button plays the motion that
game wants:

- **Billiards** moves the cue with the pointer's distance: the remote's two sensor bar dots are drawn closer together
  and further apart, as they look when a hand moves back and forward.
- **Fishing** and **Charge!** are read the same way, from the dots' distance and the remote's tilt.
- **Laser Hockey** and **Pose Mii** turn with the remote's twist, which A and D make.

## The graphics FIFO

A display list recorded with the whole buffer as its size puts the FIFO's end before its start. The write gatherer wraps
only when it reaches the end itself, as the hardware does (`native/src/main.c`).

## What has been tested

Played by test scripts on this build: the health screen, the title, the menus, Mii select, and each of the nine games:
Shooting Range, Find Mii, Table Tennis, Pose Mii, Laser Hockey, Billiards (strikes), Fishing (a catch), Charge! and
Tanks!. Saving, exporting and importing a save. Online: two players through a relay in Tanks!, 6,600 fields, 0 desyncs.

Not yet tried: a full game with a real Wii Remote or Joy-Cons, and playing every game to its platinum medal.
