#include <iostream>
#include <vector>
using namespace std;

struct User {
    string name;
    string email;
    string pin;
    double balance;
};
int main() {
vector <User> users;//This creates a dynamic array (vector) to hold multiple User objects.
    users.push_back({"Alice", "alice@example.com", "1234", 500.00});
    users.push_back({"Bob", "bob@example.com", "5678", 300.00});
//    Create new User objects with the provided values.
//
//            Append them to the users vector using push_back().
}