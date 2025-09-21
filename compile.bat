@echo off
echo Compiling Hotel Management System...

REM Try to compile the working version first
echo Compiling server_working.cpp...
g++ -std=c++17 server_working.cpp -o server_working.exe
if %errorlevel% equ 0 (
    echo SUCCESS: server_working.exe compiled successfully!
    echo.
    echo To run: server_working.exe
    echo This version demonstrates all the hotel management functions.
    echo.
) else (
    echo FAILED: Could not compile server_working.cpp
    echo Make sure you have g++ installed and in your PATH.
    echo.
)

REM Try to compile the simple server
echo Compiling server_simple.cpp...
g++ -std=c++17 server_simple.cpp -o server_simple.exe
if %errorlevel% equ 0 (
    echo SUCCESS: server_simple.exe compiled successfully!
    echo.
    echo To run: server_simple.exe
    echo This version has a basic HTTP server structure.
    echo.
) else (
    echo FAILED: Could not compile server_simple.cpp
    echo.
)

REM Try to compile the HTTP server
echo Compiling server_http.cpp...
g++ -std=c++17 server_http.cpp -o server_http.exe -lws2_32
if %errorlevel% equ 0 (
    echo SUCCESS: server_http.exe compiled successfully!
    echo.
    echo To run: server_http.exe
    echo This version provides a real HTTP server for web integration.
    echo Open http://localhost:8080/1.html in your browser!
    echo.
) else (
    echo FAILED: Could not compile server_http.cpp
    echo Make sure you have the Windows SDK installed.
    echo.
)

REM Try to compile the original server (might fail due to missing libraries)
echo Compiling server.cpp...
g++ -std=c++17 server.cpp -o server.exe
if %errorlevel% equ 0 (
    echo SUCCESS: server.exe compiled successfully!
    echo.
    echo To run: server.exe
    echo This version requires proper HTTP and JSON libraries.
    echo.
) else (
    echo FAILED: Could not compile server.cpp
    echo This is expected - it needs proper HTTP and JSON libraries.
    echo Use server_working.exe or server_http.exe instead for testing.
    echo.
)

echo.
echo === COMPILATION COMPLETE ===
echo.
echo RECOMMENDED: 
echo - Use server_working.exe for testing all functions
echo - Use server_http.exe for web integration with your frontend
echo Both work without external dependencies!
echo.
pause
