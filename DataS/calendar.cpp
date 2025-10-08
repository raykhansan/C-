#include <iostream>
#include <iomanip>  // for setw and setfill
using namespace std;

// Function to check if a year is a leap year
bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

// Function to get the maximum days in a month
int getDaysInMonth(int month, int year) {
    switch (month) {
        case 2:
            return isLeapYear(year) ? 29 : 28;
        case 4: case 6: case 9: case 11:
            return 30;
        default:
            return 31;
    }
}

int checkCalendar() {
    int day, month, year;

    cout << "Enter your date of birth:\n";
    cout << "Year: ";
    cin >> year;

    cout << "Month (1-12): ";
    cin >> month;

    cout << "Day: ";
    cin >> day;

    // Validate month
    if (month < 1 || month > 12) {
        cout << "Invalid month!" << endl;
        return 1;
    }

    // Validate day
    int maxDay = getDaysInMonth(month, year);
    if (day < 1 || day > maxDay) {
        cout << "Invalid day for the given month and year!" << endl;
        return 1;
    }

    // Print formatted date of birth in DD-MM-YYYY
    cout << "Your valid date of birth is: ";
    cout << setfill('0') << setw(2) << day << "-"
         << setfill('0') << setw(2) << month << "-"
         << setfill('0') << setw(4) << year << endl;

    return 0;
}

int main() {
    checkCalendar();
    return 0;
}
