# SaveManager

一款轻量级的 Windows 11 游戏存档管理工具。用户指定存档文件夹后，可完成备份、恢复、替换、复制与转移。

## 功能

- 可移植运行，支持静态编译为单文件 exe（无需任何 DLL / 插件目录）
- 首次启动导览：定位 Documents 文件夹并选择需要管理的存档
- 「图标 + 列表」界面；右键菜单：备份 / 恢复 / 选择外部存档替换 / 详细信息 / 属性
- 属性中可自定义列表名、关联游戏、文件夹位置、自定义图标
- 自动备份：每天 / 每小时 / 每周 / 每月 / 每次启动时；备份目录默认 exe 同级 `backup`
- 备份覆盖策略：每次询问 / 创建新备份 / 覆盖旧备份
- 恢复：按记录从备份覆盖回存档，覆盖前询问是否备份原存档
- 替换：选择外部存档，自动分析文件数量与类型是否一致（不比较大小）
- 中英文切换；关闭动作（退出 / 最小化到托盘 / 每次询问）；单实例运行

## 构建环境

- Qt 6（测试于 6.8.3，建议 6.5 及以上）
- Visual Studio 2022（MSVC 工具链）或 MinGW
- CMake 3.21+ 与 Ninja

## 动态构建（普通 Qt，运行时需要 Qt DLL）

在「x64 Native Tools Command Prompt for VS 2022」中执行：

```bat
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release ^
      -DCMAKE_PREFIX_PATH=<Qt安装目录>
cmake --build build
```

`<Qt安装目录>` 是 Qt 的安装根目录，例如 `C:\Qt\6.8.3\msvc2022_64`（含 `lib/cmake/Qt6`）。产物为 `build\SaveManager.exe`。

用 `windeployqt` 收集依赖，即可作为便携目录分发：

```bat
<Qt安装目录>\bin\windeployqt.exe --release --no-translations build\SaveManager.exe
```

## 静态构建（单文件 exe）

需要一份**静态编译的 Qt**（编译参数含 `-static -static-runtime`）。可用 Qt 官方源码自行编译（参考 Qt 文档），
也可以用 aqtinstall 获取源码后编译：

```bat
cmake -S <qtbase源码目录> -B <Qt构建目录> -G Ninja -DCMAKE_BUILD_TYPE=Release ^
      -DCMAKE_INSTALL_PREFIX=<静态Qt安装目录>
cmake --build <Qt构建目录> --parallel
cmake --install <Qt构建目录>
```

然后用该静态 Qt 构建本项目：

```bat
cmake -S . -B build-static -G Ninja -DCMAKE_BUILD_TYPE=Release ^
      -DCMAKE_PREFIX_PATH=<静态Qt安装目录> -DSAVEMANAGER_STATIC=ON
cmake --build build-static
```

产物 `build-static\SaveManager.exe` 为单文件，可单独拷贝到任意位置运行。

> 说明：本项目的 CMakeLists 通过 `SAVEMANAGER_STATIC` 开关切换静态/动态链接；
> `CMAKE_PREFIX_PATH` 指向你本机的 Qt（动态或静态）安装目录即可，无需改动源码。

## 配置文件

首次运行后，程序会在 exe 同目录生成 `SaveManager.cfg`，可用文本编辑器直接修改。以 `#` 开头的行是注释。

主要配置项（位于 `[General]` 段）：

| 键 | 含义 |
| --- | --- |
| `DocumentsDir` | Documents 文件夹位置 |
| `BackupDir` | 备份目录；留空表示使用 exe 同目录下的 `backup` |
| `ScheduleMode` | 0 关闭 / 1 每天 / 2 每小时 / 3 每周 / 4 每月 / 5 每次启动时 |
| `ScheduleTime` | 备份时间（HH:mm） |
| `ScheduleDay` | 每周几（1=周一） |
| `ScheduleDayOfMonth` | 每月第几天（1-28） |
| `Language` | 0 中文 / 1 English（重启后生效） |
| `BackupMode` | 0 每次询问 / 1 创建新备份 / 2 覆盖旧备份 |
| `CloseAction` | 0 退出 / 1 最小化到托盘 / 2 每次询问 |

存档条目以 `[Save0]`、`[Save1]` … 段落保存，每个段落包含 `name`、`path`、`game`、`icon`、
`backupRel`（备份相对 exe 的位置，用于整体搬移后恢复）。

## 使用说明

1. 首次启动进入导览向导：确认 Documents 位置并选择存档文件夹。
2. 主界面以「图标 + 列表」显示存档，右键菜单：备份、恢复、选择外部存档替换、详细信息、属性。
3. 「属性」中可修改列表名、关联游戏、文件夹位置与自定义图标。
4. 「备份」按设置新建或覆盖备份（每次询问时带「保持此选择」）。
5. 「恢复」按记录从备份覆盖回存档；覆盖前若存档已有文件，会询问是否先备份原存档。
6. 「选择外部存档替换」：浏览选择外部存档，自动对比文件数量与类型，不一致时提示确认，
   随后可选择是否先备份原存档再覆盖。
7. 在「设置」中配置自动备份、语言、备份覆盖方式与关闭动作。
8. 关闭窗口时按设置退出 / 最小化到托盘 / 每次询问；托盘提示仅在首次最小化时出现。
9. 备份文件夹为 exe 同目录的 `backup`，`backupRel` 记录相对位置，整体搬移软件文件夹后仍可恢复。
