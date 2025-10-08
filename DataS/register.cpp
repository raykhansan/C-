//
// Created by Shwe Eain Si on 09/05/2025.
//
#include "iostream"
#include "string"
#include <iomanip>  // for setw and setfill
#include <fstream>
#include <sstream>
#include <ctime> // for current date
#include <vector>
#include <algorithm>


using namespace std;


bool isValidName(const string& name) {
    return !name.empty() && all_of(name.begin(), name.end(), [](char ch) {
        return isalpha(ch) || isspace(ch);
    });
}

bool isValidGender(string gender) {
    // Convert to lowercase
    transform(gender.begin(), gender.end(), gender.begin(), ::tolower);

    if (gender == "male" || gender == "female") {
        return true;
    } else {
        return false;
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

bool isValidDate(const string& dob, int& day, int& month, int& year) {
    if (dob.length() != 10 || dob[2] != '-' || dob[5] != '-') {
        cout << "Invalid format! Use DD-MM-YYYY (e.g., 01-01-2000).\n";
        return false;
    }

    day = stoi(dob.substr(0, 2));
    month = stoi(dob.substr(3, 2));
    year = stoi(dob.substr(6, 4));

    if (month < 1 || month > 12) {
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


// Check  email has lowercase letters and digits
bool isValidEmailContent(const string& email) {
    bool hasLower = false;
    for (char c : email) {
        if (islower(c))
            hasLower = true;
        if (isspace(c))
            return false;
        if (!isalpha(c) && c != '@' && c != '.')
            return false;

    }
    return hasLower ;
}

// Check if email ends with a valid domain
bool isValidDomain(const string& email) {
    string domains[] = { "@gmail.com", "@yahoo.com", "@icloud.com", "@outlook.com" };
    for (const string& domain : domains) {
        if (email.ends_with(domain)) {
            return true;
        }
    }
    return false;
}


// Validate phone number: 11 digits, starts with "09", all digits, not all same
bool hasConsecutiveSequence(const std::string& s, int sequenceLength) {
    for (size_t i = 0; i <= s.length() - sequenceLength; ++i) {
        bool increasing = true, decreasing = true;
        for (int j = 1; j < sequenceLength; ++j) {
            if (s[i + j] != s[i + j - 1] + 1)
                increasing = false;
            if (s[i + j] != s[i + j - 1] - 1)
                decreasing = false;
        }
        if (increasing || decreasing)
            return true;
    }
    return false;
}

bool isValidPhone(const std::string& phonenum) {
    if (phonenum.length() != 11)
        return false;

    if (phonenum.substr(0, 2) != "09")
        return false;

    char validStarts[] = {'7', '6', '4', '2', '8', '3', '9'};
    bool validStart = false;
    for (char digit : validStarts) {
        if (phonenum[2] == digit) {
            validStart = true;
            break;
        }
    }
    if (!validStart)
        return false;

    for (char ch : phonenum) {
        if (!isdigit(ch))
            return false;
    }

    // Check if all digits after "09" are the same
    bool allSame = true;
    for (size_t i = 3; i < phonenum.length(); ++i) {
        if (phonenum[i] != phonenum[2]) {
            allSame = false;
            break;
        }
    }
    if (allSame)
        return false;

    // Check for any 4-digit consecutive increasing/decreasing pattern
    std::string digitsOnly = phonenum.substr(2);
    if (hasConsecutiveSequence(digitsOnly))
        return false;

    return true;
}


// Validate balance string: must be numeric and not negative
bool isValidBalance(const string& balanceStr) {
    int dotCount = 0;

    if (balanceStr.empty() || balanceStr[0] == '-')
        return false;

    for (char c : balanceStr) {
        if (c == '.') {
            dotCount++;
            if (dotCount > 1)
                return false;
        } else if (!isdigit(c)) {
            return false;
        }
    }

    return true;
}

//yu nandar kyi
string extractStateAndCity(const string& nrc) {
    size_t start = nrc.find('/');
    size_t end = nrc.find('(');
    if (start == string::npos || end == string::npos || end <= start){
        return "";
    }
    return nrc.substr(0, end);
}

bool isValidNRCFormat(
        const string &nrc,
        const string validCodes[],
        int validCodesCount
) {
    // 1) correct township-code
    auto prefix = extractStateAndCity(nrc);
    bool found = false;
    for (int i = 0; i < validCodesCount; ++i) {
        if (validCodes[i] == prefix) {
            found = true;
            break;
        }
    }
    if (!found) return false;

    // 2) parentheses & type
    auto open  = nrc.find('(');
    auto close = nrc.find(')');
    if (open == string::npos || close == string::npos || close <= open)
        return false;
    auto type = nrc.substr(open+1, close-open-1);
    if (type != "N" && type != "NA") return false;

    // 3) trailing six digits
    auto number = nrc.substr(close+1);
    if (number.size() != 6 || !std::all_of(number.begin(), number.end(), ::isdigit))
        return false;

    return true;
}

bool existNRC(const string &nrc, const string &filename) {
    std::ifstream in(filename);
    string line;
    while (std::getline(in, line)) {
        if (line.find(nrc) != string::npos)
            return true;
    }
    return false;
}

void promptForNRC(
        string &outNRC,
        const string validCodes[],
        int validCodesCount
) {
    const string dataFile = "UserData.txt";
    while (true) {
        cout << "Enter NRC (e.g. 1/BaMaNa(N)123456): ";
        getline(cin, outNRC);

        if (!isValidNRCFormat(outNRC, validCodes, validCodesCount)) {
            cout << "  Invalid format or unknown township code.\n";
        }
        else if (existNRC(outNRC, dataFile)) {
            cout << "  That NRC is already registered.\n";
        }
        else {
            // everything’s good
            break;
        }
    }
}




}

// Name
void addUser(vector<User>& users,const string validCodes[],int validCodesCount) {
    User user;
    string input;

    // Name
    cin.ignore();
    do {
        cout << "Enter name: ";
        getline(cin, user.name);
        if (!isValidName(user.name))
            cout << "Invalid name. Letters and spaces only.\n";
    } while (!isValidName(user.name));

    // Gender
    do {
        cout << "Enter gender (male/female): ";
        getline(cin, user.gender);
        if (!isValidGender(user.gender))
            cout << "Invalid gender.\n";
    } while (!isValidGender(user.gender));



    // Date of birth
    int day, month, year;
    do {
        cout << "Enter date of birth (DD-MM-YYYY): ";
        getline(cin, user.dob);

        bool valid = isValidDate(user.dob, day, month, year);
        if (!valid) {
            cout << "Invalid date of birth format. Please enter in the format DD-MM-YYYY.\n";
            continue;
        }

        if (!isAtLeast18(day, month, year)) {
            cout << "You must be at least 18 years old.\n";
            continue;
        }

        cout << "You are above 18 years old.\n";
        break;

    } while (true);

////    // NRC
    promptForNRC(user.nrc,validCodes,validCodesCount);

    // Phone
    bool validPhone;
    do {
        cout << "Enter phone number: ";
        getline(cin, user.phone);
        validPhone = isValidPhone(user.phone);
        // if (!isValidPhone(user.phone))
        if(!validPhone)
            cout << "Invalid phone number.\n";
    } while(!validPhone);

    // Email
    do {
        cout << "Enter email: ";
        getline(cin, user.email);
        if (!isValidEmailContent(user.email) || !isValidDomain(user.email))
            cout << "Invalid email format.\n";
    } while (!isValidEmailContent(user.email) || !isValidDomain(user.email));

    // PIN
    cout << "Enter PIN: ";
    getline(cin, user.pin);

    // Balance
    double balance;
    do {
        cout << "Enter Initial Balance (minium $10,000): ";
        getline(cin, input);

        if (!isValidBalance(input)) {
            cout << "Invalid balance input (must be a positive number).\n";
            continue;
        }

        balance = stod(input);
        if (balance <= 10000) {
            cout << "Balance must  exceed $10,000.\n";
            continue;
        }

        break;  // Valid input → exit loop

    } while (true);

    user.balance = stod(input);

    // Save to vector
    users.push_back(user);
    cout << "User added successfully!\n";
}

// Optional: Save to file
void saveUsersToFile(const vector<User>& users, const string& filename) {
    ofstream file(filename, ios::app);
    if (!file) {
        cout << "Error opening file.\n";
        return;
    }

    for (const auto& user : users) {
        file << user.name << ',' << user.gender << ',' << user.dob << ','
             << user.nrc << ',' << user.phone << ',' << user.email << ','
             << user.pin << ',' << user.balance << '\n';
    }

    file.close();
    cout << "Data saved to " << filename << "\n";
}
int main() {
    vector<User> users;

    // Define valid NRC codes
    const string validCodes[] = {
            "1/BaMaNa", "2/KhaMaNa", "3/KaMaNa", "4/LaMaNa",
            "5/SaPaBa", "6/ThaNaPa", "7/PaZaTha", "8/MaKhaNa"
    };
    int validCodesCount = sizeof(validCodes) / sizeof(validCodes[0]);

    // Add a user
    addUser(users, validCodes, validCodesCount);

    // Save to file
    saveUsersToFile(users, "UserData.txt");

    return 0;
}


