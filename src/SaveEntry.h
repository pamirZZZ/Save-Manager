#pragma once

#include <QString>

// 一条存档文件夹记录。
struct SaveEntry {
    QString name;       // 列表名
    QString path;       // 文件夹位置（存档的绝对路径）
    QString game;       // 关联游戏
    QString icon;       // 自定义图标路径（空表示默认文件夹图标）
    QString backupRel;  // 备份文件夹相对 exe 的路径（用于恢复与整体搬移）
};
