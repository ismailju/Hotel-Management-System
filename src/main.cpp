#include <iostream>
#include "../include/DateUtils.h"

using namespace std;

int main() {
    cout << "=== DateUtils Test Cases ===" << endl << endl;
    
    // Test 1: Valid Date Validation
    cout << "Test 1: Date Validation" << endl;
    cout << "2025-08-21 (valid): " << (DateUtils::isValidDate("2025-08-21") ? "✓ Valid" : "✗ Invalid") << endl;
    cout << "2025-13-01 (invalid month): " << (DateUtils::isValidDate("2025-13-01") ? "✓ Valid" : "✗ Invalid") << endl;
    cout << "2025-02-30 (invalid day): " << (DateUtils::isValidDate("2025-02-30") ? "✓ Valid" : "✗ Invalid") << endl;
    cout << "2024-02-29 (leap year): " << (DateUtils::isValidDate("2024-02-29") ? "✓ Valid" : "✗ Invalid") << endl;
    cout << "invalid-date: " << (DateUtils::isValidDate("invalid-date") ? "✓ Valid" : "✗ Invalid") << endl;
    cout << endl;
    
    // Test 2: Days Between Dates
    cout << "Test 2: Days Between Dates" << endl;
    string d1 = "2025-08-21";
    string d2 = "2025-08-25";
    cout << "Days between " << d1 << " and " << d2 << ": " << DateUtils::daysBetweenDates(d1, d2) << " days" << endl;
    
    d1 = "2025-08-25";
    d2 = "2025-08-21";
    cout << "Days between " << d1 << " and " << d2 << ": " << DateUtils::daysBetweenDates(d1, d2) << " days" << endl;
    cout << endl;
    
    // Test 3: Check-in/Check-out Validation (Hotel Use Case)
    cout << "Test 3: Hotel Check-in/Check-out Validation" << endl;
    string checkIn = "2025-08-21";
    string checkOut = "2025-08-20";
    cout << "Check-in: " << checkIn << ", Check-out: " << checkOut;
    cout << " -> " << (DateUtils::isCheckOutAfterCheckIn(checkIn, checkOut) ? "✓ Valid" : "✗ Invalid") << endl;
    
    checkOut = "2025-08-23";
    cout << "Check-in: " << checkIn << ", Check-out: " << checkOut;
    cout << " -> " << (DateUtils::isCheckOutAfterCheckIn(checkIn, checkOut) ? "✓ Valid" : "✗ Invalid") << endl;
    cout << endl;
    
    // Test 4: Current Date
    cout << "Test 4: Current Date" << endl;
    cout << "Current date: " << DateUtils::getCurrentDate() << endl;
    cout << endl;
    
    // Test 5: Future Date Check
    cout << "Test 5: Future Date Check" << endl;
    cout << "2025-12-31 is in future: " << (DateUtils::isDateInFuture("2025-12-31") ? "✓ Yes" : "✗ No") << endl;
    cout << "2020-01-01 is in future: " << (DateUtils::isDateInFuture("2020-01-01") ? "✓ Yes" : "✗ No") << endl;
    cout << endl;
    
    // Test 6: Date Formatting
    cout << "Test 6: Date Formatting" << endl;
    cout << "2025-08-21 formatted: " << DateUtils::formatDate("2025-08-21") << endl;
    cout << "2025-12-25 formatted: " << DateUtils::formatDate("2025-12-25") << endl;
    cout << endl;
    
    // Test 7: Day of Week
    cout << "Test 7: Day of Week" << endl;
    cout << "2025-08-21 is a: " << DateUtils::getDayOfWeek("2025-08-21") << endl;
    cout << "2025-12-25 is a: " << DateUtils::getDayOfWeek("2025-12-25") << endl;
    cout << endl;
    
    // Test 8: Add Days to Date
    cout << "Test 8: Add Days to Date" << endl;
    string baseDate = "2025-08-21";
    cout << "Add 5 days to " << baseDate << ": " << DateUtils::addDaysToDate(baseDate, 5) << endl;
    cout << "Add 30 days to " << baseDate << ": " << DateUtils::addDaysToDate(baseDate, 30) << endl;
    cout << "Subtract 10 days from " << baseDate << ": " << DateUtils::addDaysToDate(baseDate, -10) << endl;
    cout << endl;
    
    // Test 9: Hotel Booking Scenario
    cout << "Test 9: Hotel Booking Scenario" << endl;
    string bookingCheckIn = "2025-08-25";
    string bookingCheckOut = "2025-08-28";
    
    if (DateUtils::isValidDate(bookingCheckIn) && DateUtils::isValidDate(bookingCheckOut)) {
        if (DateUtils::isCheckOutAfterCheckIn(bookingCheckIn, bookingCheckOut)) {
            int nights = DateUtils::daysBetweenDates(bookingCheckIn, bookingCheckOut);
            cout << "Booking valid!" << endl;
            cout << "Check-in: " << DateUtils::formatDate(bookingCheckIn) << endl;
            cout << "Check-out: " << DateUtils::formatDate(bookingCheckOut) << endl;
            cout << "Duration: " << nights << " nights" << endl;
        } else {
            cout << "Invalid booking: Check-out must be after check-in" << endl;
        }
    } else {
        cout << "Invalid dates provided" << endl;
    }
    
    cout << endl << "=== All Tests Complete ===" << endl;
    
    return 0;
}
