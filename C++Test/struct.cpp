#include <iostream>

using namespace std;

// Define the struct
struct Person{
    string name;//declare
    int age;//declare
};

int main() {
    // Declare and initialize
    struct Person person;
    person.name="Alice";
    person.age=34;
   cout<<"Name:"<<person.name<<endl;
    cout << "Age: " << person.age << endl;
    return 0;
}
