#pragma once

#include <qstring.h>

/**
 * 提取方块材质至临时目录并返回其路径。
 *
 * @return 提取失败时返回空字符串。
 */
QString getExtractedBlockTexturesDirPath();
