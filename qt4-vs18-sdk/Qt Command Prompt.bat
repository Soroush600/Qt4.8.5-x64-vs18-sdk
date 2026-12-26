@echo off
REM Qt 4.8.5 x64 (MSVC 19.51) 命令提示符 —— 位置自适应
set "QT_ROOT=%~dp0"
if "%QT_ROOT:~-1%"=="\" set "QT_ROOT=%QT_ROOT:~0,-1%"
set "QT_PLUGIN_PATH=%QT_ROOT%\plugins"
set "PATH=%QT_ROOT%\bin;%PATH%"
if exist "C:\Program Files\Microsoft Visual Studio\18\Insiders\Common7\Tools\VsDevCmd.bat" (
    call "C:\Program Files\Microsoft Visual Studio\18\Insiders\Common7\Tools\VsDevCmd.bat" -arch=x64 -host_arch=x64
) else (
    echo [提示] 未找到 VS18 VsDevCmd.bat，只能使用 Qt 自带工具（qmake/moc/uic），
    echo        编译需要 Visual Studio 18 的 cl/nmake。
)
title Qt 4.8.5 x64 (MSVC 19.51) Command Prompt
echo.
echo  Qt 4.8.5 x64 (MSVC 19.51) 命令提示符
echo  QT_ROOT=%QT_ROOT%
echo  QT_PLUGIN_PATH=%QT_PLUGIN_PATH%
echo  试试: qmake -v ^| qmake -query QT_INSTALL_PREFIX
echo.
cmd /k
