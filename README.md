# PlayRecomp

Play **your own copy** of Wii Play on a Windows 10 or 11 PC, as a native PC program: real Wii Remotes (pointing without
a sensor bar on a Wii Remote Plus), Nintendo Switch Joy-Cons, gamepads, the keyboard and the mouse, up to four players
connected, and online play with friends.

By **Lane Carle (crazyman12)**. Built on [SportsRecomp](https://github.com/Hottuck71/SportsRecomp), [ResortRecomp](https://github.com/Hottuck71/ResortRecomp),
[PartyRecomp](https://github.com/Hottuck71/PartyRecomp) and [Party9Recomp](https://github.com/Hottuck71/Party9Recomp): the same launcher and
runtime, moved to Wii Play. All of them install and update from [RecompHub](https://github.com/Hottuck71/RecompHub).

> **PlayRecomp contains no part of the game.** No code, no graphics, no sound, nothing made from them, in this
> repository or in its downloads. Each player provides their own Wii Play disc, and the launcher translates and
> builds that copy into a PC program **on their own PC**. Wii Play is © Nintendo. PlayRecomp is not made,
> sponsored, or endorsed by Nintendo.

**Status: early version (0.1.0).** The game builds, boots and plays: the title, menus, Mii select and all nine games
(Shooting Range, Find Mii, Table Tennis, Pose Mii, Laser Hockey, Billiards, Fishing, Charge! and Tanks!), with sound,
saving, and online play (0 desyncs in testing). See [docs/WII-PLAY.md](docs/WII-PLAY.md) for what has been tested and
what hasn't; please report anything that goes wrong.

## Playing

1. From [Releases](../../releases), download **`PlayRecomp-<version>-Setup.exe`** and run it (it asks where to
   put PlayRecomp), or download the `.zip` and unzip it yourself. Allow about 2 GB once set up, not inside
   Program Files. Windows may warn about an unknown program: "More info", then "Run anyway".
2. You need: your own **Wii Play (USA, RHAE01, revision 1)** as a disc image you made from your disc (`.iso`,
   `.rvz`, `.wbfs` or `.nkit.iso`), and [Dolphin](https://dolphin-emu.org) installed (only its `DolphinTool.exe` is
   used, to extract the image).
3. Open `Launcher.exe`. On the **Play** tab pick your disc image and `DolphinTool.exe`, then press
   **Set up the game**. The launcher extracts the disc, translates the game's code with
   [DolRecomp](https://github.com/ExpansionPak/DolRecomp), and compiles it with the bundled GCC: about 5 minutes on
   a recent PC.
4. Press **Play**.

**Saves from a Wii or Dolphin:** on the Play tab, under **Save data**, **Import save** takes a `data.bin` copied to
an SD card from a real Wii (Wii Options, Data Management, Save Data; it's in `private/wii/title/RHAE` on the card) or
exported by Dolphin, as well as a loose `RPParty.dat` or the Miis' `RFL_DB.dat`. **Import from Dolphin** takes
Dolphin's Wii Play save and Miis straight from its folders. Your old save is kept in `save-backups` first.

**Mods made for Dolphin:** put each mod in its own folder in `mods` next to the game (Recomp Hub does this for you
from a .zip or a folder, on the game's **Mods** page, with a tick box to switch each one on or off). The game reads:

- **texture packs**: PNGs with Dolphin's names (`tex1_..._<hash>_<format>.png`), HD ones too;
- **Riivolution** disc mods (`riivolution\*.xml` and the files it names) and plain `files` folders laid out like
  the disc's: they replace the disc's files;
- **Gecko and Action Replay codes**: Dolphin's `GameSettings` .ini, a .txt of codes, or a .gct.

What a recomp can't take is anything that changes the game's program (assembly codes such as C2, and code patches),
since the program is already translated; the report names those parts. For mods that need them, Recomp Hub can play
the game in Dolphin instead, with the same mods and your save. Online, only texture packs are used, so every PC's
game stays the same. `--dump-textures <folder>` saves each texture the game draws under Dolphin's name, to make packs.

The first time each scene appears, the graphics card prepares its shaders and that scene can stutter for a moment;
they're kept, so it's smooth from then on. On the Graphics tab, **Vulkan** prepares them fastest.

## Controllers and multiplayer

Up to four players. Wii Remotes take player 1, 2, 3 and 4 first, then Joy-Cons and gamepads, as they connect, even
mid-game; the keyboard and mouse always play as player 1 too. Wii Play's games are for one or two players.

- **Wii Remotes:** pair each once on the launcher's **Wii Remote** tab, then play exactly as on the Wii. A **Wii Remote
  Plus points with its gyro: no sensor bar needed**; a plain Wii Remote points by tilting. A Nunchuk works in Tanks!.
- **Nintendo Switch Joy-Cons:** pair them once on the launcher's **Joy-Con** tab (hold the sync button on the rail
  until the lights move, then click **The lights are moving**). Each one is a Wii Remote of its own, so two people can
  play with one pair. Hold it upright, top towards the screen, where it points with its gyro: on the right one A = A,
  ZR = B, stick = d-pad, Y = 1, B = 2, X = −, + = +, HOME = HOME; on the left one the right arrow = A, ZL = B, left
  arrow = 1, down arrow = 2. R (or L) re-centres the pointer.
- **Gamepads** (Xbox, PlayStation, Switch Pro): A = A, B or right trigger = B, X = 1, Y = 2, Start = +, Back = −,
  Guide = HOME, d-pad or left stick = d-pad, right stick (or the pad's gyro) = pointer, bumpers = the game's motion.
- **Keyboard and mouse:** the mouse points, left click = A, right click = B; Z = A, X = B, 1 and 2, Enter = +,
  Backspace = −, H = HOME, arrows = d-pad. Space, W, A, S and D make the motions below.

| Game | Without a real remote |
| --- | --- |
| Shooting Range, Find Mii, Table Tennis | just point; A or B as on screen |
| Pose Mii, Laser Hockey | point; A and D turn the Mii or the paddle |
| Billiards | point at the cue ball, hold Space to pull the cue back, let go to strike |
| Fishing | point; W and S lower and raise the rod, Space pulls the fish up |
| Charge! | A and D lean, W speeds up, S slows down, Space jumps |
| Tanks! | point to aim, B fires, A lays a mine, the arrows drive (or a Nunchuk: N plugs it in, I J K L its stick) |

## Playing online

Everyone plays the host's game and save; only controller input travels (lockstep, like Dolphin's netplay), so it
stays smooth: about 67 ms of input delay on a home network, more over the internet, measured when the room starts.
A room window shows each player's number, name, controller and delay as they join, and the host presses **Start
now** when everyone's in (the room doesn't need to be full). Players connect through a small relay server that
anyone can run, on **Windows** (double-click `relay\Start relay.bat`) or **Ubuntu** (one C file, a systemd
service). One relay serves all of these recomps. Step by step:
**[docs/ONLINE-SERVER.md](docs/ONLINE-SERVER.md)** (also in the download as `relay\SERVER-SETUP.txt`).

**Please don't share** your extracted game, your built `PlayRecomp-Game.exe`, or anything else made from your
copy. Everyone sets up from their own disc.

## How it works

The game's PowerPC code is translated statically to C by DolRecomp, then compiled for x86-64 with this project's
runtime: a hand-written replacement for the Wii's operating system, graphics (through
[aurora](https://github.com/encounter/aurora) and Dawn), sound mixer, disc and save access, Wii Remote driver, and
online lockstep. Wii Play keeps all of its code in its main program, so there are no modules to link. See
[docs/HOW-IT-WORKS.md](docs/HOW-IT-WORKS.md) and [docs/WII-PLAY.md](docs/WII-PLAY.md).

## Building

[docs/BUILDING.md](docs/BUILDING.md). Building the toolkit never needs the game.

## Licence

PlayRecomp is free software under the [GNU GPL, version 3](LICENSE), because it builds on DolRecomp (GPL-3.0).
Third-party parts keep their own licences: [native/toolkit/THIRD-PARTY.txt](native/toolkit/THIRD-PARTY.txt).
Mii pictures in the launcher: My Avatar Editor, © 2009 Trevor McCauley, MIT.
