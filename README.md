# Hotel Management System - REST API

This project connects a C++ hotel management backend with a web frontend using REST API endpoints.

## Project Structure

```
HotelManagementSystem/
├── server.cpp          # Main C++ REST API server
├── 1.html             # Frontend HTML interface
├── styles.css         # CSS styling
├── script.js          # Frontend JavaScript with API calls
├── hotel.cpp          # Original C++ hotel management system
├── httplib.h          # HTTP library header (simplified)
├── json.hpp           # JSON library header (simplified)
├── CMakeLists.txt     # CMake build configuration
└── README.md          # This file
```

## Features

### REST API Endpoints

- **POST /book** - Book a room
- **POST /cancel** - Cancel a reservation  
- **GET /reservations** - View all reservations
- **GET /availability** - Check room availability
- **GET /revenue** - View total revenue

### Frontend Features

- Complete booking form with all required fields
- Real-time form validation
- Auto-calculation of nights between check-in/out dates
- Dynamic result display
- Responsive design

## Setup Instructions

### Prerequisites

1. **C++ Compiler** (GCC, Clang, or MSVC)
2. **Web Browser** (for frontend)

### Option 1: Quick Compilation (Recommended)

**Windows:**
```bash
# Navigate to the project directory
cd cpp_ project

# Run the compilation script
compile.bat

# Or compile manually:
g++ -std=c++17 server_working.cpp -o server_working.exe
server_working.exe
```

**Linux/macOS:**
```bash
# Navigate to the project directory
cd cpp_ project

# Make the script executable and run it
chmod +x compile.sh
./compile.sh

# Or compile manually:
g++ -std=c++17 server_working.cpp -o server_working
./server_working
```

### Option 2: Using the Original Server (Requires Libraries)

The original `server.cpp` requires proper HTTP and JSON libraries. For a working version without dependencies, use `server_working.cpp` instead.

### Option 2: Using CMake

```bash
# Navigate to the project directory
cd HotelManagementSystem

# Create build directory
mkdir build
cd build

# Generate build files
cmake ..

# Build the project
cmake --build .

# Run the server
./server        # Linux/macOS
./server.exe    # Windows
```

### Option 3: Using the Full Libraries (Production)

For production use, download the actual libraries:

1. **cpp-httplib**: https://github.com/yhirose/cpp-httplib
2. **nlohmann/json**: https://github.com/nlohmann/json

```bash
# Download httplib.h to your project directory
# Download json.hpp to your project directory

# Compile with the full libraries
g++ -std=c++17 -pthread -lssl -lcrypto server.cpp -o server
```

## Running the Application

### 1. Start the C++ Server

```bash
# Run the compiled server
./server        # Linux/macOS
server.exe      # Windows
```

The server will start on `http://localhost:8080` and display:
```
Hotel Management API Server starting on http://localhost:8080
Available endpoints:
  POST /book - Book a room
  POST /cancel - Cancel a reservation
  GET /reservations - View all reservations
  GET /availability - Check room availability
  GET /revenue - View total revenue
  Static files served from current directory
```

### 2. Open the Frontend

Open your web browser and navigate to:
```
http://localhost:8080/1.html
```

## API Usage Examples

### Book a Room (POST /book)

```javascript
const bookingData = {
    fullName: "John Doe",
    contactNumber: "1234567890",
    emailAddress: "john@example.com",
    idProof: "A1234567",
    checkInDate: "2024-01-15",
    checkInTime: "15:00",
    checkOutDate: "2024-01-17",
    checkOutTime: "11:00",
    numberOfNights: 2,
    adults: 2,
    children: 0,
    roomType: "Deluxe",
    paymentMethod: "Credit/Debit Card",
    advanceDeposit: 100,
    billingAddress: "123 Main St",
    earlyCheckIn: false,
    lateCheckOut: false,
    accessibilityRequirements: false,
    extraBed: false,
    babyCot: false,
    mealPreference: "Veg"
};

fetch('http://localhost:8080/book', {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify(bookingData)
})
.then(response => response.json())
.then(data => console.log(data));
```

### Cancel Reservation (POST /cancel)

```javascript
fetch('http://localhost:8080/cancel', {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify({ reservationID: 1234 })
})
.then(response => response.json())
.then(data => console.log(data));
```

### View Reservations (GET /reservations)

```javascript
fetch('http://localhost:8080/reservations')
.then(response => response.json())
.then(data => console.log(data));
```

### Check Availability (GET /availability)

```javascript
fetch('http://localhost:8080/availability')
.then(response => response.json())
.then(data => console.log(data));
```

### View Revenue (GET /revenue)

```javascript
fetch('http://localhost:8080/revenue')
.then(response => response.json())
.then(data => console.log(data));
```

## Room Types and Pricing

- **Single**: $100 per night
- **Double**: $150 per night  
- **Suite**: $200 per night
- **Deluxe**: $300 per night

## Troubleshooting

### Common Issues

1. **Port 8080 already in use**
   - Change the port in `server.cpp` line: `server.listen("localhost", 8080);`
   - Update `script.js` API_BASE_URL accordingly

2. **CORS errors in browser**
   - The server includes CORS headers
   - Make sure you're accessing via `http://localhost:8080` not `file://`

3. **Compilation errors**
   - Ensure C++17 support: `g++ -std=c++17`
   - On Windows, you may need additional libraries

4. **JSON parsing errors**
   - Check that all required fields are provided
   - Verify data types match expected format

### Testing the API

You can test the API endpoints using:

1. **Browser DevTools**: Use the Network tab to monitor requests
2. **curl**: Command-line testing
   ```bash
   curl -X POST http://localhost:8080/book \
        -H "Content-Type: application/json" \
        -d '{"fullName":"Test User","contactNumber":"1234567890",...}'
   ```
3. **Postman**: GUI tool for API testing

## Development Notes

- The server runs on a single thread (simplified implementation)
- Data is stored in memory (not persistent across restarts)
- For production use, consider adding database persistence
- The simplified JSON and HTTP libraries are for demonstration only

## Next Steps

1. Add database persistence (SQLite, MySQL, etc.)
2. Implement user authentication
3. Add input validation and sanitization
4. Implement proper error handling
5. Add logging and monitoring
6. Deploy to production server
