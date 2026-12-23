@echo off
setlocal EnableExtensions DisableDelayedExpansion
if not exist "%~dp0BatterySentinel.exe" (
    echo Keep BatterySentinel-Diagnostics.cmd next to BatterySentinel.exe.
    pause
    exit /b 1
)
start "" "%~dp0BatterySentinel.exe" --diagnostics
