#include <iostream>
using namespace std;

const int MAX_BOOKS = 100;

class Book {
private:
    string title;
    string author;
    float price;

public:
    // Constructor
    Book(string t = "", string a = "", float p = 0.0f) {
        title = t;
        author = a;
        price = p;
    }

    // Set book details
    void setDetails(string t, string a, float p) {
        title = t;
        author = a;
        price = p;
    }

    string getTitle() const {
        return title;
    }

    // Display book details
    void display() const {
        if (title.empty()) return;
        cout << "📘 Title : " << title << endl;
        cout << "✍️ Author: " << author << endl;
        cout << "💲 Price : $" << price << endl;
        cout << "----------------------------\n";
    }

    void clear() {
        title = "";
        author = "";
        price = 0.0f;
    }


    bool isEmpty() const {
        return title.empty();
    }
};

// Add a book
void addBook(Book books[], int &count) {
    if (count >= MAX_BOOKS) {
        cout << "❌ Book list full!\n";
        return;
    }

    string t, a;
    float p;
    cin.ignore();
    cout << "Enter title: ";
    getline(cin, t);
    cout << "Enter author: ";
    getline(cin, a);
    cout << "Enter price: $";
    cin >> p;

    books[count].setDetails(t, a, p);
    count++;
    cout << "✅ Book added!\n";
}

// View all books
void viewBooks(Book books[], int count) {
    if (count == 0) {
        cout << "❗ No books to display.\n";
        return;
    }

    cout << "\n📚 Book List:\n";
    for (int i = 0; i < count; i++) {
        if (!books[i].isEmpty()) {
            books[i].display();
        }
    }
}

// Update book by name
void updateBook(Book books[], int count) {
    cin.ignore();
    string name;
    cout << "Enter title of book to update: ";
    getline(cin, name);

    for (int i = 0; i < count; i++) {
        if (books[i].getTitle() == name) {
            string t, a;
            float p;
            cout << "Enter new title: ";
            getline(cin, t);
            cout << "Enter new author: ";
            getline(cin, a);
            cout << "Enter new price: $";
            cin >> p;

            books[i].setDetails(t, a, p);
            cout << "✏️ Book updated!\n";
            return;
        }
    }

    cout << "❌ Book not found.\n";
}

// Delete book by name
void deleteBook(Book books[], int &count) {
    cin.ignore();
    string name;
    cout << "Enter title of book to delete: ";
    getline(cin, name);

    for (int i = 0; i < count; i++) {
        if (books[i].getTitle() == name) {
            // Shift books left
            for (int j = i; j < count - 1; j++) {
                books[j] = books[j + 1];
            }
            count--;
            cout << "🗑️ Book deleted.\n";
            return;
        }
    }

    cout << "❌ Book not found.\n";
}
//void deleteBook(int id) {
//    bool found = false;
//    int deleteBookIndex = -1;
//    for(int i = 0; i<bookCount; i++){
//        if(library[i].id == id){
//            deleteBookIndex = i;
//            found = true;
//            break;
//        }
//    }
//
//    if(found){
//        for(int i = deleteBookIndex; i<bookCount; i++){
//            library[i] = library[i+1];
//        }
//        bookCount--;
//        cout << "Book deleted successfully.\n";
//
//    }else{
//        cout<<"Book not found!";
//    }
//}


int main() {
    Book books[MAX_BOOKS];
    int count = 0;
    int choice;

    do {
        cout << "\n===== 📚 Book Shop Menu =====\n";
        cout << "1. Add Book\n";
        cout << "2. View Books\n";
        cout << "3. Update Book\n";
        cout << "4. Delete Book by Name\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addBook(books, count);
                break;
            case 2:
                viewBooks(books, count);
                break;
            case 3:
                updateBook(books, count);
                break;
            case 4:
                deleteBook(books, count);
                break;
            case 5:
                cout << "👋 Exiting Book Shop...\n";
                break;
            default:
                cout << "❌ Invalid choice. Try again.\n";
        }

    } while (choice != 5);

    return 0;
}