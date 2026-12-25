<div align="center">

# Moonlight PS4

### 1.4.5

Your PC games, on your PS4. Built around a DualShock 4 and Sunshine.

![Version](https://img.shields.io/badge/release-1.4.5-36CADB?style=flat-square&labelColor=172B40)
![Platform](https://img.shields.io/badge/PS4-9.00%20%2F%2014.04-0B1525?style=flat-square&labelColor=172B40)

**[Download PKG](https://github.com/Akryst/Moonlight-ps4/releases/download/v1.4.5/Moonlight-PS4-01.45.pkg)** · **[Release notes and checksums](https://github.com/Akryst/Moonlight-ps4/releases/tag/v1.4.5)**

<img src="design/console/library-ps4-1.4.0.jpg" alt="Actual PS4 capture of the portrait library with Buckshot Roulette selected" width="960">

<sub>Actual PS4 capture from the build leading into 1.4.0. Game artwork belongs to its respective owners.</sub>

</div>

Pick your PC, find a game and press X. When you're done for the night, you can
leave the game running on your PC and pick it up later from the same screen.

## what's new in 1.4.5

**Orbis is the new default.** Blue waves move behind a row of covers, and the
selected cover expands as you browse. Prefer the portrait library pictured
above? Pick **Midnight** in Settings. Reduced motion turns off the waves,
carousel movement and tab fades.

**Steam is one shortcut away.** Press **L1 + R1 + Options** to send Shift + Tab
directly to your PC. This opens the Steam overlay without sending the Xbox
Guide button. For Big Picture, change **Settings → Controller → Steam shortcut**
to **Big Picture** to send Ctrl + 1 instead.

**The stream menu is easier to read from the couch.** The shortcut bar and
quick menu now share larger labels, matching button prompts and a blue palette.
Hold **L3 + R3** for 2.5 seconds in BGRA mode to bring up the menu.

**Reconnecting keeps your game running.** If the connection drops, Moonlight
tries to resume the session. To close a game deliberately, choose **Quit app
on PC** in the stream menu or press **Options** in the library. You can keep
browsing while Moonlight checks which app is running.

**Switching PCs is smoother.** Moonlight ignores late library updates from the
previous PC and keeps Wake-on-LAN details separate. You can cancel a connection
to an outdated address, enter a custom Sunshine port and retry a temporary
pairing error without losing your saved identity.

## the 1.4 update

The library has portrait covers, game backgrounds, smoother focus movement and
a splash transition when you open the app. Covers and the game list are cached
on disk. Refreshing them happens in the background, so the menu stays usable.
Choose from six themes in Settings — Orbis, Midnight, Mono, Blue Wave, Daylight
and Cinema.

Up to **four logged-in DualShock 4s** get their own controller slots and player
colors. Rumble reaches the motors, and host lightbar changes go back to the
matching physical pad. Input uses a 4 ms polling interval, targeting 250 Hz.

The touchpad can work as a mouse: move, drag, click, two-finger right click and
high-resolution scrolling. Games can request gyro and accelerometer reports.
You can turn motion off globally or just for the game selected in Library.
Deadzone and Cross/Circle swap settings are still there too.

Starting a game now shows its name, the current launch step and elapsed time.
Press Circle to cancel.
Errors show the PC's answer, with X to retry and Triangle to refresh the app list.

**5.1 audio** is optional under Settings -> Audio. It uses the PS4's 8-channel
HDMI output and falls back to a stereo downmix if that port can't be opened.
Stereo stays the default. Settings -> Exit -> Exit Moonlight gives the app a
title-side exit to the dashboard. The development-version startup toast is gone.

And yeah, **Playnite** is included if it's installed on your PC. The optional
Windows companion handles it alongside Steam. Synchronization runs once when
Moonlight opens and connects. Returning from a game or refreshing the library
doesn't start another scan. The old five-minute PowerShell interruptions stay gone.

## settings, finally

<img src="design/console/settings-ps4-1.4.0.jpg" alt="Actual PS4 capture of the grouped settings screen" width="960">

Connection, Video, Audio, Controller, Advanced and Exit have their own sections.
Changes save automatically. This is another capture from the PS4, not a desktop
mockup. Both screenshots were taken on the 01.36 test build before the release
version and startup notification were changed.

## install

Tested on **PS4 firmware 14.04** and **9.00 with GoldHEN**. You'll need a
DualShock 4 and a PC running [Sunshine](https://github.com/LizardByte/Sunshine)
on the same network.

1. Download `Moonlight-PS4-01.45.pkg` and `SHA256SUMS` from the
   [1.4.5 release](https://github.com/Akryst/Moonlight-ps4/releases/tag/v1.4.5).
2. Install the PKG through GoldHEN's Package Installer. The title ID is still
   `MLNT00001`, so it updates the existing app and keeps `/data/moonlight`.
3. Open **PCs** and press Triangle to search. Select your computer to connect.
4. Enter the displayed PIN in Sunshine, then open **Games** and pick a game.
   In Midnight, these tabs are called **Computers** and **Library**.

If discovery misses your PC, enter its local IPv4 address in **Settings →
Connection**. For a custom Sunshine HTTP port, include it in the address,
for example `192.168.1.20:49000`. The default HTTP port is `47989`.
Sunshine's web interface normally uses `47990`.

A good starting point is **1080p, 60 FPS, 20,000 kbps, hardware decoding and
Balanced mode**.

For Steam library synchronization and installed Playnite detection, grab
[the 1.4.0 Windows companion](https://github.com/Akryst/Moonlight-ps4/releases/download/v1.4.0/Moonlight-PS4-Steam-Companion-01.40.zip) and follow
[the companion setup](docs/STEAM.md). If you already have the 1.4.0
companion, you're set. Sunshine streaming also works without it.

## controls

| Input | Action |
| --- | --- |
| D-pad | Navigate |
| X / Circle | Confirm / back |
| L1 / R1 | Switch tabs |
| Triangle | Search for PCs / refresh games |
| Square in Games / Library | Select the running game for resume |
| Options in Games / Library | Ask to close the active host session |
| L1 + R1 + Options while streaming | Open the Steam overlay or Big Picture menu |
| Hold L3 + R3 for 2.5 seconds | Open the stream menu in BGRA mode |
| Circle during launch | Cancel the launch |
| X / Triangle after a launch error | Retry / refresh the app list |

Enable the Steam overlay on your PC and keep the game in focus. The physical
PS button still opens the console menu. The stream menu lets you toggle the
touchpad and performance overlay, adjust bitrate or return to the library.

## compatibility notes

This is an **experimental homebrew client**. Frame rate depends on your PC,
network and stream settings. Native YCbCr presentation remains experimental.
Use BGRA for the stream menu overlay.

## building and reporting issues

Build instructions are in [docs/BUILD.md](docs/BUILD.md). The imported changes,
adaptations and validation details are in [the integration notes](docs/FORK_INTEGRATION.md).

For a bug report, include your client version, PS4 model/firmware, Sunshine
version, connection type, resolution, bitrate and the steps that trigger it.
Performance overlay and file logging help with stutters. Remove personal data
from logs and keep pairing keys and certificates private.

## credits

Maintained by [Akryst](https://github.com/Akryst).

Based on [JaimeJimenezG/Moonlight-ps4](https://github.com/JaimeJimenezG/Moonlight-ps4).
The Orbis design and work on controllers, recovery, HTTP, audio and presentation were adapted from
[raferrazz/Moonlight-ps4](https://github.com/raferrazz/Moonlight-ps4).

Built with [moonlight-common-c](https://github.com/moonlight-stream/moonlight-common-c),
[OpenOrbis](https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain), Sunshine,
FFmpeg, Opus and mbedTLS. Dependency pins: [third_party/DEPS](third_party/DEPS).
Font notices: [vendor/FONT-LICENSE.txt](vendor/FONT-LICENSE.txt).
UI asset notes: [design/ASSETS_01_31.md](design/ASSETS_01_31.md) and
[controller prompts](preview/assets/README.md).

This is an unofficial client, independent of the official Moonlight project.
Existing upstream licenses and notices apply. Product names and game artwork
belong to their respective owners.
