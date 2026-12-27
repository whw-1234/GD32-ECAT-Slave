@echo off
chcp 65001 >nul
title 提交历史（面试演示视图）
cd /d "%~dp0"
set "GIT=D:\GD32_DevTools\07_TortoiseGit\TortoiseGit\bin\git.exe"
if not exist "%GIT%" set "GIT=git.exe"

echo ============================================================
echo   项目演进历史（V1 -^> V8 每一步做了什么，一目了然）
echo   面试演示话术: "这是按真实时间线重建的 9 个提交，
echo   每个提交对应一个功能里程碑，提交信息里有做了什么和为什么"
echo ============================================================
"%GIT%" log --oneline --graph --decorate --all
echo.
echo ---- 数字统计 ----
"%GIT%" log --pretty=format:"%%h %%ad %%s" --date=short
echo.
echo 想看每次具体改了什么文件: 右键本文件夹 -^> TortoiseGit -^> Show log
pause
