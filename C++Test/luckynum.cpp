#include <iostream>
#include <cstdlib>   // for rand() and srand()
#include <ctime>     // for time()
using namespace std;

int main() {
    int age, id, money, number;
    char tryAgain;

    // Seed the random number generator
    srand(time(0));

    cout << "---- Welcome to our Lottery Game ----" << endl;
    cout << "Enter your age: ";
    cin >> age;

    if (age < 18) {
        cout << "You must be 18 or older to play!" << endl;
        return 0;
    }

    cout << "Enter your ID (hint: use 111): ";
    cin >> id;

    if (id != 111) {
        cout << "Invalid ID! Access denied." << endl;
        return 0;
    }

    cout << "Enter your money (must be more than 1000 Ks): ";
    cin >> money;

    if (money <= 1000) {
        cout << "Not enough money to play!" << endl;
        return 0;
    }

    do {
        int luckyNumber = rand() % 100 + 1; // random number between 1 and 100

        cout << "Enter your lucky number (1-100): ";
        cin >> number;

        if (number == luckyNumber) {
            cout << "🎉 Congratulations! You guessed the lucky number!" << endl;
        } else {
            cout << "😢 Wrong! The lucky number was: " << luckyNumber << endl;
        }

        cout << "Do you want to try again? (y/n): ";
        cin >> tryAgain;

    } while (tryAgain == 'y' || tryAgain == 'Y');

    cout << "Thank you for playing!" << endl;
    return 0;
}
