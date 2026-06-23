# 🟩 esp32-mcserver

**A real, playable Minecraft Java Edition `1.21.8` server that runs on an ESP32-S3.**

No PC, no Raspberry Pi — just a ~$8 microcontroller hosting an actual Minecraft
world with terrain generation, caves, biomes, mobs, crafting, chests, block
placing/breaking, chat, and world saving. Connect to it from a vanilla 1.21.8
client over your home WiFi.

> Built on top of [**bareiron**](https://github.com/p2r3/bareiron) by p2r3 — the
> from-scratch C implementation of the Minecraft protocol is theirs. This repo
> packages it for the **ESP32-S3 N16R8** with a one-file config, extra in-game
> chat commands, and a beginner-friendly build guide. Licensed **GPLv3**.

---

## 📋 Table of contents

- [What you need](#-what-you-need)
- [Step 1 — Install the tools](#-step-1--install-the-tools)
- [Step 2 — Get the code](#-step-2--get-the-code)
- [Step 3 — Generate Minecraft data (required, once)](#-step-3--generate-minecraft-data-required-once)
- [Step 4 — Edit your settings](#-step-4--edit-your-settings)
- [Step 5 — Build & flash](#-step-5--build--flash)
  - [Method A — PlatformIO in VS Code (easiest)](#method-a--platformio-in-vs-code-easiest)
  - [Method B — PlatformIO from the command line](#method-b--platformio-from-the-command-line)
- [Step 6 — Join the server](#-step-6--join-the-server)
- [In-game commands](#-in-game-commands)
- [Editable settings reference](#-editable-settings-reference)
- [Troubleshooting](#-troubleshooting)
- [What about the Arduino IDE?](#-what-about-the-arduino-ide)
- [Credits & license](#-credits--license)

---

## 🧰 What you need

**Hardware**
- An **ESP32-S3 with 16 MB flash + 8 MB PSRAM** (a board labeled **N16R8**)
- A USB cable (data-capable, not charge-only)
- A **2.4 GHz** WiFi network — the ESP32 **cannot** use 5 GHz

**Software** (installed in Step 1)
- [PlatformIO](https://platformio.org/) (via VS Code or CLI)
- [Java 21+](https://adoptium.net/) — needed once to generate Minecraft data
- [Node.js](https://nodejs.org/) — needed once to process that data
- [Git](https://git-scm.com/)

**On your PC/phone to play**
- Minecraft: Java Edition, **version 1.21.8** exactly

---

## 🔧 Step 1 — Install the tools

### Java 21+ and Node.js

- **Windows / macOS:** download [Temurin JDK 21+](https://adoptium.net/) and
  [Node.js LTS](https://nodejs.org/), run the installers.
- **Linux (Debian/Ubuntu):**
  ```bash
  sudo apt update
  sudo apt install -y openjdk-21-jdk nodejs npm git
  ```

Verify:
```bash
java -version   # must say 21 or higher
node -version
```

### PlatformIO

**The easy way (recommended):** install [VS Code](https://code.visualstudio.com/),
open the Extensions panel (`Ctrl+Shift+X`), search **“PlatformIO IDE”**, and click
Install. That's it — skip to Step 2.

**Command-line way:**
```bash
pip install --user pipx
pipx install platformio
```

---

## 📥 Step 2 — Get the code

```bash
git clone https://github.com/YOUR_USERNAME/esp32-mcserver.git
cd esp32-mcserver
```

---

## 🧱 Step 3 — Generate Minecraft data (required, once)

The server needs registry data extracted from an official Minecraft server JAR.
This is **not** included in the repo (it's Mojang's copyrighted data — everyone
generates their own). It only takes a minute.

```bash
# 1. Download the official 1.21.8 server.jar into a folder named "notchian"
mkdir -p notchian
curl -o notchian/server.jar \
  https://piston-data.mojang.com/v1/objects/6bce4ef400e4efaa63a13d5e6f6b500be969ef81/server.jar

# 2. Extract & process the registries
#    (creates include/registries.h and src/registries.c)
./extract_registries.sh        # Linux/macOS
```

> **Windows:** run `extract_registries.sh` from **Git Bash** (installed with Git).
>
> **“Java 21 or newer required” but you have it elsewhere?** Point the script at it:
> ```bash
> PATH="/path/to/jdk-21/bin:$PATH" ./extract_registries.sh
> ```

You only do this once. Done? You should now have `include/registries.h`.

---

## ⚙️ Step 4 — Edit your settings

**Everything you'll want to change lives in one file: [`include/config.h`](include/config.h).**

Open it and edit at least your WiFi:

```c
// --- WiFi (2.4 GHz only) ---
#define WIFI_SSID "your-wifi-name"
#define WIFI_PASS "your-wifi-password"

// --- Server identity ---
#define SERVER_MOTD "My ESP32 Minecraft Server"   // shown in the server list

// --- Gameplay ---
#define INITIAL_GAMEMODE 0     // 0 survival, 1 creative, 2 adventure, 3 spectator
#define VIEW_DISTANCE    2     // chunks; raise carefully (costs RAM + CPU)
#define MAX_PLAYERS      16
#define MAX_BLOCK_CHANGES 20000
```

See the [full settings reference](#-editable-settings-reference) below for what
each one does.

> ⚠️ **Going to publish your own fork?** Your real WiFi password is in `config.h`.
> Don't commit it. This repo ships `config.h` with placeholder values; keep your
> real values local with:
> ```bash
> git update-index --skip-worktree include/config.h
> ```

---

## 🚀 Step 5 — Build & flash

Plug your ESP32-S3 into USB first.

### Method A — PlatformIO in VS Code (easiest)

1. Open the project folder in VS Code (`File → Open Folder`).
2. Wait for PlatformIO to finish loading (bottom status bar stops spinning). The
   first time, it downloads the ESP-IDF toolchain — this can take several minutes.
3. Click the **PlatformIO icon** (alien head) in the left sidebar.
4. Under **esp32-s3-n16r8 → General**, click **Upload**.
   - Or just click the **→ (Upload)** arrow in the bottom status bar.
5. When it finishes, open **Monitor** (the 🔌 plug icon) to see the boot log and
   your server's IP address.

### Method B — PlatformIO from the command line

```bash
pio run                 # build
pio run -t upload       # flash to the board
pio device monitor      # watch the boot log (Ctrl+C to exit)
```

Either way, in the boot log look for:

```
connected with <your-wifi>
sta ip: 192.168.x.x          <-- this is your server address
Server listening on port 25565...
```

---

## 🎮 Step 6 — Join the server

1. Open Minecraft: Java Edition, **version 1.21.8**.
2. **Multiplayer → Add Server** (or **Direct Connect**).
3. Server address: the IP from the boot log, e.g. `192.168.18.110`.
   (Port `25565` is the default — no need to type it.)
4. Make sure your device is on the **same WiFi** as the ESP32.
5. Join and play! 🎉

> 💡 **Tip:** the IP comes from your router's DHCP and can change after a reboot.
> For a permanent address, set a **DHCP reservation** for the board's MAC in your
> router settings (the MAC is printed in the boot log).

---

## 💬 In-game commands

Open chat with **`T`** and type these. **Note the `!` prefix** (not `/`) — vanilla
commands are intentionally omitted to keep the server tiny.

| Command | Description | Example |
|---------|-------------|---------|
| `!help` | List all commands | `!help` |
| `!msg <player> <message>` | Private message | `!msg Steve hi` |
| `!time day\|night\|<ticks>` | Set the world time | `!time night` |
| `!gm 0\|1\|2\|3` | Game mode, server-wide (survival/creative/adventure/spectator) | `!gm 1` |
| `!tp <x> <y> <z>` | Teleport to coordinates | `!tp 100 80 100` |
| `!tp <player>` | Teleport to a player | `!tp Steve` |
| `!give <itemID> [count]` | Give an item by **numeric ID** | `!give 862 64` |

> Commands are available to **everyone** who joins (no OP system). Fine for a LAN
> server with friends. To restrict them, check `player->name` at the top of each
> handler in `src/packets.c`.

### Popular item IDs for `!give`

The full list is in `include/registries.h` (search for `#define I_`). Some handy ones:

| Item | ID | | Item | ID |
|------|----|----|------|----|
| Stone | 1 | | Diamond | 862 |
| Dirt | 28 | | Diamond Sword | 895 |
| Cobblestone | 35 | | Diamond Pickaxe | 897 |
| Oak Log | 134 | | Iron Ingot | 868 |
| Glass | 195 | | Gold Ingot | 872 |
| Torch | 310 | | Bow | 858 |
| Chest | 319 | | Arrow | 859 |
| Crafting Table | 320 | | Bread | 912 |
| TNT | 710 | | Apple | 857 |

Example: `!give 895 1` gives you a diamond sword.

---

## 🛠 Editable settings reference

All in [`include/config.h`](include/config.h):

| Setting | Default | What it does |
|---------|---------|--------------|
| `WIFI_SSID` | — | Your 2.4 GHz network name |
| `WIFI_PASS` | — | Your WiFi password |
| `SERVER_MOTD` | `"My ESP32 Minecraft Server"` | Text shown in the multiplayer server list |
| `INITIAL_GAMEMODE` | `0` | Starting mode: 0 survival, 1 creative, 2 adventure, 3 spectator (live-changeable with `!gm`) |
| `VIEW_DISTANCE` | `2` | Render distance in chunks. **The knob most worth raising** for nicer play — but it costs CPU (world generation) and RAM. Raise one step at a time and watch the `RAM:` line after a build. |
| `MAX_PLAYERS` | `16` | Max players kept in memory |
| `MAX_BLOCK_CHANGES` | `20000` | How many player block edits are remembered (~6 bytes each, internal SRAM) |

After changing anything, just **build & flash again** (Step 5).

> ⚠️ If you ever edit `sdkconfig.defaults`, PlatformIO won't pick it up until you
> delete the generated `sdkconfig.esp32-s3-n16r8` and rebuild.

---

## 🧯 Troubleshooting

**`Java 21 or newer required` during Step 3**
You have an older Java in PATH. Install JDK 21+ and/or point the script at it:
`PATH="/path/to/jdk-21/bin:$PATH" ./extract_registries.sh`.

**`ModuleNotFoundError: No module named 'intelhex'` during build**
PlatformIO's bundled esptool needs it. Install it into PlatformIO's ESP-IDF Python:
```bash
~/.platformio/penv/.espidf-*/bin/python -m pip install intelhex
```
If it still fails, drop the package next to esptool:
```bash
cp -r "$(python3 -c "import intelhex,os;print(os.path.dirname(intelhex.__file__))")" \
      ~/.platformio/packages/tool-esptoolpy/
```

**Upload fails: `Could not open /dev/ttyS0` / wrong port**
The board is usually `/dev/ttyACM0` (Linux), `/dev/tty.usbmodem*` (macOS), or a
`COMx` port (Windows). It's pinned to `/dev/ttyACM0` in `platformio.ini` — change
`upload_port` / `monitor_port` there to match yours, or delete those lines to
auto-detect. On Linux you may need to be in the `dialout` group:
`sudo usermod -aG dialout $USER` (then log out and back in).

**Board not showing up as a serial port**
Use a **data** USB cable (not charge-only). On some boards you must hold **BOOT**,
tap **RESET**, then release BOOT to enter download mode.

**Server doesn't appear / can't connect**
- Confirm the boot log shows `connected with <your-wifi>` and an IP.
- 2.4 GHz only — double-check you're not on the 5 GHz band of a dual-band router.
- Your Minecraft client must be **exactly 1.21.8**.

**Can't connect after it worked before**
The IP may have changed (DHCP). Re-check the boot log, or set a DHCP reservation.

---

## 🤔 What about the Arduino IDE?

**Not supported, on purpose.** This project is a native **ESP-IDF** application
(it uses `app_main()`, ESP-IDF components, a custom partition table, and PSRAM
settings via `sdkconfig`). The Arduino IDE expects the very different
`setup()`/`loop()` sketch model, so it can't build this project without a major
port — and an unreliable one.

**PlatformIO is the easy path** and handles everything (toolchain, PSRAM, flash
layout) automatically. If you've only ever used the Arduino IDE, just use
[Method A](#method-a--platformio-in-vs-code-easiest) — install VS Code + the
PlatformIO extension and click Upload. It's the same one-click experience.

---

## 🙏 Credits & license

- **Minecraft server implementation:** [bareiron](https://github.com/p2r3/bareiron)
  by **p2r3** — all the hard protocol work. ⭐ them!
- **This repo:** ESP32-S3 N16R8 packaging, one-file config, extra chat commands,
  and this guide.

Licensed under the **GNU GPLv3** (see [`LICENSE`](LICENSE)). If you publish a fork,
it must remain GPLv3 and credit the upstream work.

Minecraft is a trademark of Mojang/Microsoft. This project is not affiliated with
or endorsed by them.
