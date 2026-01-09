@echo off
REM C++20 标准库演示程序编译脚本

REM 设置编译器和编译选项
set COMPILER=g++
set CXX_STANDARD=-std=c++20
set LIBS=
set OUTPUT_DIR=.

REM 显示编译信息
echo ========================================================
echo            C++20 标准库演示程序编译脚本
echo ========================================================
echo 编译器: %COMPILER%
echo C++标准: %CXX_STANDARD%
echo 输出目录: %OUTPUT_DIR%
echo ========================================================

REM 编译各个演示程序
echo.
echo 开始编译演示程序...

REM 1. 编译容器库演示
echo.
echo 1. 编译容器库演示 (containers_demo.cpp)
%COMPILER% -o %OUTPUT_DIR%\containers_demo.exe containers_demo.cpp %CXX_STANDARD% %LIBS%
if %ERRORLEVEL% equ 0 (
    echo    编译成功: containers_demo.exe
) else (
    echo    编译失败: containers_demo.cpp
)

REM 2. 编译算法库演示
echo.
echo 2. 编译算法库演示 (algorithms_demo.cpp)
%COMPILER% -o %OUTPUT_DIR%\algorithms_demo.exe algorithms_demo.cpp %CXX_STANDARD% %LIBS%
if %ERRORLEVEL% equ 0 (
    echo    编译成功: algorithms_demo.exe
) else (
    echo    编译失败: algorithms_demo.cpp
)

REM 3. 编译实用工具库演示
echo.
echo 3. 编译实用工具库演示 (utility_demo.cpp)
%COMPILER% -o %OUTPUT_DIR%\utility_demo.exe utility_demo.cpp %CXX_STANDARD% %LIBS%
if %ERRORLEVEL% equ 0 (
    echo    编译成功: utility_demo.exe
) else (
    echo    编译失败: utility_demo.cpp
)

REM 4. 编译主演示程序
echo.
echo 4. 编译主演示程序 (main_demo.cpp + 所有演示文件)
%COMPILER% -o %OUTPUT_DIR%\standard_library_demo.exe main_demo.cpp containers_demo.cpp algorithms_demo.cpp utility_demo.cpp %CXX_STANDARD% %LIBS%
if %ERRORLEVEL% equ 0 (
    echo    编译成功: standard_library_demo.exe
) else (
    echo    编译失败: main_demo.cpp
)

REM 显示编译结果
echo.
echo ========================================================
echo 编译完成！
echo.
echo 生成的可执行文件:
echo   1. containers_demo.exe     - 容器库演示
echo   2. algorithms_demo.exe     - 算法库演示
echo   3. utility_demo.exe        - 实用工具库演示
echo   4. standard_library_demo.exe - 综合演示程序
echo.
echo 运行方式:
echo   - 运行单个演示: containers_demo.exe
echo   - 运行综合演示: standard_library_demo.exe
echo ========================================================

REM 暂停，以便用户查看结果
pause
