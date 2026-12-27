@echo off
chcp 65001 >nul
title 一键推送到 GitHub
cd /d "%~dp0"

rem TortoiseGit 自带的 git 优先（D 盘），找不到就用系统 git
set "GIT=D:\GD32_DevTools\07_TortoiseGit\TortoiseGit\bin\git.exe"
if not exist "%GIT%" set "GIT=git.exe"

echo ============================================================
echo   EtherCAT 从站项目 —— 一键推送到 GitHub
echo ============================================================

rem 第一次使用: 询问仓库地址并记住
"%GIT%" remote get-url origin >nul 2>&1
if errorlevel 1 (
    echo.
    echo  [首次使用] 请先在 GitHub 网页上创建一个空仓库
    echo  （github.com -^> 右上角 + -^> New repository -^> 名字填 GD32-ECAT-Slave
    echo    -^> 选 Public -^> 不要勾选 README -^> Create）
    echo  然后把仓库地址粘贴到下面（形如 https://github.com/你的用户名/GD32-ECAT-Slave.git ）
    echo.
    set /p REPO_URL=仓库地址:
    "%GIT%" remote add origin "%REPO_URL%"
)

echo.
echo 正在推送（第一次会弹出 GitHub 登录窗口，登录一次以后免登录）...
"%GIT%" push -u origin main --tags
if errorlevel 1 goto FAIL

echo.
echo ✅ 推送成功！去仓库网页刷新即可看到提交历史
echo    （地址就是你创建仓库时的网页）
echo ============================================================
pause
exit /b 0

:FAIL
echo.
echo ❌ 推送失败。常见原因:
echo   1. 没网/没开代理 —— GitHub 需要网络可达
echo   2. 仓库地址填错 —— 右键项目文件夹 -^> TortoiseGit -^> Settings -^> Git -^> Remote 修改
echo   3. 登录窗口关掉了 —— 重新运行本脚本再试一次
pause
exit /b 1
