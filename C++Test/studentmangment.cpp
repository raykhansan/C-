#include "iostream"
using namespace std;
const int MAX_STUDENT=100;
class Student {
private:
    string rollNo;
    string name;
    float marks;
public:
    // Constructor
    Student(string n = "", string r = "", float m = 0.0f) {
        name = n;
        rollNo = r;
        marks = m;
    }

    void setDetails(string n, string r, float m) {
        name = n;
        rollNo = r;
        marks = m;
    }

    string getRollNo() const {
        return rollNo;
    }

    void display() const {
        cout << " Name  : " << name << endl;
        cout << "RollNo: " << rollNo << endl;
        cout << " Marks : " << marks << endl;
        cout << "----------------------------\n";
    }

    void clear() {
        name = "";
        rollNo = "";
        marks = 0.0f;
    }
};

    void addStudent(Student students[],int &count){
        if (count >= MAX_STUDENT) {

            cout<<"Full";
        }
        string n,r;
        float m;
        cin.ignore();
        cout<<"Enter Your rollNO:";
        getline(cin,r);
       cout<<"Enter Your name:";
       getline(cin,n);
       cout<<"Enter marks:";
       cin>>m;
      students[count].setDetails(r,n,m);
      count++;
       cout<<"Data Added";
    }
    void viewStudent(Student students[],int count) {
        if (count == 0) {
            cout << "empty";
        }
        cout << "Student lists";
        for (int i = 0; i < count; i++) {
            students[i].display();
        }
        void updateStudent(Student students[], int count) {
            cin.ignore();
            string rollNo;
            cout<<"Enter roll Number:";
            getline(cin,rollNo);
            for (int i=0;i<count;i++){
                if(students[i].getRollNo==rollNo){
                    string n, r;
                    float m;
                    cout<<"Enter new rollNO:";
                    cin.ignore();
                    getline(cin,r);
                    cout << "Enter new name: ";
                    getline(cin, n);
                    cout << "Enter new marks: ";
                    cin >> m;

                    students[i].setDetails(n, r, m);
                    cout << " Student updated!\n";
                }
            }
            cout<<"roll number not found";
        }
        void deleteStudent(Student students,int count){
    cin.ignore();
    string rollNO;
    cout<<"Enter new rollNO:";
    getline(cin,rollNO);
    for(int i=0;i<count;i++){
        if(students[i].getRollNo==rollNo){
            for(int j=i;j<count-1;i++){
                students[j]=student[j+1];

            } count__;
            cout<<"Deleted";
        }
    }
cout<<"not found";

        }
    }
        int main() {
Student students[MAX_STUDENT];
int count=0;
int choice;
do{
    cout << "\n===== 🎓 Student Management Menu =====\n";
    cout << "1. Add Student\n";
    cout << "2. View Students\n";
    cout << "3. Update Student\n";
    cout << "4. Delete Student by Name\n";
    cout << "5. Exit\n";
    cout << "Enter your choice: ";
    cin >> choice;
    switch (choice) {
        case 1:
          addStudent(students,count);
            break;
        case 2:
            viewStudent(students, count);
            break;
        case 3:
            updateStudent(students, count);
            break;
        case 4:
            deleteStudent(students, count);
            break;
        case 5:
            cout << " Exiting Student Manager...\n";
            break;
        default:
            cout << " Invalid choice. Try again.\n";

    }

} while (choice!=5);
        return 0;
    }

