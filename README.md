<div align="center">

# ☾ Moonlight PS4 ✧

**Your PC library, a DualShock 4, and the comfiest seat in the house.**

[![Release 1.4.5](https://img.shields.io/badge/PS4-v1.4.5-b8ceff?labelColor=253457)](https://github.com/Akryst/Moonlight-ps4/releases/tag/v1.4.5)
![Tested on PS4 firmware 14.04](https://img.shields.io/badge/tested_on-firmware_14.04-ffc7df?labelColor=253457)

**[Download PKG](https://github.com/Akryst/Moonlight-ps4/releases/download/v1.4.5/Moonlight-PS4-01.45.pkg)**  ·  [Release notes & SHA-256](https://github.com/Akryst/Moonlight-ps4/releases/tag/v1.4.5)  ·  [Setup](#setup)  ·  [Controls](#controls)

<img src="design/orbis-library.png" width="960" alt="Orbis library with Desktop selected against a deep blue wave background">

<sub>Orbis ✧ Rendered on PC with the native PS4 menu code and a sample library.</sub>

</div>

## Features

Stream games and your desktop from a PC running [Sunshine](https://github.com/LizardByte/Sunshine) to your PS4.

- **Make it yours.** Browse cover art in the animated Orbis carousel, switch to portrait covers in Midnight, or turn on reduced motion.
- **Pick up where you left off.** Wake a saved PC over the network, resume a session, or return to the library while the game keeps running.
- **Play together.** Connect up to four DualShock 4 controllers. Use the touchpad as a mouse, with two-finger right-click and scrolling.
- **Tune the stream.** Choose resolution, frame rate and bitrate, check live performance stats, and switch between stereo and optional 5.1 audio.
- **Keep Steam close.** Open the Steam overlay or Big Picture menu with a controller shortcut.

## Setup

1. Install [Sunshine](https://github.com/LizardByte/Sunshine/releases/latest) on your PC and add the apps you want to stream.
2. Install the [PS4 package](https://github.com/Akryst/Moonlight-ps4/releases/download/v1.4.5/Moonlight-PS4-01.45.pkg) with your console's package installer. The title ID is `MLNT00001`.
3. Connect both devices to the same network. In **PCs**, press **Triangle** to search and select your computer.
4. Enter the PIN shown on your TV in Sunshine's **PIN** page. Open **Games** and press **✕** to play.

<details>
<summary>Can't find your PC?</summary>

In <b>Settings → Connection</b>, enter your PC's local IPv4 address. For a custom Sunshine HTTP port, include it in the address, for example <code>192.168.1.20:49000</code>. The default HTTP port is <code>47989</code>. Port <code>47990</code> is for the web interface.

</details>

<details>
<summary>Want Steam and Playnite artwork in your library?</summary>

The optional [Windows companion](https://github.com/Akryst/Moonlight-ps4/releases/download/v1.4.0/Moonlight-PS4-Steam-Companion-01.40.zip) syncs installed titles and available artwork with Sunshine. Follow the [companion setup guide](docs/STEAM.md).

</details>

## Controls

| On the DualShock 4 | In Moonlight |
| --- | --- |
| D-pad · ✕ · ◯ | Move · Select · Back |
| L1 / R1 | Switch tabs |
| △ | Find PCs or refresh the library |
| □ in Games | Select the running app to resume |
| Options in Games | Request to close the running app on the PC |
| L1 + R1 + Options | Open Steam during a stream |
| Hold L3 + R3 for 2.5 seconds | Open the stream menu in BGRA mode |

**Steam shortcut** sends **Shift + Tab** by default. Enable the Steam overlay on your PC and keep the game in focus. For Big Picture, choose **Settings → Controller → Steam shortcut → Big Picture** to send **Ctrl + 1**. The PS button stays with the console.

## Credits

Maintained by [Akryst](https://github.com/Akryst). Based on [JaimeJimenezG's PS4 client](https://github.com/JaimeJimenezG/Moonlight-ps4), with the [Orbis design](https://github.com/raferrazz/Moonlight-ps4/commit/1622a0d) and contributions to input, networking, recovery and audio from [raferrazz](https://github.com/raferrazz/Moonlight-ps4).

Built with [moonlight-common-c](https://github.com/moonlight-stream/moonlight-common-c), [OpenOrbis](https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain), FFmpeg, Opus and mbedTLS. This unofficial client is independent of the Moonlight project. Upstream licenses and notices apply.

[Build guide](docs/BUILD.md) · [Dependencies](third_party/DEPS) · [Fonts](vendor/FONT-LICENSE.txt) · [Artwork](design/ASSETS_01_31.md) · [Controller icons](preview/assets/README.md)

<div align="center"><sub>✧ ･ﾟ Happy streaming (˶ᵔ ᵕ ᵔ˶) ﾟ･ ✧</sub></div>
