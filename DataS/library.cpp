#include <iostream>
#include <string>
#include <iomanip>  // for setw and setfill
#include <sstream>
#include <ctime> // for current date
using namespace std;

void checkGender() {
    string gender;

    cout << "Enter your gender (male/female): ";
    cin >> gender;
    for (auto &c : gender) {
        c = tolower(c);
    }
    if (gender == "male" || gender == "female") {
        cout << "Access granted\n";
    } else {
        cout << "Invalid input. Please enter 'male' or 'female'\n";
    }
}



bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}
//It is divisible by 4 and not divisible by 100
//OR
//
//It is divisible by 400

int getDaysInMonth(int month, int year) {
    switch (month) {
        case 2://February has 28 or 29 days (leap year)
            if (isLeapYear(year)) {
                return 29;
            } else {
                return 28;
            }
            //If isLeapYear(year) is true, return 29.
            //
            //Otherwise, return 28.
        case 4: case 6: case 9: case 11:
            return 30;//April (4), June (6), September (9), or November (11)
        default:
            return 31;
    }
}

bool isAtLeast18(int day, int month, int year) {

    time_t t = time(0);//return current time
    tm *now = localtime(&t);//
    int curr_day = now->tm_mday;
    int curr_month = now->tm_mon + 1;
    int curr_year = now->tm_year + 1900;

    // Calculate the age
    int age = curr_year - year;
    if (curr_month < month || (curr_month == month && curr_day < day)) {

        age--;
    }



    return age >= 18;
}




bool isValidDate(int &day, int &month, int &year) {
    string dob;
    cout << "Enter your date of birth (DD-MM-YYYY)/(01-01-2000): ";
    cin >> dob;

    if (dob.length() != 10 || dob[2] != '-' || dob[5] != '-') {
        cout << "Invalid format! Use DD-MM-YYYY (e.g., 01-01-2000).\n";
        return false;
    }

        day = stoi(dob.substr(0, 2));
        month = stoi(dob.substr(3, 2));
        year = stoi(dob.substr(6, 4));


    if (month < 1 || month > 12) {//1-12
        cout << "Invalid month!" << endl;
        return false;
    }
    int maxDay = getDaysInMonth(month, year);
    if (day < 1 || day > maxDay) {
        cout << "Invalid day for the given month and year!" << endl;
        return false;
    }

    cout << "Your valid date of birth is: "
         << setfill('0') << setw(2) << day << "-"
         << setfill('0') << setw(2) << month << "-"
         << setfill('0') << setw(4) << year << endl;

    return true;
}





int main() {
    int day, month, year;

    checkGender();
    if (!isValidDate(day, month, year)) {
        return 1;
    }
    if (!isAtLeast18(day, month, year)) {
        cout << "You must be at least 18 years old.\n";
        return 1;
    }

    cout << "You are above 18 years old.\n";
    return 0;


}
