#include <iostream>
#include <sstream>
#include <string>
using namespace std;

string intToString(int num) {
    stringstream ss;
    ss << num;
    return ss.str();
}

class Book {
private:
    string bookId;
    string bookName;
    double bookPrice;
    string bookAuthor;
    string bookISBN;
public:
    Book() {
        bookId = "";
        bookName = "";
        bookPrice = 0.0;
        bookAuthor = "";
        bookISBN = "";
    }
    Book(string id, string name, double price, string author, string isbn) {
        bookId = id;
        bookName = name;
        bookPrice = price;
        bookAuthor = author;
        bookISBN = isbn;
    }
    string getBookId() { return bookId; }
    string getBookName() { return bookName; }
    double getBookPrice() { return bookPrice; }
    string getBookAuthor() { return bookAuthor; }
    string getBookISBN() { return bookISBN; }
    void setBookId(string id) { bookId = id; }
    void setBookName(string name) { bookName = name; }
    void setBookPrice(double price) { bookPrice = price; }
    void setBookAuthor(string author) { bookAuthor = author; }
    void setBookISBN(string isbn) { bookISBN = isbn; }
    void printBook() {
        cout << "Book ID: " << bookId << ", Name: " << bookName << ", Price: " << bookPrice
             << ", Author: " << bookAuthor << ", ISBN: " << bookISBN << endl;
    }
};

class Node {
private:
    Book book;
    Node* next;
public:
    Node() { next = 0; }
    Node(Book b) { book = b; next = 0; }
    Book getBook() { return book; }
    Node* getNext() { return next; }
    void setBook(Book b) { book = b; }
    void setNext(Node* n) { next = n; }
};

class BookList {
private:
    Node* head;
public:
    BookList() { head = 0; }
    void addBook(string id, string name, double price, string author, string isbn) {
        Book b(id, name, price, author, isbn);
        Node* newNode = new Node(b);
        if (head == 0) {
            head = newNode;
            head->setNext(head);
            return;
        }
        Node* temp = head;
        while (temp->getNext() != head)
            temp = temp->getNext();
        temp->setNext(newNode);
        newNode->setNext(head);
    }
    void removeBook(string id) {
        if (head == 0) {
            cout << "List empty\n";
            return;
        }
        Node* curr = head;
        Node* prev = 0;
        do {
            if (curr->getBook().getBookId() == id) {
                if (prev == 0) {
                    Node* last = head;
                    while (last->getNext() != head)
                        last = last->getNext();
                    if (head->getNext() == head) {
                        delete head;
                        head = 0;
                        cout << "Removed successfully\n";
                        return;
                    }
                    last->setNext(head->getNext());
                    Node* del = head;
                    head = head->getNext();
                    delete del;
                    cout << "Removed successfully\n";
                    return;
                } else {
                    prev->setNext(curr->getNext());
                    delete curr;
                    cout << "Removed successfully\n";
                    return;
                }
            }
            prev = curr;
            curr = curr->getNext();
        } while (curr != head);
        cout << "Invalid book ID\n";
    }
    void updateBook(string id, string name, double price, string author, string isbn) {
        if (head == 0) return;
        Node* temp = head;
        do {
            if (temp->getBook().getBookId() == id) {
                Book b(id, name, price, author, isbn);
                temp->setBook(b);
                cout << "Updated successfully\n";
                return;
            }
            temp = temp->getNext();
        } while (temp != head);
        cout << "Book not found\n";
    }
    void printBooks() {
        if (head == 0) {
            cout << "List empty\n";
            return;
        }
        Node* temp = head;
        do {
            temp->getBook().printBook();
            temp = temp->getNext();
        } while (temp != head);
    }
    void printBook(string id) {
        if (head == 0) {
            cout << "List empty\n";
            return;
        }
        Node* temp = head;
        do {
            if (temp->getBook().getBookId() == id) {
                temp->getBook().printBook();
                return;
            }
            temp = temp->getNext();
        } while (temp != head);
        cout << "Book not found\n";
    }
};

int main() {
    BookList list;
    for (int i = 1; i <= 10; i++)
        list.addBook("B" + intToString(i), "Book" + intToString(i), 100 + i, "Author" + intToString(i), "ISBN" + intToString(i));
    list.printBook("B5");
    list.removeBook("B3");
    list.removeBook("B99");
    list.printBook("B5");
    list.updateBook("B5", "UpdatedBook5", 555.5, "UpdatedAuthor5", "UpdatedISBN5");
    list.printBook("B5");
    list.printBooks();
    return 0;
}

