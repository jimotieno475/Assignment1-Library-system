#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class Book {
private:
    string title;
    string author;
    string isbn;
    bool isBorrowed;

public:
    // Constructor - initialize book with basic info
    Book(string t, string a, string i) : title(t), author(a), isbn(i), isBorrowed(false) {}
    
    // Getters - provide access to private data
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    string getISBN() const { return isbn; }
    bool getBorrowedStatus() const { return isBorrowed; }
    
    // Setters - control modification of data
    void setBorrowedStatus(bool status) { isBorrowed = status; }
    
    // Search in title, author, or ISBN
    bool matchesSearch(const string& searchTerm) const {
        return title.find(searchTerm) != string::npos || 
               author.find(searchTerm) != string::npos || 
               isbn.find(searchTerm) != string::npos;
    }
    
    // Display book information
    void displayInfo() const {
        cout << title << " by " << author << " (ISBN: " << isbn << ") - " 
             << (isBorrowed ? "Borrowed" : "Available") << endl;
    }
};

class User {
private:
    string name;
    int userId;
    vector<string> borrowedBooks; // Track borrowed book ISBNs

public:
    User(string n, int id) : name(n), userId(id) {}
    
    // Getters
    string getName() const { return name; }
    int getUserId() const { return userId; }
    
    // Borrow a book - add to user's borrowed list
    bool borrowBook(const string& isbn) {
        // Check if already borrowed this book
        if (find(borrowedBooks.begin(), borrowedBooks.end(), isbn) != borrowedBooks.end()) {
            return false;
        }
        borrowedBooks.push_back(isbn);
        return true;
    }
    
    // Return a book - remove from user's borrowed list
    bool returnBook(const string& isbn) {
        auto it = find(borrowedBooks.begin(), borrowedBooks.end(), isbn);
        if (it != borrowedBooks.end()) {
            borrowedBooks.erase(it);
            return true;
        }
        return false;
    }
    
    // Display user info and borrowed books
    void displayInfo() const {
        cout << name << " (ID: " << userId << ") - Borrowed: " << borrowedBooks.size() << " books" << endl;
    }
};

class Library {
private:
    vector<Book*> books;    // Collection of books
    vector<User*> users;    // Collection of users

public:
    Library() {}
    
    // Clean up dynamically allocated memory
    ~Library() {
        for (auto book : books) delete book;
        for (auto user : users) delete user;
    }

    // Add book to library with duplicate check
    void addBook(string title, string author, string isbn) {
        // Prevent duplicate ISBNs
        for (auto book : books) {
            if (book->getISBN() == isbn) {
                cout << "Error: Book already exists!" << endl;
                return;
            }
        }
        books.push_back(new Book(title, author, isbn));
        cout << "Book added: " << title << endl;
    }

    // Add user to system with duplicate check
    void addUser(string name, int id) {
        // Prevent duplicate user IDs
        for (auto user : users) {
            if (user->getUserId() == id) {
                cout << "Error: User ID already exists!" << endl;
                return;
            }
        }
        users.push_back(new User(name, id));
        cout << "User added: " << name << endl;
    }

    // Display all books in library
    void displayAllBooks() const {
        cout << "\n=== LIBRARY BOOKS ===" << endl;
        for (auto book : books) {
            book->displayInfo();
        }
    }

    // Display all registered users
    void displayAllUsers() const {
        cout << "\n=== LIBRARY USERS ===" << endl;
        for (auto user : users) {
            user->displayInfo();
        }
    }

    // Search books by title, author, or ISBN
    void searchBooks(const string& searchTerm) const {
        cout << "\n=== SEARCH RESULTS ===" << endl;
        bool found = false;
        for (auto book : books) {
            if (book->matchesSearch(searchTerm)) {
                book->displayInfo();
                found = true;
            }
        }
        if (!found) {
            cout << "No books found." << endl;
        }
    }

    // Borrow book for user with validation
    void borrowBook(int userId, string isbn) {
        User* foundUser = nullptr;
        Book* foundBook = nullptr;
        
        // Find user by ID
        for (auto u : users) {
            if (u->getUserId() == userId) {
                foundUser = u;
                break;
            }
        }
        
        // Find book by ISBN
        for (auto b : books) {
            if (b->getISBN() == isbn) {
                foundBook = b;
                break;
            }
        }
        
        // Validate borrow operation
        if (!foundUser) {
            cout << "Error: User not found!" << endl;
            return;
        }
        
        if (!foundBook) {
            cout << "Error: Book not found!" << endl;
            return;
        }
        
        if (foundBook->getBorrowedStatus()) {
            cout << "Error: Book already borrowed!" << endl;
            return;
        }
        
        // Execute borrow operation
        if (foundUser->borrowBook(isbn)) {
            foundBook->setBorrowedStatus(true);
            cout << foundUser->getName() << " borrowed " << foundBook->getTitle() << endl;
        }
    }

    // Return borrowed book with validation
    void returnBook(int userId, string isbn) {
        User* foundUser = nullptr;
        Book* foundBook = nullptr;
        
        // Find user and book
        for (auto u : users) {
            if (u->getUserId() == userId) {
                foundUser = u;
                break;
            }
        }
        
        for (auto b : books) {
            if (b->getISBN() == isbn) {
                foundBook = b;
                break;
            }
        }
        
        // Validate return operation
        if (!foundUser || !foundBook) {
            cout << "Error: User or book not found!" << endl;
            return;
        }
        
        // Execute return operation
        if (foundUser->returnBook(isbn)) {
            foundBook->setBorrowedStatus(false);
            cout << foundUser->getName() << " returned " << foundBook->getTitle() << endl;
        } else {
            cout << "Error: User didn't borrow this book!" << endl;
        }
    }
};

int main() {
    Library lib;
    
    // Add sample books
    lib.addBook("C++ Programming", "Sheril Okwiri", "111");
    lib.addBook("Data Structures", "Maria Akinyi", "222");
    lib.addBook("Algorithms", "Okoth Dunkan", "333");
    
    // Add sample users
    lib.addUser("Kimutai Ken", 1);
    lib.addUser("Otieno Keneddy", 2);
    lib.addUser("Akinyi sweeta", 3);
    
    // Display initial state
    lib.displayAllBooks();
    lib.displayAllUsers();
    
    // Test borrowing operations
    lib.borrowBook(1, "111");  // Kimutai borrows C++ book
    lib.borrowBook(2, "222");  // Otieno borrows Data Structures
    
    // Show status after borrowing
    lib.displayAllBooks();
    
    // Test returning operations
    lib.returnBook(1, "111");  // Kimutai returns C++ book
    lib.returnBook(2, "222");  // Otieno returns Data Structures
    
    // Test search functionality
    lib.searchBooks("C++");
    lib.searchBooks("Okoth");
    
    return 0;
}