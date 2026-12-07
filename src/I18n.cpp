#include "I18n.h"
#include "Config.h"

#include <QHash>

QString I18n::tr(const char* text) {
    return tr(QString::fromUtf8(text));
}

int I18n::language() {
    return Config::instance().language();
}

QString I18n::tr(const QString& text) {
    if (Config::instance().language() != 1)
        return text;

    static const QHash<QString, QString> en = {
        // 通用
        {QStringLiteral("确定"), QStringLiteral("OK")},
        {QStringLiteral("取消"), QStringLiteral("Cancel")},
        {QStringLiteral("提示"), QStringLiteral("Info")},
        {QStringLiteral("确认"), QStringLiteral("Confirm")},
        {QStringLiteral("浏览"), QStringLiteral("Browse")},
        {QStringLiteral("关闭"), QStringLiteral("Close")},
        {QStringLiteral("移除"), QStringLiteral("Remove")},
        {QStringLiteral("-"), QStringLiteral("-")},

        // 主窗口 / 工具栏
        {QStringLiteral("添加存档"), QStringLiteral("Add Save")},
        {QStringLiteral("立即备份全部"), QStringLiteral("Backup All")},
        {QStringLiteral("刷新"), QStringLiteral("Refresh")},
        {QStringLiteral("设置"), QStringLiteral("Settings")},
        {QStringLiteral("恢复"), QStringLiteral("Restore")},
        {QStringLiteral("工具栏"), QStringLiteral("Toolbar")},
        {QStringLiteral("名称"), QStringLiteral("Name")},
        {QStringLiteral("修改时间"), QStringLiteral("Modified")},
        {QStringLiteral("大小"), QStringLiteral("Size")},
        {QStringLiteral("位置"), QStringLiteral("Location")},
        {QStringLiteral("备份"), QStringLiteral("Backup")},
        {QStringLiteral("替换"), QStringLiteral("Replace")},
        {QStringLiteral("详细信息"), QStringLiteral("Details")},
        {QStringLiteral("属性"), QStringLiteral("Properties")},
        {QStringLiteral("打开所在位置"), QStringLiteral("Open Location")},
        {QStringLiteral("复制到..."), QStringLiteral("Copy To...")},
        {QStringLiteral("转移到..."), QStringLiteral("Move To...")},
        {QStringLiteral("移除条目"), QStringLiteral("Remove Entry")},
        {QStringLiteral("备份目录：%1    |    存档数：%2"), QStringLiteral("Backup dir: %1    |    Saves: %2")},

        // 备份相关提示
        {QStringLiteral("已备份到：\n%1"), QStringLiteral("Backed up to:\n%1")},
        {QStringLiteral("备份失败："), QStringLiteral("Backup failed: ")},
        {QStringLiteral("已备份 %1 个存档到：\n%2"), QStringLiteral("Backed up %1 saves to:\n%2")},
        {QStringLiteral("尚未添加任何存档文件夹。"), QStringLiteral("No save folder added yet.")},
        {QStringLiteral("自动备份完成，共 %1 个存档。"), QStringLiteral("Auto backup done: %1 saves.")},
        {QStringLiteral("程序仍在后台运行，可从系统托盘恢复。"), QStringLiteral("Running in background. Restore from the system tray.")},

        // 替换 / 恢复
        {QStringLiteral("选择外部存档替换"), QStringLiteral("Replace with External Save")},
        {QStringLiteral("选择替换的存档"), QStringLiteral("Select Save to Replace With")},
        {QStringLiteral("选择的存档与当前存档的文件数量或类型不一致，是否确定替换？"), QStringLiteral("The selected save differs from the current save in file count or type. Replace anyway?")},
        {QStringLiteral("替换完成。"), QStringLiteral("Replace finished.")},
        {QStringLiteral("替换失败："), QStringLiteral("Replace failed: ")},
        {QStringLiteral("该存档暂无备份。请先执行“备份”。"), QStringLiteral("No backup for this save. Run Backup first.")},
        {QStringLiteral("选择要用于替换的备份："), QStringLiteral("Choose a backup to replace with:")},
        {QStringLiteral("选择备份"), QStringLiteral("Choose Backup")},
        {QStringLiteral("选择要用于恢复的备份："), QStringLiteral("Choose a backup to restore:")},
        {QStringLiteral("恢复完成。"), QStringLiteral("Restore finished.")},
        {QStringLiteral("恢复失败："), QStringLiteral("Restore failed: ")},
        {QStringLiteral("已备份原存档：\n%1"), QStringLiteral("Original save backed up:\n%1")},

        // 复制 / 转移 / 移除
        {QStringLiteral("复制完成：\n%1"), QStringLiteral("Copied to:\n%1")},
        {QStringLiteral("复制失败："), QStringLiteral("Copy failed: ")},
        {QStringLiteral("已转移到：\n%1"), QStringLiteral("Moved to:\n%1")},
        {QStringLiteral("转移失败："), QStringLiteral("Move failed: ")},
        {QStringLiteral("从列表中移除“%1”？\n（不会删除磁盘上的文件）"), QStringLiteral("Remove \"%1\" from the list?\n(Files on disk are not deleted)")},
        {QStringLiteral("从列表中移除 %1 个条目？\n（不会删除磁盘上的文件）"), QStringLiteral("Remove %1 entries from the list?\n(Files on disk are not deleted)")},

        // 文件/文件夹选择
        {QStringLiteral("选择存档文件夹"), QStringLiteral("Choose Save Folder")},
        {QStringLiteral("选择复制目标位置"), QStringLiteral("Choose Copy Destination")},
        {QStringLiteral("选择转移目标位置"), QStringLiteral("Choose Move Destination")},
        {QStringLiteral("选择文件夹位置"), QStringLiteral("Choose Folder Location")},
        {QStringLiteral("选择图标文件"), QStringLiteral("Choose Icon File")},
        {QStringLiteral("图标或程序 (*.ico *.png *.jpg *.jpeg *.bmp *.exe *.lnk);;所有文件 (*.*)"), QStringLiteral("Icon or program (*.ico *.png *.jpg *.jpeg *.bmp *.exe *.lnk);;All files (*.*)")},
        {QStringLiteral("选择备份目录"), QStringLiteral("Choose Backup Directory")},
        {QStringLiteral("选择 Documents 文件夹"), QStringLiteral("Choose Documents Folder")},

        // 属性对话框
        {QStringLiteral("列表名："), QStringLiteral("List name:")},
        {QStringLiteral("关联游戏："), QStringLiteral("Game:")},
        {QStringLiteral("文件夹位置："), QStringLiteral("Folder location:")},
        {QStringLiteral("自定义图标："), QStringLiteral("Custom icon:")},

        // 替换对话框
        {QStringLiteral("替换存档"), QStringLiteral("Replace Save")},
        {QStringLiteral("当前存档"), QStringLiteral("Current Save")},
        {QStringLiteral("备份存档"), QStringLiteral("Backup")},
        {QStringLiteral("位置："), QStringLiteral("Location:")},
        {QStringLiteral("大小："), QStringLiteral("Size:")},
        {QStringLiteral("修改时间："), QStringLiteral("Modified:")},
        {QStringLiteral("大小不同（当前 %1，备份 %2）。\n"), QStringLiteral("Size differs (current %1, backup %2).\n")},
        {QStringLiteral("修改时间不同（当前 %1，备份 %2）。"), QStringLiteral("Modified time differs (current %1, backup %2).")},
        {QStringLiteral("两个文件夹的大小和修改时间相同。"), QStringLiteral("Both folders have the same size and modified time.")},
        {QStringLiteral("用备份替换当前存档（当前内容将被删除）"), QStringLiteral("Replace current save with backup (current contents will be deleted)")},
        {QStringLiteral("保留当前存档（不进行替换）"), QStringLiteral("Keep current save (no replace)")},
        {QStringLiteral("替换完成后删除该备份"), QStringLiteral("Delete the backup after replacing")},

        // 详细信息
        {QStringLiteral("文件数量："), QStringLiteral("File count:")},
        {QStringLiteral("备份历史："), QStringLiteral("Backup history:")},
        {QStringLiteral("（暂无备份）"), QStringLiteral("(No backups)")},

        // 设置对话框
        {QStringLiteral("自动备份"), QStringLiteral("Auto Backup")},
        {QStringLiteral("备份频率："), QStringLiteral("Frequency:")},
        {QStringLiteral("关闭"), QStringLiteral("Off")},
        {QStringLiteral("每天"), QStringLiteral("Daily")},
        {QStringLiteral("每小时"), QStringLiteral("Hourly")},
        {QStringLiteral("每周"), QStringLiteral("Weekly")},
        {QStringLiteral("每月"), QStringLiteral("Monthly")},
        {QStringLiteral("每次启动时"), QStringLiteral("On Startup")},
        {QStringLiteral("备份时间："), QStringLiteral("Time:")},
        {QStringLiteral("每周几："), QStringLiteral("Day of week:")},
        {QStringLiteral("周一"), QStringLiteral("Mon")},
        {QStringLiteral("周二"), QStringLiteral("Tue")},
        {QStringLiteral("周三"), QStringLiteral("Wed")},
        {QStringLiteral("周四"), QStringLiteral("Thu")},
        {QStringLiteral("周五"), QStringLiteral("Fri")},
        {QStringLiteral("周六"), QStringLiteral("Sat")},
        {QStringLiteral("周日"), QStringLiteral("Sun")},
        {QStringLiteral("每月第几天："), QStringLiteral("Day of month:")},
        {QStringLiteral("备份位置"), QStringLiteral("Backup Location")},
        {QStringLiteral("目录："), QStringLiteral("Directory:")},
        {QStringLiteral("留空则使用默认目录："), QStringLiteral("Leave empty to use the default directory:")},
        {QStringLiteral("语言："), QStringLiteral("Language:")},
        {QStringLiteral("中文"), QStringLiteral("Chinese")},
        {QStringLiteral("English"), QStringLiteral("English")},
        {QStringLiteral("存档覆盖："), QStringLiteral("On backup:")},
        {QStringLiteral("每次询问"), QStringLiteral("Ask every time")},
        {QStringLiteral("创建新备份"), QStringLiteral("Create new backup")},
        {QStringLiteral("覆盖旧备份"), QStringLiteral("Overwrite old backup")},
        {QStringLiteral("单击关闭时："), QStringLiteral("On close:")},
        {QStringLiteral("退出程序"), QStringLiteral("Exit")},
        {QStringLiteral("最小化到任务栏"), QStringLiteral("Minimize to tray")},
        {QStringLiteral("每次均询问"), QStringLiteral("Ask every time")},
        {QStringLiteral("语言更改将在下次启动时生效。"), QStringLiteral("Language change takes effect after restart.")},

        // 备份/关闭询问对话框
        {QStringLiteral("检测到已有备份，请选择备份方式："), QStringLiteral("Existing backup detected. Choose:")},
        {QStringLiteral("保持此选择"), QStringLiteral("Keep this choice")},
        {QStringLiteral("备份存档"), QStringLiteral("Backup Save")},
        {QStringLiteral("关闭操作"), QStringLiteral("Close Action")},
        {QStringLiteral("请选择关闭窗口时的操作："), QStringLiteral("Choose what to do when closing the window:")},
        {QStringLiteral("退出程序"), QStringLiteral("Exit")},
        {QStringLiteral("最小化到任务栏"), QStringLiteral("Minimize to tray")},

        // 恢复询问
        {QStringLiteral("恢复存档"), QStringLiteral("Restore Save")},
        {QStringLiteral("检测到已有存档文件，请选择处理方式："), QStringLiteral("Existing save files detected. Choose an action:")},
        {QStringLiteral("备份原存档"), QStringLiteral("Backup original")},
        {QStringLiteral("直接覆盖"), QStringLiteral("Overwrite directly")},

        // 导览向导
        {QStringLiteral("SaveManager 初始设置"), QStringLiteral("SaveManager Setup")},
        {QStringLiteral("开始"), QStringLiteral("Start")},
        {QStringLiteral("首次使用需要完成以下设置：\n1. 确认 Documents 文件夹位置\n2. 选择需要管理的游戏存档文件夹"), QStringLiteral("Complete the following setup:\n1. Confirm the Documents folder\n2. Select the save folders to manage")},
        {QStringLiteral("Documents 文件夹"), QStringLiteral("Documents Folder")},
        {QStringLiteral("手动选择"), QStringLiteral("Choose Manually")},
        {QStringLiteral("选择存档文件夹"), QStringLiteral("Select Save Folders")},
        {QStringLiteral("添加需要备份或管理的游戏存档文件夹。"), QStringLiteral("Add game save folders to back up or manage.")},
        {QStringLiteral("添加文件夹"), QStringLiteral("Add Folder")},
        {QStringLiteral("移除所选"), QStringLiteral("Remove Selected")},
        {QStringLiteral("完成"), QStringLiteral("Finish")},
        {QStringLiteral("设置完成，点击“完成”开始使用。"), QStringLiteral("Setup complete. Click Finish to start.")},
        {QStringLiteral("下一步"), QStringLiteral("Next")},
        {QStringLiteral("上一步"), QStringLiteral("Back")},

        // 托盘
        {QStringLiteral("显示主窗口"), QStringLiteral("Show Main Window")},
        {QStringLiteral("退出"), QStringLiteral("Exit")},
    };

    return en.value(text, text);
}
