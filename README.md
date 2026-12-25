# MCBE Toolbox

![MCBE Toolbox](docs/assets/app_icon.png)

![Version](https://img.shields.io/badge/version-1.0.4-blue)
![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-3.26%2B-064F8C?logo=cmake&logoColor=white)
![Qt](https://img.shields.io/badge/Qt-6.7%2B-41CD52?logo=qt&logoColor=white)
![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20macOS%20%7C%20Linux-lightgrey)
[![License](https://img.shields.io/badge/license-MITNC--1.1-blue)](LICENSE)

[[简体中文](README.zh.md) | **English**]

> This English README was translated by AI and may not be fully accurate.

A toolbox for **Minecraft Bedrock Edition (MCBE)** content creators: convert images / videos / GIFs into block images, block videos, pixel-art structure files or function files; read and write NBT files, convert between Java Edition and Bedrock Edition NBT, serialize and deserialize SNBT, etc.

## Features

- **Block Image / Video Generator**: converts images into block mosaics (PNG), and videos into block mosaic videos (MP4).
- **Pixel-Art Generator**: converts images / videos / GIFs into **MC Pack** packages containing Minecraft Bedrock Edition structure files (`.mcstructure`) or function files (`.mcfunction`), supporting both single-file and per-frame split modes. (Currently the frontend only provides per-frame split mode)
- **Block filtering and management**: filter available blocks by block attributes (transparent, luminous, gravity, etc.), with fallback block (the block used to fill transparent pixels) and block usage statistics support.
- **NBT Editor**: view and edit NBT files, convert between NBT and SNBT, switch endianness, GZip compress / decompress.
- **Auxiliary functions**: once auxiliary functions are enabled, a set of function files is embedded in the **MC Pack**, allowing players to quickly generate/destroy structures and play/pause videos in-game.
- **Multi-threaded generation**: generation tasks run on a background thread, with real-time progress display and mid-way cancellation.
- **Multi-language UI**: built-in Simplified Chinese / English, powered by the runtime translation system [easy_translate](https://github.com/JaderoChan/easy_translate), easy to extend with more languages.
- **Color themes**: built-in light and dark color themes, which can also change automatically with the system.
- **Block data**: block data is stored in JSON format, completely decoupled from the program, and can be updated at runtime, making it easy to update block data or add new blocks later.

## Build

### Requirements

| Item | Requirement |
| --- | --- |
| OS | Windows 10+ / macOS / Linux (the frontend has not yet been specifically adapted for Linux, and there are no prebuilt packages; users can download the source and build it themselves) |
| Compiler | Any compiler supporting C++17 |
| CMake | 3.26 or newer |
| Qt | 6.7 or newer (the `Widgets` and `Network` components are required) |
| Python 3 | Optional, used for build helper scripts (e.g. macOS RPATH fix-up, block color data generation, etc.) |

All third-party dependencies except OpenCV (zlib, nlohmann/json, minizip-ng, mcnbt, easy_translate, QSimpleUpdater) are provided with the repository (under `3rdparty/`), so no extra installation is required; stb_image and nanoflann are single-header libraries placed directly as source files under `backend/src/`.

OpenCV is handled differently: in order to **minimize the size of the final executable as much as possible**, MCBEToolbox does not directly depend on the official full OpenCV build. `3rdparty/opencv` is a git submodule pointing to [mcbetoolbox_opencv](https://github.com/JaderoChan/mcbetoolbox_opencv) — a trimmed version of the OpenCV 4.8.0 source that keeps only the `core`/`imgproc`/`imgcodecs`/`videoio` modules actually used by this project, and is compiled as purely static libraries via `add_subdirectory()`.

### Getting the Source

```bash
git clone --recurse-submodules https://github.com/JaderoChan/MCBEToolbox.git
cd MCBEToolbox
```

If you already cloned the repository without `--recurse-submodules`, you can fetch the OpenCV submodule with the following command:

```bash
git submodule update --init --recursive
```

### Configure and Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

Build outputs are placed under `build/frontend/bin/` (the `MCBEToolbox` executable) and `build/backend/` (the `MCBEToolboxBackend` static library).

Optional packaging steps, if enabled, run automatically after Qt deployment, and all packaged artifacts are output to the `dist/` folder in the repository root: on Windows, `-DCREATE_INSTALLER=ON` generates an Inno Setup installer; on macOS, `-DCREATE_DMG=ON` generates a DMG package; on Linux, `-DCREATE_APPIMAGE=ON` generates an AppImage.

> On Windows, Qt deployment often brings along many component libraries that are not actually used. In this case you can manually trim the dependencies and then generate the Windows installer with the following command:
>
> ```powershell
> powershell -ExecutionPolicy Bypass -File frontend\scripts\create_installer.ps1
> ```
>
> The script reads the project information from the CMake files and accepts the optional arguments `-SourceDir`, `-OutputDir` and `-IsccPath`.

### CMake Options

| Option | Purpose | Default | Notes |
| --- | --- | --- | --- |
| `MCBT_ENABLE_LTO` | Enable link-time optimization (LTO/IPO) for Release builds | `ON` | Falls back automatically with a warning when unsupported by the toolchain |
| `MCBT_OPTIMIZE_FOR_SIZE` | Prefer optimizing for size over speed in Release builds | `OFF` | Significantly reduces binary size when combined with statically linked large dependencies such as OpenCV |
| `KEEP_TERMINAL` | Keep the program's console window (for development and debugging) | `OFF` | **Windows** only |
| `DUMP_TRANSLATION_ID` | Automatically dump the list of text translation IDs to the executable's working directory on exit | `OFF` | Development use only, for extracting text pending translation |
| `EMBED_APP_MANIFEST` | Embed `app.manifest` into the resource file | `OFF` | **Windows** only |
| `DEPLOYQT_AFTER_BUILD` | Automatically run Qt deployment after the build | `ON` | Requires `windeployqt` / `macdeployqt` / `linuxdeployqt` to be available |
| `CREATE_INSTALLER` | Create a Windows installer with Inno Setup after deployment | `OFF` | **Windows** only, requires Inno Setup 6/7 (`ISCC.exe`) to be available |
| `CREATE_DMG` | Create a DMG package with create-dmg after deployment | `OFF` | **macOS** only, requires `create-dmg` to be available |
| `CREATE_APPIMAGE` | Create an AppImage package with linuxdeployqt after deployment | `OFF` | **Linux** only, requires `linuxdeployqt` to be available |

## Tech Stack and Third-Party Libraries

- Languages: C++17, CMake, Python 3
- GUI framework: [Qt 6](https://www.qt.io/)
- Image/video processing: [OpenCV](https://github.com/opencv/opencv), provided as a trimmed, statically built submodule — [mcbetoolbox_opencv](https://github.com/JaderoChan/mcbetoolbox_opencv)
- GIF support: [stb_image](https://github.com/nothings/stb)
- Color matching (KD-Tree nearest-neighbor search): [nanoflann](https://github.com/jlblancoc/nanoflann)
- JSON support: [nlohmann/json](https://github.com/nlohmann/json)
- NBT support: [mcnbt](https://github.com/JaderoChan/mcnbt)
- Compression and packaging: [zlib](https://github.com/madler/zlib), [minizip-ng](https://github.com/zlib-ng/minizip-ng)
- Runtime text translation: [easy_translate](https://github.com/JaderoChan/easy_translate)
- Automatic updates: [QSimpleUpdater](https://github.com/alex-spataru/QSimpleUpdater) (The localization adaptation and interface optimization were carried out by AI [Modify Description](3rdparty/QSimpleUpdater/README.md))
- Minecraft Bedrock archive LevelDB support: [Mojang/LevelDB](https://github.com/Mojang/leveldb)（Zlib support has been added through AI: [Modify Description](3rdparty/leveldb/README.md)）

## Screenshots

![Pixel-Art Generator](docs/assets/screenshots/pixel_art_generator_dark_en.png)

![NBT Editor](docs/assets/screenshots/nbt_editor_dark_en.png)

## Known Limitations and Roadmap

The current design and implementation have some limitations (such as the minimum compatible game version (1.21.50), block placement direction assumptions, etc.); see [限制说明](docs/限制.md) for details (Chinese only); planned future work is tracked in [TODO](docs/TODO.md).

## License

Released under the [MITNC-1.1](LICENSE) license: free to use, modify and distribute, but no scraping or training by certain AI entities.

## Author

**頔珞JaderoChan** · [GitHub](https://github.com/JaderoChan) · c_dl_cn@outlook.com

## A Few Words

Almost all the code in this project is "traditional programming" and "hand-crafted", and it performs well in interaction details, UI consistency, and program performance. The place where AI has the most involvement is probably localisation translation and documentation writing (writing documentation really is more painful than writing code — perhaps my inner world is just too rich, and existing human languages cannot express my thoughts).

> For projects that heavily use AI, I will clearly note it in the project documentation, because I want to keep a clear boundary between my hand-crafted projects and AI projects. Perhaps I am not ready to fully embrace the AI era yet.

The icon of this program was obtained by modifying an AI-generated SVG, and it is not very pretty. If anyone can help create a new icon, I would be extremely grateful! In addition, the program title and some coined terms (such as "pixel-art video") do not feel quite apt or natural; if you have better ideas, you can contact me.

Finally, due to an accident in my sophomore year, I suffered right-side hemiplegia. Without good health and academic qualifications, finding a job is almost a pipe dream, and with the arrival of AI, taking online orders has become increasingly difficult — going a whole month without seeing a single order is now commonplace, which has left me with almost no source of income. So if you think this project is helpful to you, I hope you can give it a little support — a cup of milk tea is enough — or give the project a star. It would be a huge encouragement to me!

## Support the Author

[![paypal_logo](docs/assets/pp-logo-200px.png)](https://www.paypal.com/paypalme/JaderoChan)

You can donate me via PayPal: [paypal.me/JaderoChan](https://www.paypal.com/paypalme/JaderoChan)

> Remember to leave a note
