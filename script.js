// Hotel Management System - Frontend JavaScript
const API_BASE_URL = 'http://localhost:8080';

// Utility function to display messages
function showMessage(elementId, message, isError = false) {
    const element = document.getElementById(elementId);
    element.textContent = message;
    element.style.color = isError ? 'red' : 'green';
    element.style.display = 'block';
    
    // Auto-hide after 5 seconds
    setTimeout(() => {
        element.style.display = 'none';
    }, 5000);
}

// Utility function to format JSON data for display
function formatJSON(data) {
    return JSON.stringify(data, null, 2);
}

// Book Room Function
async function bookRoom() {
    const form = document.getElementById('bookRoomForm');
    const formData = new FormData(form);
    
    // Convert form data to JSON
    const bookingData = {
        fullName: formData.get('fullName'),
        contactNumber: formData.get('contactNumber'),
        emailAddress: formData.get('emailAddress'),
        idProof: formData.get('idProof'),
        checkInDate: formData.get('checkInDate'),
        checkInTime: formData.get('checkInTime'),
        checkOutDate: formData.get('checkOutDate'),
        checkOutTime: formData.get('checkOutTime'),
        numberOfNights: parseInt(formData.get('numberOfNights')),
        adults: parseInt(formData.get('adults')),
        children: parseInt(formData.get('children')),
        roomType: formData.get('roomType'),
        paymentMethod: formData.get('paymentMethod'),
        advanceDeposit: parseInt(formData.get('advanceDeposit') || '0'),
        billingAddress: formData.get('billingAddress') || '',
        earlyCheckIn: formData.has('earlyCheckIn'),
        lateCheckOut: formData.has('lateCheckOut'),
        accessibilityRequirements: formData.has('accessibilityRequirements'),
        extraBed: formData.has('extraBed'),
        babyCot: formData.has('babyCot'),
        mealPreference: formData.get('mealPreference')
    };

    try {
        const response = await fetch(`${API_BASE_URL}/book`, {
            method: 'POST',
            headers: {
                'Content-Type': 'application/json',
            },
            body: JSON.stringify(bookingData)
        });

        const result = await response.json();
        
        if (result.success) {
            const message = `Booking successful!\nReservation ID: ${result.reservationID}\nRoom Number: ${result.roomNumber}\nTotal Amount: $${result.totalAmount}\nAdvance Deposit: $${result.advanceDeposit}\nRemaining Balance: $${result.remainingBalance}`;
            showMessage('bookingResult', message);
            form.reset(); // Clear the form
        } else {
            showMessage('bookingResult', `Error: ${result.message}`, true);
        }
    } catch (error) {
        showMessage('bookingResult', `Network error: ${error.message}`, true);
        console.error('Booking error:', error);
    }
}

// Cancel Reservation Function
async function cancelReservation() {
    const form = document.getElementById('cancelReservationForm');
    const formData = new FormData(form);
    const reservationID = parseInt(formData.get('reservationID'));

    if (!reservationID) {
        showMessage('cancelResult', 'Please enter a valid reservation ID', true);
        return;
    }

    try {
        const response = await fetch(`${API_BASE_URL}/cancel`, {
            method: 'POST',
            headers: {
                'Content-Type': 'application/json',
            },
            body: JSON.stringify({ reservationID })
        });

        const result = await response.json();
        
        if (result.success) {
            const message = `Reservation cancelled successfully!\nRefund Amount: $${result.refundAmount || 0}`;
            showMessage('cancelResult', message);
            form.reset();
        } else {
            showMessage('cancelResult', `Error: ${result.message}`, true);
        }
    } catch (error) {
        showMessage('cancelResult', `Network error: ${error.message}`, true);
        console.error('Cancellation error:', error);
    }
}

// View Reservations Function
async function viewReservations() {
    try {
        const response = await fetch(`${API_BASE_URL}/reservations`);
        const result = await response.json();
        
        const output = document.getElementById('output');
        
        if (result.success) {
            if (result.reservations.length === 0) {
                output.textContent = 'No reservations found.';
            } else {
                let displayText = '===== RESERVATIONS LIST =====\n\n';
                result.reservations.forEach((res, index) => {
                    displayText += `Reservation ${index + 1}:\n`;
                    displayText += `ID: ${res.reservationID}\n`;
                    displayText += `Guest: ${res.fullName}\n`;
                    displayText += `Contact: ${res.contactNumber}\n`;
                    displayText += `Email: ${res.emailAddress}\n`;
                    displayText += `Check-in: ${res.checkInDate} ${res.checkInTime}\n`;
                    displayText += `Check-out: ${res.checkOutDate} ${res.checkOutTime}\n`;
                    displayText += `Nights: ${res.numberOfNights}\n`;
                    displayText += `Guests: ${res.adults} adults, ${res.children} children\n`;
                    displayText += `Room: ${res.roomType} #${res.roomNumber}\n`;
                    displayText += `Payment: ${res.paymentMethod}\n`;
                    displayText += `Total: $${res.totalAmount}\n`;
                    displayText += `Status: ${res.isBooked ? 'Booked' : 'Cancelled'}\n`;
                    displayText += '----------------------------\n\n';
                });
                output.textContent = displayText;
            }
        } else {
            output.textContent = `Error: ${result.message}`;
        }
    } catch (error) {
        document.getElementById('output').textContent = `Network error: ${error.message}`;
        console.error('View reservations error:', error);
    }
}

// Check Room Availability Function
async function checkRoomAvailability() {
    try {
        const response = await fetch(`${API_BASE_URL}/availability`);
        const result = await response.json();
        
        const output = document.getElementById('output');
        
        if (result.success) {
            const message = `Room Availability:\nAvailable Rooms: ${result.availableRooms}\nOccupied Rooms: ${result.occupiedRooms}\nTotal Rooms: ${result.totalRooms}`;
            output.textContent = message;
        } else {
            output.textContent = `Error: ${result.message}`;
        }
    } catch (error) {
        document.getElementById('output').textContent = `Network error: ${error.message}`;
        console.error('Availability check error:', error);
    }
}

// View Revenue Function
async function viewRevenue() {
    try {
        const response = await fetch(`${API_BASE_URL}/revenue`);
        const result = await response.json();
        
        const output = document.getElementById('output');
        
        if (result.success) {
            const message = `Revenue Report:\nTotal Revenue: $${result.totalRevenue}\nActive Reservations: ${result.activeReservations}`;
            output.textContent = message;
        } else {
            output.textContent = `Error: ${result.message}`;
        }
    } catch (error) {
        document.getElementById('output').textContent = `Network error: ${error.message}`;
        console.error('Revenue view error:', error);
    }
}

// Event Listeners
document.addEventListener('DOMContentLoaded', function() {
    // Book Room form submission
    document.getElementById('bookRoomForm').addEventListener('submit', function(e) {
        e.preventDefault();
        bookRoom();
    });

    // Cancel Reservation form submission
    document.getElementById('cancelReservationForm').addEventListener('submit', function(e) {
        e.preventDefault();
        cancelReservation();
    });

    // Button click handlers
    document.getElementById('viewReservationsBtn').addEventListener('click', viewReservations);
    document.getElementById('checkAvailabilityBtn').addEventListener('click', checkRoomAvailability);
    document.getElementById('viewRevenueBtn').addEventListener('click', viewRevenue);

    // Auto-calculate number of nights when dates change
    const checkInDate = document.getElementById('checkInDate');
    const checkOutDate = document.getElementById('checkOutDate');
    const numberOfNights = document.getElementById('numberOfNights');

    function calculateNights() {
        if (checkInDate.value && checkOutDate.value) {
            const checkIn = new Date(checkInDate.value);
            const checkOut = new Date(checkOutDate.value);
            const diffTime = Math.abs(checkOut - checkIn);
            const diffDays = Math.ceil(diffTime / (1000 * 60 * 60 * 24));
            numberOfNights.value = diffDays;
        }
    }

    checkInDate.addEventListener('change', calculateNights);
    checkOutDate.addEventListener('change', calculateNights);

    // Set minimum date to today for check-in
    const today = new Date().toISOString().split('T')[0];
    checkInDate.min = today;
    
    // Update check-out minimum date when check-in date changes
    checkInDate.addEventListener('change', function() {
        if (this.value) {
            checkOutDate.min = this.value;
        }
    });

    console.log('Hotel Management System initialized');
    console.log('Make sure the C++ server is running on http://localhost:8080');
});
