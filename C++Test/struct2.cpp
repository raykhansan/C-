#include <iostream>
using namespace std;

// Define a struct for Student
struct Student {
    string name;
    int age;
};

int main() {
    // Declare an array of 3 Students
    Student students[3];


    // Input student data
    for (int i = 0; i < 3; ++i) {//
        cout << "Enter name for student " << i + 1 << ": ";
        cin >> students[i].name;
        cout << "Enter age for student " << i + 1 << ": ";
        cin >> students[i].age;
    }

    // Output student data
    cout << "\n--- Student Info ---\n";
    for (int i = 0; i < 3; ++i) {
        cout << "Student " << i + 1 << ": "
             << students[i].name << ", Age: " << students[i].age << endl;
    }




    return 0;
}
