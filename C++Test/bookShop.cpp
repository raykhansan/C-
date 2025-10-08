#include <iostream>
#include <string>
using namespace std;


class Book {
private:
    int price;
    int year;
public:
    string title;
    void setPrice(double p);// declared, but not defined yet
    void setYear(int y);// declared, but not defined yet
    void printBook();
};
    void Book::setPrice(double p) {//scope resolution operator
        price = p;// actual code for setting the price
    }


void Book::setYear(int y) {
    year=y;// actual code for setting the price goes h
}
void Book::printBook() {
        cout << "title of book" << title << "\n";
        cout <<"price of book"<<price<<"\n";
        cout <<"year of book"<<year<<"\n";
}


int main() {
    Book book;
    double bookPrice;
    int bookYear;

    cout<<"Enter a title of a book";
    cin>>book.title;
    cout<<"Enter a price of a book";
    cin>>bookPrice;
    cout<<"Enter a year of a book";
    cin>>bookYear;

    book.setPrice(bookPrice);
    book.setYear(bookYear);
    book.printBook();
    return 0;
}
