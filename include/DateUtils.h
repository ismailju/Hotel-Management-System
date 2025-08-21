#ifndef DATEUTILS_H
#define DATEUTILS_H

#include <string>
using namespace std;

class DateUtils {
public:
    // Date validation
    static bool isValidDate(const string& date);
    static bool isDateInFuture(const string& date);
    static bool isCheckOutAfterCheckIn(const string& checkIn, const string& checkOut);
    
    // Date calculations
    static int daysBetweenDates(const string& date1, const string& date2);
    static string getCurrentDate();
    static string addDaysToDate(const string& date, int days);
    
    // Date formatting and parsing
    static string formatDate(const string& date);
    static bool parseDateString(const string& dateStr, int& year, int& month, int& day);
    
    // Date comparisons
    static bool isDate1BeforeDate2(const string& date1, const string& date2);
    static bool isDate1AfterDate2(const string& date1, const string& date2);
    static bool areDatesEqual(const string& date1, const string& date2);
    
    // Utility functions
    static bool isLeapYear(int year);
    static int getDaysInMonth(int month, int year);
    static string getDayOfWeek(const string& date);
    
private:
    // Helper functions
    static bool isValidDateFormat(const string& date);
    static int dateToJulianDay(int year, int month, int day);
    static void julianDayToDate(int julianDay, int& year, int& month, int& day);
};

#endif
