# MCBE Toolbox

![MCBE Toolbox](docs/assets/app_icon.png)

![Version](https://img.shields.io/badge/version-1.0.4-blue)
![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-3.26%2B-064F8C?logo=cmake&logoColor=white)
![Qt](https://img.shields.io/badge/Qt-6.7%2B-41CD52?logo=qt&logoColor=white)
![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20macOS%20%7C%20Linux-lightgrey)
[![License](https://img.shields.io/badge/license-MITNC--1.1-blue)](LICENSE)

[**简体中文** | [English](README.md)]

一个面向 **Minecraft 基岩版（MCBE）** 内容创作者的工具箱：将 图片 / 视频 / GIF 转换为方块图片、方块视频、像素画结构文件或函数文件；对 NBT 文件进行读写、互转 Java 版与基岩版的 NBT、SNBT 的序列化与反序列化等。

## 特点

- **方块图片 / 视频生成器**：将图片转换为方块拼图（PNG），将视频转换为方块拼图视频（MP4）。
- **像素画生成器**：将 图片 / 视频 / GIF 转换为 Minecraft 基岩版结构文件（`.mcstructure`）或函数文件（`.mcfunction`）打包的 **MC Pack**，支持单文件与逐帧拆分两种模式。（当前前端仅提供逐帧拆分模式）
- **方块筛选与管理**：按方块属性（透明、发光、重力等）筛选可用方块，支持 Fallback 方块（透明像素填充方块）与方块用量统计。
- **NBT 编辑器**：查看与编辑 NBT 文件，NBT 与 SNBT 互转，大小端序转换，GZip 压缩 / 解压缩。
- **辅助函数**：启用辅助函数后，会在 **MC Pack** 中嵌入一系列函数文件，玩家可通过这些函数在游戏中快速的生成/销毁结构，以及播放/暂停视频。
- **多线程生成**：生成任务在后台线程执行，支持实时进度显示与中途取消功能。
- **多语言界面**：内置 简体中文 / English，基于 [easy_translate](https://github.com/JaderoChan/easy_translate) 的运行时翻译系统，易于扩展更多语言。
- **颜色主题**：内置亮色与暗色两种颜色主题，也可随系统自动变化。
- **方块数据**：方块数据使用 Json 格式进行存储，与程序完全解耦，可运行时更新，易于后续更新方块数据或增加新的方块。

## 构建

### 环境需求

| 项目 | 要求 |
| --- | --- |
| 操作系统 | Windows 10+ / macOS / Linux（前端暂时没有对 Linux 做针对性适配，也没有预编译包，用户可下载源码自行编译） |
| 编译器 | 支持 C++17 的编译器即可 |
| CMake | 3.26 及以上 |
| Qt | 6.7 及以上（依赖 `Widgets` 与 `Network` 组件） |
| Python 3 | 可选，用于构建的辅助脚本（如 macOS 平台的 RPATH 修复、方块颜色数据生成等） |

除 OpenCV 外的所有第三方依赖（zlib、nlohmann/json、minizip-ng、mcnbt、easy_translate、QSimpleUpdater）已随仓库一同提供（位于 `3rdparty/` 目录下），无需额外安装；stb_image 与 nanoflann 为单头文件库，直接以源码形式放在 `backend/src/` 下。

OpenCV 的处理方式有所不同：为了**最大限度地优化最终可执行程序的体积**，MCBEToolbox 并未直接依赖官方发布的完整 OpenCV 构建。`3rdparty/opencv` 是一个指向 [mcbetoolbox_opencv](https://github.com/JaderoChan/mcbetoolbox_opencv) 的 git 子模块 —— 它是 OpenCV 4.8.0 源码的精简版本，只保留本项目实际用到的 `core`/`imgproc`/`imgcodecs`/`videoio` 模块，并通过 `add_subdirectory()` 以纯静态库的方式编译。

### 获取源码

```bash
git clone --recurse-submodules https://github.com/JaderoChan/MCBEToolbox.git
cd MCBEToolbox
```

如果已经在未加 `--recurse-submodules` 的情况下克隆过仓库，可通过以下命令补充拉取 OpenCV 子模块：

```bash
git submodule update --init --recursive
```

### 配置与构建

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

构建产物位于 `build/frontend/bin/`（可执行文件 `MCBEToolbox`）与 `build/backend/`（静态库 `MCBEToolboxBackend`）下。

如果启用可选的打包步骤，其会在 Qt 部署完成后自动执行，打包产物均输出至仓库根目录的 `dist/` 文件夹下：Windows 下 `-DCREATE_INSTALLER=ON` 会生成 Inno Setup 安装器；macOS 下 `-DCREATE_DMG=ON` 会生成 DMG 包；Linux 下 `-DCREATE_APPIMAGE=ON` 会生成 AppImage。

> 在 Windows 下，Qt 部署之后往往会附带许多实际没有用到的组件库，此时可以手动精简依赖，之后通过以下命令生成 Windows 安装器：
>
> ```powershell
> powershell -ExecutionPolicy Bypass -File frontend\scripts\create_installer.ps1
> ```
>
> 脚本会从 CMake 文件中读取项目信息，并支持可选参数 `-SourceDir`、`-OutputDir`、`-IsccPath`。

### CMake 选项

| 选项 | 作用 | 默认值 | 备注 |
| --- | --- | --- | --- |
| `MCBT_ENABLE_LTO` | 为 Release 构建启用链接时优化（LTO/IPO） | `ON` | 工具链不支持时自动回退并给出警告 |
| `MCBT_OPTIMIZE_FOR_SIZE` | Release 构建优先优化体积而非速度 | `OFF` | 配合静态链接 OpenCV 等大型依赖可显著减小产物体积 |
| `KEEP_TERMINAL` | 保留程序控制台入口（用于开发调试） | `OFF` | 仅 **Windows** 平台下可用 |
| `DUMP_TRANSLATION_ID` | 程序退出后自动提取文本翻译 ID 列表至可执行文件工作目录下 | `OFF` | 仅用于开发阶段提取待翻译文本 |
| `EMBED_APP_MANIFEST` | 将 `app.manifest` 嵌入资源文件 | `OFF` | 仅 **Windows** 平台下可用 |
| `DEPLOYQT_AFTER_BUILD` | 构建结束后自动执行 Qt 部署 | `ON` | 需要保证 `windeployqt` / `macdeployqt` / `linuxdeployqt` 工具可用 |
| `CREATE_INSTALLER` | 部署完成后使用 Inno Setup 打包 Windows 安装器 | `OFF` | 仅 **Windows** 平台下可用，需要保证 Inno Setup 6/7（`ISCC.exe`）可用 |
| `CREATE_DMG` | 部署完成后使用 create-dmg 打包 DMG | `OFF` | 仅 **macOS** 平台下可用，需要保证 `create-dmg` 可用 |
| `CREATE_APPIMAGE` | 部署完成后使用 linuxdeployqt 打包 AppImage | `OFF` | 仅 **Linux** 平台下可用，需要保证 `linuxdeployqt` 可用 |

## 技术栈与第三方库

- 语言：C++17、CMake、Python 3
- GUI 框架：[Qt 6](https://www.qt.io/)
- 图像/视频处理：[OpenCV](https://github.com/opencv/opencv)，以精简且静态编译的子模块形式提供 —— [mcbetoolbox_opencv](https://github.com/JaderoChan/mcbetoolbox_opencv)
- GIF 支持：[stb_image](https://github.com/nothings/stb)
- 颜色匹配（KD-Tree 最近邻搜索）：[nanoflann](https://github.com/jlblancoc/nanoflann)
- Json 支持：[nlohmann/json](https://github.com/nlohmann/json)
- NBT 支持：[mcnbt](https://github.com/JaderoChan/mcnbt)
- 压缩与打包：[zlib](https://github.com/madler/zlib)、[minizip-ng](https://github.com/zlib-ng/minizip-ng)
- 运行时文本翻译：[easy_translate](https://github.com/JaderoChan/easy_translate)
- 程序自动更新：[QSimpleUpdater](https://github.com/alex-spataru/QSimpleUpdater)（通过 AI 进行了本地化适配与界面优化：[修改说明](3rdparty/QSimpleUpdater/README.md)）
- 基岩版存档 LevelDB 支持：[Mojang/LevelDB](https://github.com/Mojang/leveldb)（通过 AI 增加了 Zlib 支持：[修改说明](3rdparty/leveldb/README.md)）

## 界面截图

![像素画生成器](docs/assets/screenshots/pixel_art_generator_dark_zh.png)

![NBT 编辑器](docs/assets/screenshots/nbt_editor_dark_zh.png)

## 已知限制与规划

当前设计与实现存在一些限制（如最低兼容游戏版本（1.21.50）、方块摆放方向假设等），详见 [限制说明](docs/限制.md)；后续开发计划见 [TODO](docs/TODO.md)。

## 许可证

基于 [MITNC-1.1](LICENSE) 发布：可自由使用、修改、分发，但排除特定 AI 机构抓取与训练。

## 作者信息

**頔珞JaderoChan** · [GitHub](https://github.com/JaderoChan) · c_dl_cn@outlook.com

## 有话说

此项目绝大多数代码都是“古法编程”、“手工打造”，交互细节、界面一致性与程序性能都有良好表现。AI 插手内容最多的地方可能是本地化翻译和文档的编写（文档写起来真的比写代码还难受，或许是我的内心世界太丰富了，现有的人类语言没法表达出我的想法吧）。

> 对于大量使用 AI 的项目我会在项目文档中明确注明，因为我希望我手搓的项目能与 AI 项目之间保持清晰的边界，或许我还没有准备好完全融入 AI 时代吧。

此程序的图标是由 AI 生成 SVG 后由我修改得到的，不太漂亮，如果有大佬能帮忙制作新图标的话，不胜感激！另外，程序标题和某些硬造的名词（例如“像素画视频”）感觉也不够贴切和顺口，如果你有更好的想法可以联系我。

最后，我因为大二的一场意外致使右侧肢体偏瘫，在没有健康身体和学历的情况下，找工作几乎是天方夜谭，而由于 AI 的到来，线上接单也越来越困难，一个月看不到一个订单已是家常便饭，这使我几乎丧失了经济来源。所以如果你认为这个项目对你有帮助的话，希望你能小小的支持一下，一杯奶茶就足够了，或者给项目点一个 star，这对我来说是巨大的鼓励！

## 支持作者

![捐赠收款码](docs/assets/donate_pay.jpg)

> 记得留下备注
