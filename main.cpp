#include <iostream>
#include <string>
#include <algorithm>
#include <fstream>
using namespace std;

// **************** Book Struct ****************
struct Book {
    string title;
    string author;
    string year;
};

// **************** Constants & Globals ****************
const int MAX_BOOKS = 100;
Book shelf[MAX_BOOKS];    // Array of books
int bookCount = 0;        // Current number of books
int userChoice = 0;
const string FILE_NAME = "books.txt"; // file to store books

// **************** Helper Function ****************
string toLowerCase(const string &str) {
    string lower = str;
    transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    return lower;
}

// **************** File Handling ****************
void saveToFile() {
    ofstream out(FILE_NAME);
    if (!out) {
        cout << "Error saving books to file!\n";
        return;
    }

    for (int i = 0; i < bookCount; i++) {
        out << shelf[i].title << ";"
            << shelf[i].author << ";"
            << shelf[i].year << "\n";
    }

    out.close();
    cout << "Books saved successfully!\n";
}

void loadFromFile() {
    ifstream in(FILE_NAME);
    if (!in) return; // لو الملف مش موجود لسه

    string line;
    while (getline(in, line)) {
        size_t p1 = line.find(';');
        size_t p2 = line.find(';', p1 + 1);
        if (p1 == string::npos || p2 == string::npos) continue;

        Book b;
        b.title = line.substr(0, p1);
        b.author = line.substr(p1 + 1, p2 - p1 - 1);
        b.year = line.substr(p2 + 1);

        if (bookCount < MAX_BOOKS) {
            shelf[bookCount++] = b;
        }
    }
    in.close();
}

// **************** Functions ****************
void addBook() {
    if (bookCount >= MAX_BOOKS) {
        cout << "Shelf is full, can't add more books!\n";
        return;
    }

    Book newBook;
    cout << "Enter book title: ";
    getline(cin, newBook.title);

    cout << "Enter author name: ";
    getline(cin, newBook.author);

    cout << "Enter publication year: ";
    getline(cin, newBook.year);

    shelf[bookCount++] = newBook;
    cout << "******* Book added successfully! *******\n";
    saveToFile(); // تحديث الملف
}

void showBooks() {
    if (bookCount == 0) {
        cout << "* There are no books\n\n";
        return;
    }

    cout << "**** Book Shelf Contents ****\n";
    for (int i = 0; i < bookCount; i++) {
        cout << i + 1 << ". " << shelf[i].title
             << " by " << shelf[i].author
             << " (" << shelf[i].year << ")\n";
    }
}

void searchBook() {
    if (bookCount == 0) {
        cout << "* There are no books\n\n";
        return;
    }

    string searchTitle;
    cout << "Enter the book title to search: ";
    getline(cin, searchTitle);

    string searchLower = toLowerCase(searchTitle);
    bool found = false;

    for (int i = 0; i < bookCount; i++) {
        if (toLowerCase(shelf[i].title).find(searchLower) != string::npos) {
            cout << "Found: " << shelf[i].title
                 << " by " << shelf[i].author
                 << " (" << shelf[i].year << ")\n";
            found = true;
        }
    }

    if (!found) {
        cout << "Book not found\n\n";
    }
}

void deleteBook() {
    if (bookCount == 0) {
        cout << "* There are no books\n";
        return;
    }

    string deleteTitle;
    cout << "Enter the book title to delete: ";
    getline(cin, deleteTitle);

    string deleteLower = toLowerCase(deleteTitle);
    bool found = false;

    for (int i = 0; i < bookCount; i++) {
        if (toLowerCase(shelf[i].title) == deleteLower) {
            for (int j = i; j < bookCount - 1; j++) {
                shelf[j] = shelf[j + 1];
            }
            bookCount--;
            cout << "Book deleted successfully!\n";
            found = true;
            saveToFile(); // تحديث الملف
            break;
        }
    }

    if (!found) {
        cout << "Book not found\n\n";
    }
}

void countBooksByAuthor() {
    if (bookCount == 0) {
        cout << "* There are no books\n";
        return;
    }

    string authorName;
    cout << "Enter author's name: ";
    getline(cin, authorName);

    string authorLower = toLowerCase(authorName);
    int count = 0;

    for (int i = 0; i < bookCount; i++) {
        if (toLowerCase(shelf[i].author) == authorLower) {
            count++;
        }
    }

    if (count > 0) {
        cout << "Number of books by " << authorName << ": " << count << endl;
    } else {
        cout << "* No books for this author\n\n";
    }
}

// **************** Main ****************
int main() {
    loadFromFile(); // تحميل الكتب أول ما البرنامج يشتغل

    while (true) {
        cout << "\n***** Welcome to our Book Shelf ****\n";
        cout << "1. Add a new book\n";
        cout << "2. List all books\n";
        cout << "3. Search for a book by title\n";
        cout << "4. Delete a book by title\n";
        cout << "5. Count books by author\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> userChoice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Please enter a valid number!\n\n";
            continue;
        } else {
            cin.ignore(1000, '\n');
        }

        if (userChoice == 1) {
            addBook();
        } else if (userChoice == 2) {
            showBooks();
        } else if (userChoice == 3) {
            searchBook();
        } else if (userChoice == 4) {
            deleteBook();
        } else if (userChoice == 5) {
            countBooksByAuthor();
        } else if (userChoice == 6) {
            cout << "Exit done\n";
            break;
        } else {
            cout << "Invalid choice\n\n";
        }
    }

    return 0;
}
