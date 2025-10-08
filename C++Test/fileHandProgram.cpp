#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main() {
fstream file;
string name,email;
int age,phone;
char choice;
    // === Write student data ===
file.open("students.txt",ios::out |ios::app);
if(!file){
    cout << "Error: Cannot open file for writing!" << endl;
}
do {
    cout << "Enter student name:";
    getline(cin, name);
    cout << "Enter age:";
    cin >> age;
    cin.ignore();
    cout << "Enter email:";
    getline(cin, email);
    cout << "Enter phone number:";

    cin >> phone;
    cin.ignore();

    // Save data (CSV format)
    file<<name<<","<<age<<","<<email<<","<<phone<<endl;
    cout << "\nStudent record saved successfully.\n" << endl;
    cout<<"\nDo you want to enter another student y| Y:";
    cin>>choice;
    cin.ignore();
} while (choice=='y'||choice=='Y');
file.close();


    // === Read student data ===
    string  line;
    file.open("students.txt",ios::in);
    if(!file){
        cout << "Error: Cannot open file for reading!" << endl;
    }
    cout<<"Student Record:";
    while (getline(file,line)){
        cout<<line<<endl;
    }
    file.close();
    return 0;

}
