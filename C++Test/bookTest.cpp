#include <iostream>
#include <string>
using namespace std;

// Define the Book struct
struct Book {
    int id;
    string title;
    string author;
    float price;
};

// Max number of books
const int MAX_BOOKS = 100;
Book library[MAX_BOOKS];
int bookCount = 0;

// CREATE - Pass by reference
void addBook(Book &b) {
    cout << "Enter Book ID: ";
    cin >> b.id;
    cout << "Enter Title: ";
    cin.ignore();
    getline(cin, b.title);
    cout << "Enter Author: ";
    getline(cin, b.author);
    cout << "Enter Price: ";
    cin >> b.price;
    cout << "Book added successfully!\n";
}

// READ - Pass by value
void displayBook(Book b) {
    cout << "ID: " << b.id
         << ", Title: " << b.title
         << ", Author: " << b.author
         << ", Price: $" << b.price << endl;
}

// UPDATE - Pass by reference
void updateBook(Book &b) {
    cout << "Updating Book ID " << b.id << endl;
    cout << "Enter new Title: ";
    cin.ignore();
    getline(cin, b.title);
    cout << "Enter new Author: ";
    getline(cin, b.author);
    cout << "Enter new Price: ";
    cin >> b.price;
    cout << "Book updated successfully!\n";
}

// DELETE - by shifting array elements
void deleteBook(int id) {
    bool found = false;
    for (int i = 0; i < bookCount; i++) {
        if (library[i].id == id) {
            for (int j = i; j < bookCount - 1; j++) {
                library[j] = library[j + 1];  // Shift left
            }
            bookCount--;
            cout << "Book deleted successfully.\n";
            found = true;
            break;
        }
    }
    if (!found) {
        cout << "Book not found.\n";
    }
}

// LIST all books
void listBooks() {
    if (bookCount == 0) {
        cout << "No books in the library.\n";
        return;
    }

    for (int i = 0; i < bookCount; i++) {
        displayBook(library[i]);  // Pass by value
    }
}

// MAIN MENU
int main() {
    int choice;

    do {
        cout << "\n--- Book Management Menu ---\n";
        cout << "1. Add Book\n";
        cout << "2. List Books\n";
        cout << "3. Update Book\n";
        cout << "4. Delete Book\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                if (bookCount < MAX_BOOKS) {
                    addBook(library[bookCount]); // Pass by reference
                    bookCount++;
                } else {
                    cout << "Library is full.\n";
                }
                break;

            case 2:
                listBooks();
                break;

            case 3: {
                int id;
                cout << "Enter Book ID to update: ";
                cin >> id;
                bool found = false;
                for (int i = 0; i < bookCount; i++) {
                    if (library[i].id == id) {
                        updateBook(library[i]);  // Pass by reference
                        found = true;
                        break;
                    }
                }
                if (!found) cout << "Book not found.\n";
                break;
            }

            case 4: {
                int id;
                cout << "Enter Book ID to delete: ";
                cin >> id;
                deleteBook(id);
                break;
            }

            case 5:
                cout << "Exiting program.\n";
                break;

            default:
                cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 5);

    return 0;
}

