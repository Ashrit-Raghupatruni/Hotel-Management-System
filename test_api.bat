@echo off
echo Testing Hotel Management API...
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

echo 4. Testing booking endpoint:
curl -X POST http://localhost:8080/book -H "Content-Type: application/json" -d "{\"fullName\":\"Test User\",\"contactNumber\":\"1234567890\",\"emailAddress\":\"test@example.com\",\"idProof\":\"A1234567\",\"checkInDate\":\"2024-03-01\",\"checkInTime\":\"15:00\",\"checkOutDate\":\"2024-03-03\",\"checkOutTime\":\"11:00\",\"numberOfNights\":2,\"adults\":1,\"children\":0,\"roomType\":\"Single\",\"paymentMethod\":\"Credit/Debit Card\",\"advanceDeposit\":50,\"billingAddress\":\"123 Test St\",\"earlyCheckIn\":false,\"lateCheckOut\":false,\"accessibilityRequirements\":false,\"extraBed\":false,\"babyCot\":false,\"mealPreference\":\"Veg\"}"
echo.
echo.

echo 5. Testing updated availability:
curl -s http://localhost:8080/availability
echo.
echo.

echo API testing complete!
echo.
echo To view the web interface, open: http://localhost:8080/1.html
echo.
pause
