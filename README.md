# esp32-mcserver

A playable **Minecraft Java Edition 1.21.8** server that runs on an **ESP32-S3 N16R8**
(16 MB flash + 8 MB octal PSRAM). Join it from a vanilla 1.21.8 client over your LAN.

It does real Minecraft: world generation (caves + biomes), block place/break,
crafting, chests, fluid flow, mobs, chat, and world persistence to flash — all on
a ~$8 microcontroller.

> Built on top of [**bareiron**](https://github.com/p2r3/bareiron) by p2r3 — the
> hard part (a from-scratch C implementation of the Minecraft server protocol) is
> theirs. This repo adds a ready-to-flash ESP32-S3 N16R8 build setup and docs.
> Licensed **GPLv3**, same as bareiron (see `LICENSE`).

---

## Hardware

- ESP32-S3 with **16 MB flash + 8 MB PSRAM** (a board marked **N16R8**)
- USB cable for flashing
- A 2.4 GHz WiFi network (ESP32 has no 5 GHz)

## What you need installed

| Tool | Why | Note |
|------|-----|------|
| [PlatformIO Core](https://docs.platformio.org/en/latest/core/installation/index.html) (`pio`) | builds & flashes the firmware | `pipx install platformio` |
| **Java 21+** | the registry dump (a Minecraft data generator) needs it | `java -version` must be ≥ 21 |
| **Node.js** (or Bun/Deno) | post-processes the registry dump | any recent version |

---

## Build & flash

### 1. Generate registry data (once)

The server needs data extracted from a real Minecraft server JAR. This is **not**
committed (it's Mojang's copyrighted data — everyone generates their own).

```bash
# Download the 1.21.8 server.jar into a folder named notchian/
mkdir -p notchian
curl -o notchian/server.jar \
  https://piston-data.mojang.com/v1/objects/6bce4ef400e4efaa63a13d5e6f6b500be969ef81/server.jar

# Dump and process the registries → generates include/registries.h + src/registries.c
./extract_registries.sh
```

If `java -version` reports < 21 but you have a newer JDK installed elsewhere, point
the script at it:

```bash
PATH="/usr/lib/jvm/java-25-openjdk-amd64/bin:$PATH" ./extract_registries.sh
```

### 2. Set your WiFi credentials

Edit `include/globals.h` (lines ~8–9):

```c
#define WIFI_SSID "your-ssid"
#define WIFI_PASS "your-password"
```

> ⚠️ These live in a committed file. Don't `git push` your real credentials to a
> public fork.

### 3. Build and upload

```bash
pio run                 # build firmware
pio run -t upload       # flash to the board
pio device monitor      # watch boot log; it prints the server's IP
```

Connect your Minecraft **1.21.8** client to that IP (default port `25565`).

---

## Try it without hardware (PC build)

bareiron also builds as a normal PC server — handy for testing the protocol before
flashing:

```bash
gcc src/*.c -O2 -Iinclude -o bareiron && ./bareiron   # listens on localhost:25565
```

---

## Configuration knobs

All in `include/globals.h`:

| Define | Default | Notes |
|--------|---------|-------|
| `MAX_PLAYERS` | 16 | already generous for an MCU |
| `VIEW_DISTANCE` | 2 | **the knob most worth raising** for nicer play; costs CPU (worldgen) + RAM |
| `MAX_BLOCK_CHANGES` | 20000 | world-edit budget; ~6 bytes each, in internal SRAM |
| `GAMEMODE` | 0 | 0 survival, 1 creative |
| `WIFI_SSID` / `WIFI_PASS` | — | your network |

After any change, check the `RAM:` line printed by `pio run` — leave headroom for
the WiFi/LWIP runtime heap.

> ⚠️ **Changing `sdkconfig.defaults` doesn't take effect on its own.** PlatformIO
> caches a generated `sdkconfig.esp32-s3-n16r8`. Delete it and rebuild:
> `rm sdkconfig.esp32-s3-n16r8 && pio run`.

### Using the 8 MB PSRAM for a bigger world (optional, advanced)

By default the world-edit array stays in fast internal SRAM (bareiron's design — it
targets PSRAM-less chips). To host a much larger editable world you can move
`block_changes` into PSRAM and crank `MAX_BLOCK_CHANGES` way up.

The clean way is dynamic allocation: change `block_changes` in `src/globals.c` from a
static array to a pointer set via `heap_caps_malloc(sizeof(BlockChange) *
MAX_BLOCK_CHANGES, MALLOC_CAP_SPIRAM)`, and replace the ~10 `sizeof(block_changes)`
uses (in `src/serialize.c` and `src/main.c`) with `sizeof(BlockChange) *
MAX_BLOCK_CHANGES`.

(The simpler `EXT_RAM_BSS_ATTR` route hits an "unplaced orphan section" linker error
with the WiFi libs in IDF 6.0.1 — avoid it.) **Test on real hardware** before relying
on either; PSRAM placement can fail at boot in ways the build won't catch.

---

## Troubleshooting

- **`Java 21 or newer required`** during registry dump — use a newer JDK (see step 1).
- **`ModuleNotFoundError: No module named 'intelhex'`** during `pio run` — the bundled
  esptool needs it. Install into PlatformIO's ESP-IDF venv:
  ```bash
  ~/.platformio/penv/.espidf-*/bin/python -m pip install intelhex
  ```
  If it persists, drop the `intelhex` package next to `esptool.py`:
  ```bash
  cp -r $(python3 -c "import intelhex,os;print(os.path.dirname(intelhex.__file__))") \
        ~/.platformio/packages/tool-esptoolpy/
  ```
- **Edited `sdkconfig.defaults`, nothing changed** — delete the generated
  `sdkconfig.esp32-s3-n16r8` and rebuild.

---

## Credits & license

- Server implementation: [**bareiron**](https://github.com/p2r3/bareiron) by p2r3 (GPLv3).
- This repo: ESP32-S3 N16R8 build configuration, docs, and packaging.

Licensed under **GPLv3** — see `LICENSE`. If you publish a fork, you must keep it GPLv3
and credit the upstream work.
