#include "../include/DateUtils.h"
#include <iostream>
#include <sstream>
#include <ctime>
#include <iomanip>
using namespace std;

// Check if date string is in valid format (YYYY-MM-DD)
bool DateUtils::isValidDateFormat(const string& date) {
    if (date.length() != 10) return false;
    if (date[4] != '-' || date[1] != '-') return false;
    
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (!isdigit(date[i])) return false;
    }
    return true;
}

// Parse date string into year, month, day
bool DateUtils::parseDateString(const string& dateStr, int& year, int& month, int& day) {
    if (!isValidDateFormat(dateStr)) return false;
    
    stringstream ss(dateStr);
    string token;
    
    // Extract year
    getline(ss, token, '-');
    year = stoi(token);
    
    // Extract month
    getline(ss, token, '-');
    month = stoi(token);
    
    // Extract day
    getline(ss, token);
    day = stoi(token);
    
    return true;
}

// Check if it's a leap year
bool DateUtils::isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

// Get number of days in a month
int DateUtils::getDaysInMonth(int month, int year) {
    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    
    if (month == 2 && isLeapYear(year)) {
        return 29;
    }
    return daysInMonth[month - 1];
}

// Validate if date is a real date
bool DateUtils::isValidDate(const string& date) {
    int year, month, day;
    
    if (!parseDateString(date, year, month, day)) {
        return false;
    }
    
    // Check year range
    if (year < 1900 || year > 2100) return false;
    
    // Check month range
    if (month < 1 || month > 12) return false;
    
    // Check day range
    if (day < 1 || day > getDaysInMonth(month, year)) return false;
    
    return true;
}

// Get current date as string (YYYY-MM-DD)
string DateUtils::getCurrentDate() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    
    stringstream ss;
    ss << (1900 + ltm->tm_year) << "-"
       << setfill('0') << setw(2) << (1 + ltm->tm_mon) << "-"
       << setfill('0') << setw(2) << ltm->tm_mday;
    
    return ss.str();
}

// Convert date to Julian day number for calculations
int DateUtils::dateToJulianDay(int year, int month, int day) {
    int a = (14 - month) / 12;
    int y = year - a;
    int m = month + 12 * a - 3;
    
    return day + (153 * m + 2) / 5 + 365 * y + y / 4 - y / 100 + y / 400 + 1721119;
}

// Convert Julian day back to date
void DateUtils::julianDayToDate(int julianDay, int& year, int& month, int& day) {
    int a = julianDay + 32044;
    int b = (4 * a + 3) / 146097;
    int c = a - (146097 * b) / 4;
    int d = (4 * c + 3) / 1461;
    int e = c - (1461 * d) / 4;
    int m = (5 * e + 2) / 153;
    
    day = e - (153 * m + 2) / 5 + 1;
    month = m + 3 - 12 * (m / 10);
    year = 100 * b + d - 4800 + m / 10;
}

// Calculate days between two dates
int DateUtils::daysBetweenDates(const string& date1, const string& date2) {
    if (!isValidDate(date1) || !isValidDate(date2)) return -1;
    
    int year1, month1, day1;
    int year2, month2, day2;
    
    parseDateString(date1, year1, month1, day1);
    parseDateString(date2, year2, month2, day2);
    
    int julian1 = dateToJulianDay(year1, month1, day1);
    int julian2 = dateToJulianDay(year2, month2, day2);
    
    return julian2 - julian1;
}

// Check if date is in future
bool DateUtils::isDateInFuture(const string& date) {
    if (!isValidDate(date)) return false;
    
    string currentDate = getCurrentDate();
    return daysBetweenDates(currentDate, date) > 0;
}

// Check if checkout date is after checkin date
bool DateUtils::isCheckOutAfterCheckIn(const string& checkIn, const string& checkOut) {
    if (!isValidDate(checkIn) || !isValidDate(checkOut)) return false;
    
    return daysBetweenDates(checkIn, checkOut) > 0;
}

// Compare if date1 is before date2
bool DateUtils::isDate1BeforeDate2(const string& date1, const string& date2) {
    if (!isValidDate(date1) || !isValidDate(date2)) return false;
    
    return daysBetweenDates(date1, date2) > 0;
}

// Compare if date1 is after date2
bool DateUtils::isDate1AfterDate2(const string& date1, const string& date2) {
    if (!isValidDate(date1) || !isValidDate(date2)) return false;
    
    return daysBetweenDates(date2, date1) > 0;
}

// Check if two dates are equal
bool DateUtils::areDatesEqual(const string& date1, const string& date2) {
    if (!isValidDate(date1) || !isValidDate(date2)) return false;
    
    return daysBetweenDates(date1, date2) == 0;
}

// Add days to a date
string DateUtils::addDaysToDate(const string& date, int days) {
    if (!isValidDate(date)) return "";
    
    int year, month, day;
    parseDateString(date, year, month, day);
    
    int julianDay = dateToJulianDay(year, month, day);
    julianDay += days;
    
    julianDayToDate(julianDay, year, month, day);
    
    stringstream ss;
    ss << year << "-"
       << setfill('0') << setw(2) << month << "-"
       << setfill('0') << setw(2) << day;
    
    return ss.str();
}

// Format date for display
string DateUtils::formatDate(const string& date) {
    if (!isValidDate(date)) return "Invalid Date";
    
    int year, month, day;
    parseDateString(date, year, month, day);
    
    string months[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                      "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    
    stringstream ss;
    ss << day << " " << months[month - 1] << " " << year;
    return ss.str();
}

// Get day of week for a date
string DateUtils::getDayOfWeek(const string& date) {
    if (!isValidDate(date)) return "Invalid";
    
    int year, month, day;
    parseDateString(date, year, month, day);
    
    int julianDay = dateToJulianDay(year, month, day);
    int dayOfWeek = (julianDay + 1) % 7;
    
    string days[] = {"Sunday", "Monday", "Tuesday", "Wednesday", 
                    "Thursday", "Friday", "Saturday"};
    
    return days[dayOfWeek];
}
