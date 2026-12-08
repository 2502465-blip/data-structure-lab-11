#include <iostream>
#include <string>

// ============================================================================
// Data Structure Lab - Lab 11 (Hash Functions & Separate Chaining)
// Task 2: Library Book Management System
// ============================================================================

class BookNode {
public:
    int bookID;
    std::string title;
    std::string author;
    BookNode* next;

    BookNode(int id, const std::string& bookTitle, const std::string& bookAuthor)
        : bookID(id), title(bookTitle), author(bookAuthor), next(nullptr) {}
};

class BookHashTable {
private:
    static const int TABLE_SIZE = 10;
    BookNode* table[TABLE_SIZE];

    int hashFunction(int bookID) const {
        return bookID % TABLE_SIZE;
    }

public:
    BookHashTable() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            table[i] = nullptr;
        }
    }

    ~BookHashTable() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            BookNode* current = table[i];
            while (current != nullptr) {
                BookNode* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }

    // Insertion
    void insert(int bookID, const std::string& title, const std::string& author) {
        int index = hashFunction(bookID);
        BookNode* newNode = new BookNode(bookID, title, author);

        if (table[index] == nullptr) {
            table[index] = newNode;
        } else {
            BookNode* current = table[index];
            while (current->next != nullptr) {
                if (current->bookID == bookID) {
                    std::cout << "[Warning] Book ID " << bookID << " already exists.\n";
                    delete newNode;
                    return;
                }
                current = current->next;
            }
            if (current->bookID == bookID) {
                std::cout << "[Warning] Book ID " << bookID << " already exists.\n";
                delete newNode;
                return;
            }
            current->next = newNode;
        }
        std::cout << "Inserted Book ID " << bookID << " (\"" << title
                  << "\" by " << author << ") at Index " << index << "\n";
    }

    // Searching
    void search(int bookID) const {
        int index = hashFunction(bookID);
        BookNode* current = table[index];

        while (current != nullptr) {
            if (current->bookID == bookID) {
                std::cout << "Found Book at Index " << index << " -> "
                          << "ID: " << current->bookID
                          << ", Title: \"" << current->title
                          << "\", Author: " << current->author << "\n";
                return;
            }
            current = current->next;
        }
        std::cout << "Book ID " << bookID << " NOT found.\n";
    }

    // Updating
    void update(int bookID, const std::string& newTitle, const std::string& newAuthor) {
        int index = hashFunction(bookID);
        BookNode* current = table[index];

        while (current != nullptr) {
            if (current->bookID == bookID) {
                current->title = newTitle;
                current->author = newAuthor;
                std::cout << "Updated Book ID " << bookID << " -> Title: \""
                          << newTitle << "\", Author: " << newAuthor << "\n";
                return;
            }
            current = current->next;
        }
        std::cout << "Book ID " << bookID << " NOT found for update.\n";
    }

    // Deletion
    void remove(int bookID) {
        int index = hashFunction(bookID);
        BookNode* current = table[index];
        BookNode* prev = nullptr;

        while (current != nullptr) {
            if (current->bookID == bookID) {
                if (prev == nullptr) {
                    table[index] = current->next;
                } else {
                    prev->next = current->next;
                }
                std::cout << "Deleted Book ID " << bookID << " (\""
                          << current->title << "\") from Index " << index << "\n";
                delete current;
                return;
            }
            prev = current;
            current = current->next;
        }
        std::cout << "Book ID " << bookID << " NOT found for deletion.\n";
    }

    // Display all Book IDs and details according to their hash indexes
    void display() const {
        std::cout << "\n--- Hash Table (Library Book Management) ---\n";
        for (int i = 0; i < TABLE_SIZE; ++i) {
            std::cout << "Index " << i << ": ";
            BookNode* current = table[i];
            if (current == nullptr) {
                std::cout << "NULL\n";
            } else {
                while (current != nullptr) {
                    std::cout << "[" << current->bookID << " | " << current->title
                              << " | " << current->author << "] -> ";
                    current = current->next;
                }
                std::cout << "NULL\n";
            }
        }
    }
};

int main() {
    std::cout << "=========================================================\n";
    std::cout << "    LIBRARY BOOK MANAGEMENT SYSTEM (SEPARATE CHAINING)   \n";
    std::cout << "=========================================================\n\n";

    BookHashTable bookTable;

    // Insert required Book IDs: 201, 211, 221, 202, 212, 222, 203
    std::cout << "[1] Inserting Book Records:\n";
    bookTable.insert(201, "Data Structures", "Mark Allen");
    bookTable.insert(211, "C++ Programming", "Bjarne Stroustrup");
    bookTable.insert(221, "Database Systems", "Elmasri");
    bookTable.insert(202, "Operating Systems", "Galvin");
    bookTable.insert(212, "Computer Networks", "Tanenbaum");
    bookTable.insert(222, "Algorithms", "CLRS");
    bookTable.insert(203, "Artificial Intelligence", "Russell");

    std::cout << "\nHash Table after Insertions:";
    bookTable.display();

    // Searching
    std::cout << "\n[2] Searching Book Records:\n";
    bookTable.search(212);
    bookTable.search(299);

    // Updating
    std::cout << "\n[3] Updating Book Record (ID 211):\n";
    bookTable.update(211, "The C++ Programming Language (4th Ed)", "Bjarne Stroustrup");
    std::cout << "\nUpdated Hash Table after Update:";
    bookTable.display();

    // Deletion
    std::cout << "\n[4] Deleting Book Record (ID 221):\n";
    bookTable.remove(221);
    std::cout << "\nUpdated Hash Table after Deletion:";
    bookTable.display();

    return 0;
}
