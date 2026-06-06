if not exist lib mkdir lib

curl -fsSL -o raylib-5.5_win64_mingw-w64.zip https://github.com/raysan5/raylib/releases/download/5.5/raylib-5.5_win64_mingw-w64.zip
tar -xf raylib-5.5_win64_mingw-w64.zip
move raylib-5.5_win64_mingw-w64 lib\raylib
del raylib-5.5_win64_mingw-w64.zip

if %ERRORLEVEL% neq 0 (
    echo setup failed.
    exit /b %ERRORLEVEL%
) else (
    echo setup success.
)
