#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <limits>
#include <map>

// ================= OOP IMPLEMENTATION =================

// Base Class
class Person {
public:
    std::string name;

    virtual void display() const {
        std::cout << "User: " << name << std::endl;
    }

    virtual ~Person() {}
};

// Derived Class
class Book : public Person {
public:
    std::string bookID;
    std::string title;
    std::string author;
    std::string issueDate;
    std::string status;

    // Constructor
    Book(std::string id, std::string t, std::string a, std::string user)
        : bookID(id), title(t), author(a), status("Available") {
        name = user;
        issueDate = "-";
    }

    // Polymorphism (Override)
    void display() const override {
        std::cout << "ID: " << bookID
                  << ", Title: " << title
                  << ", Author: " << author
                  << ", Issued To: " << name
                  << ", Issue Date: " << issueDate
                  << ", Status: " << status << std::endl;
    }
};

// --- Function Prototypes ---
void displayMenu();
void addBook(std::vector<Book>& library);
void searchBook(const std::vector<Book>& library);
void viewAllBooks(const std::vector<Book>& library);
void issueBook(std::vector<Book>& library);
void returnBook(std::vector<Book>& library);
void loadData(std::vector<Book>& library, const std::string& filename);
void saveData(const std::vector<Book>& library, const std::string& filename);

// --- Main Function ---
int main() {
    std::vector<Book> library;
    const std::string filename = "library_data.csv";

    loadData(library, filename);

    int choice;
    do {
        displayMenu();
        std::cout << "Enter your choice: ";
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            choice = -1;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {
            case 1: addBook(library); break;
            case 2: searchBook(library); break;
            case 3: viewAllBooks(library); break;
            case 4: issueBook(library); break;
            case 5: returnBook(library); break;
            case 6: std::cout << "Saving data and exiting...\n"; break;
            default: std::cout << "Invalid choice.\n";
        }

        std::cout << "\nPress Enter to continue...";
        std::cin.get();

    } while (choice != 6);

    saveData(library, filename);
    return 0;
}

// --- Menu ---
void displayMenu() {
    std::cout << "\033[2J\033[1;1H";
    std::cout << "--- Library Management System ---\n";
    std::cout << "1. Add Book\n";
    std::cout << "2. Search Book\n";
    std::cout << "3. View All Books\n";
    std::cout << "4. Issue Book\n";
    std::cout << "5. Return Book\n";
    std::cout << "6. Save & Exit\n";
    std::cout << "--------------------------------\n";
}

// --- Add Book ---
void addBook(std::vector<Book>& library) {
    std::string id, title, author;

    std::cout << "Enter Book ID: ";
    getline(std::cin, id);

    std::cout << "Enter Title: ";
    getline(std::cin, title);

    std::cout << "Enter Author: ";
    getline(std::cin, author);

    for (const auto& b : library) {
        if (b.bookID == id) {
            std::cout << "Duplicate Book ID!\n";
            return;
        }
    }

    library.emplace_back(id, title, author, "None");
    std::cout << "Book added successfully!\n";
}

// --- View All ---
void viewAllBooks(const std::vector<Book>& library) {
    if (library.empty()) {
        std::cout << "No books available.\n";
        return;
    }

    std::cout << "--- Book Records ---\n";
    for (const auto& book : library) {
        book.display();
    }
}

// --- Search ---
void searchBook(const std::vector<Book>& library) {
    std::string term;
    std::cout << "Enter Title or Author: ";
    getline(std::cin, term);

    bool found = false;

    for (const auto& book : library) {
        if (book.title.find(term) != std::string::npos ||
            book.author.find(term) != std::string::npos) {
            book.display();
            found = true;
        }
    }

    if (!found) std::cout << "No book found.\n";
}

// --- Issue Book ---
void issueBook(std::vector<Book>& library) {
    std::string id, user, date;

    std::cout << "Enter Book ID: ";
    getline(std::cin, id);

    for (auto& book : library) {
        if (book.bookID == id && book.status == "Available") {
            std::cout << "Enter User Name: ";
            getline(std::cin, user);

            std::cout << "Enter Issue Date: ";
            getline(std::cin, date);

            book.name = user;
            book.issueDate = date;
            book.status = "Issued";

            std::cout << "Book issued successfully!\n";
            return;
        }
    }

    std::cout << "Book not available.\n";
}

// --- Return Book ---
void returnBook(std::vector<Book>& library) {
    std::string id;

    std::cout << "Enter Book ID: ";
    getline(std::cin, id);

    for (auto& book : library) {
        if (book.bookID == id && book.status == "Issued") {
            book.status = "Available";
            book.name = "None";
            book.issueDate = "-";

            std::cout << "Book returned successfully!\n";
            return;
        }
    }

    std::cout << "Invalid Book ID or already available.\n";
}

// --- Save Data ---
void saveData(const std::vector<Book>& library, const std::string& filename) {
    std::ofstream file(filename);

    file << "BookID,Title,Author,User,IssueDate,Status\n";

    for (const auto& book : library) {
        file << book.bookID << ","
             << book.title << ","
             << book.author << ","
             << book.name << ","
             << book.issueDate << ","
             << book.status << "\n";
    }

    file.close();
}

// --- Load Data ---
void loadData(std::vector<Book>& library, const std::string& filename) {
    std::ifstream file(filename);

    if (!file.is_open()) return;

    std::string line;
    getline(file, line);

    while (getline(file, line)) {
        std::stringstream ss(line);
        std::string id, title, author, user, date, status;

        getline(ss, id, ',');
        getline(ss, title, ',');
        getline(ss, author, ',');
        getline(ss, user, ',');
        getline(ss, date, ',');
        getline(ss, status, ',');

        Book b(id, title, author, user);
        b.issueDate = date;
        b.status = status;

        library.push_back(b);
    }

    file.close();
}
