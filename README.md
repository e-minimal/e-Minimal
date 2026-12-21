# e-Minimal firmware

[![Support e-Minimal on Ko-fi](https://img.shields.io/badge/Ko--fi-Support%20e--Minimal-FF5E5B?logo=ko-fi&logoColor=white)](https://ko-fi.com/saiduth)

Website: [e-minimal.github.io/e-Minimal](https://e-minimal.github.io/e-Minimal/)

e-Minimal is open-source firmware for a home-built e-ink reader. The reader uses an ESP32-S3 and a 7.8" e-ink
panel (1872 x 1404) with an IT8951 controller.

This firmware is based on [CrossPoint Reader](https://github.com/crosspoint-reader/crosspoint-reader). Refer to
[Acknowledgements](#acknowledgements).

e-Minimal is not affiliated with or endorsed by the CrossPoint Reader project, Xteink or Waveshare.

## Features

From CrossPoint:

- Read EPUB 2 and 3, XTC and XTCH, TXT and Markdown files from a microSD card.
- Use hyphenation, kerning, bookmarks, footnotes, dictionary lookup and custom fonts.
- Find books in a library with covers, recent books, series and genre views.
- Send files from a phone or a computer over Wi-Fi (web page or WebDAV).
- Read OPDS catalogues.

Added by e-Minimal:

- **Display driver:** an IT8951 driver with partial updates and automatic waveform selection.
- **Five keys:** four keys below the screen and a power key, with a power menu.
- **Phone setup:** set up Wi-Fi and enter text from a phone. The device has no keyboard.
- **SD card update:** install a new firmware version from the SD card. The device shows a confirm screen first.
- **Web access control:** an access code and access levels for the file transfer pages.

## Hardware

| Part | Requirement |
|---|---|
| MCU | ESP32-S3 module with 8 MB octal PSRAM: **N16R8** (16 MB flash) or **N8R8** (8 MB flash). Example: ESP32-S3-DevKitC-1 |
| Display | 7.8" e-ink panel, 1872 x 1404, with an IT8951 controller board (SPI) |
| Storage | microSD card on the SDMMC pins (1-bit mode) |
| Keys | Five push buttons, each connected to ground |
| Battery (optional) | LiPo cell with a MAX17048 fuel gauge on I2C |

Do not use a module with less than 8 MB of PSRAM. Do not use a module with quad PSRAM (for example N8R2).

The flash size sets which build to use:

| Flash | Build | Updates |
|---|---|---|
| 16 MB (N16R8) | `eminimal` | From the SD card, or over USB |
| 8 MB (N8R8) | `eminimal_8mb` | Over USB only |

The firmware is approximately 4.9 MB. A 16 MB flash holds two copies, so the device can install an update from
the SD card. An 8 MB flash holds one copy only, so you must update it over USB.

### Pin connections

| Signal | GPIO | | Signal | GPIO |
|---|---|---|---|---|
| Display SCLK | 14 | | Key Back | 7 |
| Display MOSI | 16 | | Key Confirm | 6 |
| Display MISO | 17 | | Key Up | 4 |
| Display CS | 18 | | Key Down | 5 |
| Display HRDY (busy) | 38 | | Key Power | 15 |
| Display reset | 40 | | SD CLK / CMD / D0 | 12 / 11 / 13 |
| Display power enable | 39 | | SD power switch | 21 |
| Fuel gauge SDA / SCL | 41 / 42 | | USB detect | 9 |

Keep GPIO 33 to 37 free. The PSRAM uses these pins.

## Install

Get the files from the [Releases](https://github.com/e-minimal/e-Minimal/releases) page. Use the files for your
flash size.

| File | Use |
|---|---|
| `e-minimal-<version>-full.bin` | First install on a 16 MB module, over USB |
| `e-minimal-<version>-update.bin` | Update on a 16 MB module, from the SD card |
| `e-minimal-<version>-8mb-full.bin` | First install on an 8 MB module, over USB |
| `e-minimal-<version>-8mb-update.bin` | Update on an 8 MB module, over USB |
| `SHA256SUMS.txt` | Checksums of the files |

### First install over USB

1. Install [esptool](https://docs.espressif.com/projects/esptool/).
2. Connect the board to the computer with a USB cable.
3. Write the full file at address 0x0:

   ```sh
   esptool --chip esp32s3 write-flash 0x0 e-minimal-<version>-full.bin
   ```

The full file replaces all data in the flash. Your books and settings on the SD card do not change.

### Update from the SD card (16 MB only)

1. Copy the update file to the SD card.
2. On the device, open **Global Settings > Display & System > SD Card Firmware Update**.
3. Select the file.
4. Compare the SHA-256 on the screen with the value in `SHA256SUMS.txt`.
5. Confirm the update.

If the device does not start, use recovery mode: hold **Up** and press **Power**. Then select the file.

### Update over USB (8 MB)

Write the update file at address 0x10000:

```sh
esptool --chip esp32s3 write-flash 0x10000 e-minimal-<version>-8mb-update.bin
```

## Build from source

You need [PlatformIO](https://platformio.org/) and git.

```sh
git clone --recursive https://github.com/e-minimal/e-Minimal.git
cd e-Minimal
pio run -e eminimal              # build for 16 MB flash
pio run -e eminimal -t upload    # build and write over USB
pio device monitor -e eminimal   # serial console
```

For an 8 MB module, use `-e eminimal_8mb`.

`eminimal` is the default environment, so `pio run` without `-e` also builds it. This repository builds firmware
for e-Mini only.

Run the host unit tests:

```sh
pio run -e eminimal -t unit-tests
```

The build makes these files from sources. Do not edit them:

- `src/network/html/*.generated.h`, from `src/network/html/*.html`
- `lib/I18n/I18nKeys.h` and `lib/I18n/I18nStrings.*`, from `lib/I18n/translations/*.yaml`

### Flash layout

| Build | Flash | App slots | Data |
|---|---|---|---|
| `eminimal` | 16 MB | Two slots for the app. One slot is active, the other slot receives an update. | `partitions_eminimal.csv` |
| `eminimal_8mb` | 8 MB | One slot for the app. | `partitions_eminimal_8mb.csv` |

The release files come from the `release-eminimal.yml` workflow. Development is done on the `dev` branch. To make
a release, set `[eminimal] version` in `platformio.ini` to the new version and merge `dev` into `master`. The
workflow then builds the files and publishes the release with the tag `eminimal-v<version>`. A push to `master`
that does not change the version makes no release.

## Use the device

### Keys

The device has five keys: four keys below the screen and a **Power** key. From left to right, the four keys are
**Back**, **Select**, **Up** and **Down**.

| Key | Action |
|---|---|
| Up / Down | Move the cursor. In the reader, go to the next or previous page. |
| Select | Open the item. In the reader, open the reader menu. |
| Hold Select | Open more options for the item. In the reader, do the **Hold Select Action** (highlight, dictionary or bookmark). |
| Back | Go back one level. In the reader, go to Home. |
| Hold Power (approximately 0.7 s) | Open the **Quick Menu**: Reader, Sleep, Global Settings, Refresh Screen. |
| Hold Power (approximately 1 s) while the device sleeps | Wake the device. |
| Power + Down | Take a screenshot. |
| Hold Up, then press Power | Start recovery mode (update from the SD card). |

To change the key order, open **Settings > Controls > Remap Front Buttons**. To change the page direction, use
**Page Turn Buttons**. To turn Up and Down with the screen, set **Orient Front Buttons** to On.

To change the screen orientation, open **Global Settings > Display & System > Display Orientation**.

### Text entry

The device has no keyboard. When you must type text, select one of these:

- **This reader:** use Up and Down to move along the keys, Select to type a key, and hold Select to finish.
- **Phone:** scan the QR code with a phone and type on the phone.

### SD card folders

The device makes these folders on the SD card when they are missing:

| Folder | Contents |
|---|---|
| `/Books`, `/Manga` | Books (the library finds books in all folders) |
| `/sleep` | Pictures for the sleep screen |
| `/fonts` | Extra fonts |
| `/dictionaries` | StarDict dictionaries |
| `/screenshots` | Screenshots |

The device keeps its settings and state in `/.crosspoint/` and `/.e-minimal/`.

### Send files from a phone or a computer

1. On Home, select **File Transfer**.
2. Select **Join a Network** to use your Wi-Fi network, or **Create Hotspot** to make a network on the device.
3. Scan the first QR code to join the network (hotspot only).
4. Scan the second QR code, or type the address on the screen.
5. If the page asks for a code, type the 6-digit code from the device screen.

The web page lets you upload, download, move and delete files. It also has pages for settings, fonts
and dictionaries. You can also use WebDAV. Turn it on in **Global Settings > Display & System >
Security > WebDAV**.

Security settings (**Global Settings > Display & System > Security**):

- **Web Access Code:** a phone without the QR code must type a 6-digit code.
- **Phone Access:** Full, Upload Only or Read Only.
- **Auto-stop File Transfer:** stop the file transfer after a time with no use.

### Dictionary

The reader uses StarDict dictionaries. A dictionary has an `.idx` file and a `.dict` or `.dict.dz` file.

1. Open **Settings > Reader > Manage Dictionaries**.
2. Select **Add Dictionary**, then scan the QR code.
3. On the web page, upload a `.zip` or `.tar.gz` file, or the loose files.

You can also copy the dictionary folder to `/dictionaries/<name>/` on the SD card. The `.idx` file must not be
compressed.

To look up a word, open the reader menu and select **Look Up**. Or hold Select. Then select the line and the word.

### Fonts

To add a font, do one of these:

- Open **Settings > Reader > Download Fonts** while the device has Wi-Fi.
- Upload a `.cpfont` file on the **Fonts** page of the web interface.
- Copy a font folder to `/fonts/` on the SD card.

For fonts and font tools, refer to the
[CrossPoint fonts repository](https://github.com/crosspoint-reader/crosspoint-fonts).

### Troubleshooting

| Problem | Action |
|---|---|
| The phone cannot open the web page | Make sure that the phone is on the same network as the device. Turn off a VPN. Type the IP address from the screen. |
| The Wi-Fi network drops | Move nearer to the router, or use **Create Hotspot**. The device uses 2.4 GHz networks only. |
| An upload fails | Make sure that the SD card has free space. Refresh the page and try again. |
| A saved Wi-Fi password does not work | Select **Forget Network**, then enter the password again. |
| The device does not start after an update | Use recovery mode: hold **Up**, then press **Power**. |

## Known limits

- The firmware images are not signed. The confirm screen and the SHA-256 are the only checks.
- The firmware does not verify HTTPS certificates (OPDS and font downloads).
- Saved passwords on the SD card are obfuscated, not encrypted. Keep the SD card safe.
- **Check for Updates** is not available. Use the SD card or USB to update.
- The board has no clock chip.

## Repository layout

| Path | Contents |
|---|---|
| `src/` | The application: activities (screens), stores, network servers |
| `lib/` | Libraries: EPUB engine, renderer, fonts, HAL |
| `freeink-sdk/` | Submodule: display, input, storage and board support (a fork of FreeInk SDK) |
| `scripts/` | Build-time generators (web pages, fonts, translations) |
| `test/` | Host unit tests |

To contribute, refer to [CONTRIBUTING.md](CONTRIBUTING.md).

## Acknowledgements

e-Minimal is built on the work of these projects. Each project uses the MIT licence.

- [CrossPoint Reader](https://github.com/crosspoint-reader/crosspoint-reader): the reading engine, the user
  interface and the web tools. e-Minimal started as a fork of the CrossPoint `develop` branch.
- FreeInk SDK: board profiles, display drivers, input and power. The `freeink-sdk/` submodule is a fork of it
  ([e-minimal/freeink-sdk](https://github.com/e-minimal/freeink-sdk)). Its own `NOTICE` names the original
  authors.

If a problem is not specific to e-Minimal (for example EPUB layout or fonts), report it to CrossPoint.

For third-party components and their licences, refer to [NOTICE.md](NOTICE.md).

## Support

e-Minimal is free. If you want to support the work, you can donate on Ko-fi:
[ko-fi.com/saiduth](https://ko-fi.com/saiduth).

## Licence

MIT. Refer to [LICENSE](LICENSE) and [NOTICE.md](NOTICE.md).

The circuit board and case designs of the device are not in this repository.
