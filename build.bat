@echo off

set CFLAGS=-Wall -Wextra -pedantic -std=c11 -lraylib -lgdi32 -lwinmm
set TARGET_NAME=confectory.exe

if not exist bin mkdir bin

if not exist lib (
    call .\setup.bat
)

if %ERRORLEVEL% neq 0 exit /b %ERRORLEVEL%

@echo on
gcc -Ilib\raylib\include -Llib\raylib\lib src\main.c -o ./bin/%TARGET_NAME% %CFLAGS%
@echo off

if %ERRORLEVEL% neq 0 exit /b %ERRORLEVEL%

echo build success.