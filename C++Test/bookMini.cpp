#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Book {
private:
    string title;
    string author;
    int year;

public:
    // Constructor
    Book(string t, string a, int y) : title(t), author(a), year(y) {}

    // Getter functions
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    int getYear() const { return year; }

    // Display book info
    void display() const {
        cout << "Title: " << title << ", Author: " << author << ", Year: " << year << endl;
    }
};

class Library {
private:
    vector<Book> books;

public:
    // Add a new book
    void addBook() {
        string title, author;
        int year;
        cout << "Enter book title: ";
        cin.ignore(); // To ignore leftover newline from previous input
        getline(cin, title);
        cout << "Enter book author: ";
        getline(cin, author);
        cout << "Enter year of publication: ";
        cin >> year;

        books.push_back(Book(title, author, year));
        cout << "Book added successfully!" << endl;
    }

    // Display all books
    void displayBooks() const {
        if (books.empty()) {
            cout << "No books available." << endl;
            return;
        }

        cout << "\n--- Library Books ---\n";
        for (const auto& book : books) {
            book.display();
        }
    }

    // Delete a book by title
    void deleteBook() {
        string title;
        cout << "Enter the title of the book to delete: ";
        cin.ignore();  // To ignore leftover newline from previous input
        getline(cin, title);

        for (auto it = books.begin(); it != books.end(); ++it) {
            if (it->getTitle() == title) {
                books.erase(it);
                cout << "Book deleted successfully!" << endl;
                return;
            }
        }

        cout << "Book not found!" << endl;
    }
};

int main() {
    Library library;
    int choice;

    do {
        cout << "\n=== Library Manager ===\n";
        cout << "1. Add Book\n";
        cout << "2. Display Books\n";
        cout << "3. Delete Book\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                library.addBook();
                break;
            case 2:
                library.displayBooks();
                break;
            case 3:
                library.deleteBook();
                break;
            case 4:
                cout << "Thank you for using the Library Manager!" << endl;
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 4);

    return 0;
}

