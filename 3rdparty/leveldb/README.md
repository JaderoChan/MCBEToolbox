# LevelDB 修改说明

本目录为第三方库 [LevelDB](https://github.com/Mojang/leveldb) 的修改版本，其上游提交为 `23e35d792b9154f922b8b575b12596a4d8664c65`，使用 BSD-3-Clause 开源许可证。

## 修改内容

增加 Zlib 支持以解析基岩版 LevelDB 的块压缩格式。

**具体改动**：

- `include/leveldb/options.h`：在 `CompressionType` 中新增 `kZlibRawCompression = 0x4`。
- `port/port_stdcxx.h`、`port/port_config.h.in`：新增 `port::Zlib_Uncompress()` 解压辅助函数（由 `HAVE_ZLIB` 控制）。
- `table/format.cc`：`ReadBlock()` 支持 `kZlibRawCompression` 解压；类型 `0x2` 在 zstd 不可用时回退尝试标准 zlib。
- `table/table_builder.cc`：写入 `kZlibRawCompression` 时回退为不压缩。
