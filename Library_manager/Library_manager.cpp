#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Book {
private:
    int id;
    string title;
    string author;
    bool isIssued;

public:
    Book(int bId, string bTitle, string bAuthor) {
        id = bId;
        title = bTitle;
        author = bAuthor;
        isIssued = false;
    }

    int getId() const { return id; }
    string getTitle() const { return title; }
    bool getIssueStatus() const { return isIssued; }

    void issueBook() { isIssued = true; }
    void returnBook() { isIssued = false; }

    void displayBook() const {
        cout << "[" << id << "] " << title << " by " << author
             << " | Status: " << (isIssued ? "Borrowed" : "Available") << endl;
    }
};

class User {
protected:
    string name;
public:
    User(string uName) : name(uName) {}

    virtual void showPrivileges() const {
        cout << "Standard User: Can browse library catalog." << endl;
    }

    string getName() const { return name; }
};

class Student : public User {
public:
    Student(string uName) : User(uName) {}

    void showPrivileges() const override {
        cout << "Student Account: Can borrow up to 3 books for 14 days." << endl;
    }
};

class Teacher : public User {
public:
    Teacher(string uName) : User(uName) {}

    void showPrivileges() const override {
        cout << "Teacher Account: Can borrow up to 10 books for 30 days." << endl;
    }
};

class Library {
private:
    vector<Book> books;

public:
    void addBook(const Book& b) {
        books.push_back(b);
        cout << "Book \"" << b.getTitle() << "\" added successfully!\n";
    }

    void viewBooks() const {
        if (books.empty()) {
            cout << "The library is currently empty.\n";
            return;
        }
        cout << "\nLibrary Catalog:\n";
        for (const auto& book : books) {
            book.displayBook();
        }
        cout << "\n";
    }

    void borrowBook(int id) {
        for (auto& book : books) {
            if (book.getId() == id) {
                if (book.getIssueStatus()) {
                    cout << "Sorry, this book is already checked out.\n";
                    return;
                }
                book.issueBook();
                cout << "You have borrowed \"" << book.getTitle() << "\".\n";
                return;
            }
        }
        cout << "Book ID not found.\n";
    }
};

int main() {
    Library myLibrary;

    myLibrary.addBook(Book(101, "The C++ Programming Language", "Bjarne Stroustrup"));
    myLibrary.addBook(Book(102, "Clean Code", "Robert C. Martin"));
    myLibrary.addBook(Book(103, "Design Patterns", "Gang of Four"));

    User* u1 = new Student("Alice");
    User* u2 = new Teacher("Mr. Smith");

    cout << u1->getName() << " -> ";
    u1->showPrivileges();
    cout << u2->getName() << " -> ";
    u2->showPrivileges();

    delete u1;
    delete u2;

    int choice;
    do {
        cout << "\n1. View Books\n2. Borrow a Book\n3. Exit\nEnter choice: ";
        cin >> choice;

        if (choice == 1) {
            myLibrary.viewBooks();
        } else if (choice == 2) {
            int bookId;
            cout << "Enter Book ID: ";
            cin >> bookId;
            myLibrary.borrowBook(bookId);
        }
    } while (choice != 3);

    cout << "Goodbye!\n";
    return 0;
}