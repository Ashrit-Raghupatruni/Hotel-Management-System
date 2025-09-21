@echo off
echo Testing Fixed Hotel Management API...
echo.

echo 1. Testing availability endpoint:
curl -s http://localhost:8080/availability
echo.
echo.

echo 2. Testing reservations endpoint:
curl -s http://localhost:8080/reservations
echo.
echo.

echo 3. Testing revenue endpoint:
curl -s http://localhost:8080/revenue
echo.
echo.

echo 4. Testing HTML endpoint:
curl -s -I http://localhost:8080/1.html
echo.

echo 5. Testing CSS endpoint:
curl -s -I http://localhost:8080/styles.css
echo.

echo 6. Testing JS endpoint:
curl -s -I http://localhost:8080/script.js
echo.

echo API testing complete!
echo.
echo Open your browser to: http://localhost:8080/1.html
echo.
pause
