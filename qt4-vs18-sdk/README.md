# Qt 4.8.5 开发包（x64 · MSVC 19.51）

Qt 4.8.5 编译版开发 SDK（非官方安装器，布局对齐官方二进制包），
由 Qt 4.8.5 源码 + Visual Studio 18 Insiders（MSVC 19.51.36246，x64）构建。

## 内容

| 目录 | 说明 |
|------|------|
| `bin/` | 全部 Qt DLL + 开发工具（qmake/moc/uic/rcc/designer/linguist/assistant…）+ MSVC 运行库 DLL |
| `lib/` | 导入库（*.lib）、*.prl、DLL |
| `include/` | 头文件（QtCore/QtGui/QtNetwork/QtSql/QtXml/QtXmlPatterns/QtSvg/QtOpenGL…） |
| `mkspecs/` | 平台描述（用 `win32-msvc2012`，内容为 MSVC19 定制，见 `Qt4.8.5-VS2026升级方案.md`） |
| `plugins/` | 插件（sqldrivers/imageformats/graphicssystems/codecs/…） |
| `translations/` | 翻译文件（*.qm） |
| `src/` | 已编译模块的源码（Qt4 的头文件是转发到 `src/` 的，必须带上，见下） |
| `LICENSE.*` / `LGPL_EXCEPTION.txt` | 许可文件 |

> **为什么必须带 `src/`**：Qt4 的 `include/QtCore/xxx.h` 是转发头，内容形如
> `#include "../../src/corelib/xxx/xxx.h"`。SDK 根目录的 `src/` 与之对应，
> 缺了编译就报 `C1083 打不开 "xxx.h"`。Qt 官方 Qt4 二进制包同样带 `src/`。

**开发工具链可整体重定位**：`bin/qt.conf`（`Prefix=..`）让 qmake 按包自身位置解析所有路径，
整个目录移到任何磁盘位置，qmake/moc/uic 编译链接都正常，无需改环境变量。
（Qt 官方 Qt4 包是不重定位的、绑定安装前缀；本包优于官方。）

## 系统要求

- Windows 10/11 x64
- 已包含 VC++ 运行库（`vcruntime140*.dll` / `msvcp140*.dll` / `concrt140.dll` 已在 `bin/`），
  目标机无需单独装 VC 运行库；Windows 7/8 需另配 UCRT。

## 使用

```
REM 临时设置环境（PowerShell 用 $env:PATH 等价写法）
set PATH=C:\Qt\qt4-vs18-sdk\bin;%PATH%

REM 确认版本与路径
qmake -v
qmake -query QT_INSTALL_PREFIX QT_INSTALL_HEADERS QT_INSTALL_LIBS

REM 在 VS18 x64 环境（VsDevCmd -arch=x64 -host_arch=x64）下编译你的项目
qmake your.pro
nmake
```

- 平台名用 **`win32-msvc2012`**（`-spec win32-msvc2012`）——这是按 MSVC19.51 定制的 mkspec。
- 编译 x64 应用时请保证 VsDevCmd 用 `-arch=x64 -host_arch=x64`（整树是 x64，应用必须同位数）。

## 运行时注意事项（插件路径）

Qt4 应用**运行时**加载插件的位置来自编译进 QtCore4.dll 的前缀
（本包为构建时的 `C:/Qt/qt4-vs18-src`，在别的机器/目录不存在）。处理方式任选其一：

1. **设置环境变量**（推荐，在脚本/启动器里设一次）：
   ```
   set QT_PLUGIN_PATH=C:\Qt\qt4-vs18-sdk\plugins
   ```
2. 在**应用 exe 旁**放一个 `qt.conf`，用绝对路径指向 SDK：
   ```
   [Paths]
   Prefix=C:/Qt/qt4-vs18-sdk
   ```
3. 若把包放到构建时的 `C:/Qt/qt4-vs18-src` 路径（仅本机），插件自动能找到。

> 注意：这里说的是**你的应用运行时**，与开发期编译（qmake 已完全重定位）无关。

## 模块

已启用：core、gui、network、sql（sqlite）、xml、xmlpatterns、svg、opengl（desktop，固定管线）、test、help、designer、QAx。
未启用：webkit、script、qt3support、phonon、declarative、multimedia、openssl、openvg。

## 构建验证（本包实测）

```
QMake version 2.01a
Using Qt version 4.8.5 in C:\Qt\qt4-vs18-sdk\lib
SQL_DRIVER_AVAILABLE=1
OPENGL_VALID=1  OPENGL_VERSION=4.6.0 NVIDIA
APP_EXIT=0
```

## 说明

- 详细构建/踩坑记录见同目录 `Qt4.8.5-VS2026升级方案.md`。
- 源码未打包（官方二进制包也不带源码）。
