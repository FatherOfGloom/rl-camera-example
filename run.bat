@echo off

set TARGET_NAME=confectory.exe

call .\build.bat

if %ERRORLEVEL% neq 0 exit /b %ERRORLEVEL%

pushd bin
%TARGET_NAME% %*
popd