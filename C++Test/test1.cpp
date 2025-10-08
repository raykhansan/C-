#include <iostream>
using namespace std;

const int SIZE = 100;
int main() {
    int data[SIZE];
    int count = 0;
    char choice;

    do {
        cout << "MENU\n";
        cout << "1. Create\n";
        cout << "2. Read \n";
        cout << "3. Update \n";
        cout << "4. Delete\n";
        cout << "5. Exit\n";
        cout << "Enter your choice (1-5): ";
        cin >> choice;

        switch (choice) {
            case '1': { // Create
                if (count < SIZE) {
                    int value;
                    cout << "Enter number to add: ";
                    cin >> value;
                    data[count++] = value;
                    cout << "Added successfully.\n";
                } else {
                    cout << "Array is full!\n";
                }
                break;
            }

            case 2: { // READ
                if (count == 0) {
                    cout << "No data available.\n";
                } else {
                    cout << "Stored values: ";
                    for (int i = 0; i < count; i++) {
                        cout << data[i] << " ";
                    }
                    cout << endl;
                }
                break;
            }



            case '3': { // Update
                int index, newValue;
                cout << "Enter index to update (0 to " << count-1 << "): ";
                cin >> index;
                if (index >= 0 && index < count) {
                    cout << "Enter new value: ";
                    cin >> newValue;
                    data[index] = newValue;
                    cout << "Updated successfully.\n";
                } else {
                    cout << "Invalid index.\n";
                }
                break;
            }

            case '4': { // Delete
                int index;
                cout << "Enter index to delete (0 to " << count-1 << "): ";
                cin >> index;
                if (index >= 0 && index < count) {
                    for (int i = index; i < count - 1; i++) {
                        data[i] = data[i + 1]; // shift elements left
                    }
                    count--;
                    cout << "Deleted successfully.\n";
                } else {
                    cout << "Invalid index.\n";
                }
                break;
            }

            case '5':
                cout << "Exiting program.\n";
                break;

            default:
                cout << "Invalid choice. Try again.\n";
        }

    } while (choice != '5');

    return 0;
}
