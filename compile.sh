#!/bin/bash

echo "Compiling Hotel Management System..."

# Try to compile the working version first
echo "Compiling server_working.cpp..."
g++ -std=c++17 server_working.cpp -o server_working
if [ $? -eq 0 ]; then
    echo "SUCCESS: server_working compiled successfully!"
    echo ""
    echo "To run: ./server_working"
    echo "This version demonstrates all the hotel management functions."
    echo ""
else
    echo "FAILED: Could not compile server_working.cpp"
    echo "Make sure you have g++ installed."
    echo ""
fi

# Try to compile the simple server
echo "Compiling server_simple.cpp..."
g++ -std=c++17 server_simple.cpp -o server_simple
if [ $? -eq 0 ]; then
    echo "SUCCESS: server_simple compiled successfully!"
    echo ""
    echo "To run: ./server_simple"
    echo "This version has a basic HTTP server structure."
    echo ""
else
    echo "FAILED: Could not compile server_simple.cpp"
    echo ""
fi

# Try to compile the original server (might fail due to missing libraries)
echo "Compiling server.cpp..."
g++ -std=c++17 server.cpp -o server
if [ $? -eq 0 ]; then
    echo "SUCCESS: server compiled successfully!"
    echo ""
    echo "To run: ./server"
    echo "This version requires proper HTTP and JSON libraries."
    echo ""
else
    echo "FAILED: Could not compile server.cpp"
    echo "This is expected - it needs proper HTTP and JSON libraries."
    echo "Use server_working instead for testing."
    echo ""
fi

echo ""
echo "=== COMPILATION COMPLETE ==="
echo ""
echo "RECOMMENDED: Use server_working for testing"
echo "It demonstrates all functionality without external dependencies."
echo ""
