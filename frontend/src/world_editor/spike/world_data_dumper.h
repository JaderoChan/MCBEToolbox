#pragma once

#include <qstring.h>

/** 一个简易小工具，能够提取 LevelDB 中的地图数据，用于研究 LevelDB 的使用并验证工作流的通路。 */
class WorldDataDumper
{
public:
    void setWorldDirectory(QString dir);
    void setOutputDirectory(QString dir);

    /**
     * 提取地图数据至输出目录。
     *
     * 如果地图文件夹名不是 "db" 将会尝试读取 "db" 子文件夹；
     * 如果名为 "db" 的文件夹或子文件夹不存在将失败并返回 false；
     * 如果无法打开 LevelDB 将失败并返回 false。
     */
    bool dump();

private:
    QString worldDir_;
    QString outputDir_;
};
