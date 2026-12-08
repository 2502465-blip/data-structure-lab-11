#include <iostream>
#include <string>

// ============================================================================
// Data Structure Lab - Lab 11 (Hash Functions & Separate Chaining)
// Task 1: University Student Record Management System
// ============================================================================

class StudentNode {
public:
    int studentID;
    std::string name;
    std::string department;
    StudentNode* next;

    StudentNode(int id, const std::string& studentName, const std::string& dept)
        : studentID(id), name(studentName), department(dept), next(nullptr) {}
};

class StudentHashTable {
private:
    static const int TABLE_SIZE = 10;
    StudentNode* table[TABLE_SIZE];

    int hashFunction(int studentID) const {
        return studentID % TABLE_SIZE;
    }

public:
    StudentHashTable() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            table[i] = nullptr;
        }
    }

    ~StudentHashTable() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            StudentNode* current = table[i];
            while (current != nullptr) {
                StudentNode* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }

    // Insertion (append to linked list at hash index)
    void insert(int studentID, const std::string& name, const std::string& department) {
        int index = hashFunction(studentID);
        StudentNode* newNode = new StudentNode(studentID, name, department);

        if (table[index] == nullptr) {
            table[index] = newNode;
        } else {
            StudentNode* current = table[index];
            while (current->next != nullptr) {
                if (current->studentID == studentID) {
                    std::cout << "[Warning] Student ID " << studentID << " already exists.\n";
                    delete newNode;
                    return;
                }
                current = current->next;
            }
            if (current->studentID == studentID) {
                std::cout << "[Warning] Student ID " << studentID << " already exists.\n";
                delete newNode;
                return;
            }
            current->next = newNode;
        }
        std::cout << "Inserted Student ID " << studentID << " (" << name
                  << ", " << department << ") at Index " << index << "\n";
    }

    // Searching
    void search(int studentID) const {
        int index = hashFunction(studentID);
        StudentNode* current = table[index];

        while (current != nullptr) {
            if (current->studentID == studentID) {
                std::cout << "Found Student at Index " << index << " -> "
                          << "ID: " << current->studentID
                          << ", Name: " << current->name
                          << ", Dept: " << current->department << "\n";
                return;
            }
            current = current->next;
        }
        std::cout << "Student ID " << studentID << " NOT found.\n";
    }

    // Updating
    void update(int studentID, const std::string& newName, const std::string& newDepartment) {
        int index = hashFunction(studentID);
        StudentNode* current = table[index];

        while (current != nullptr) {
            if (current->studentID == studentID) {
                current->name = newName;
                current->department = newDepartment;
                std::cout << "Updated Student ID " << studentID << " -> Name: "
                          << newName << ", Dept: " << newDepartment << "\n";
                return;
            }
            current = current->next;
        }
        std::cout << "Student ID " << studentID << " NOT found for update.\n";
    }

    // Deletion
    void remove(int studentID) {
        int index = hashFunction(studentID);
        StudentNode* current = table[index];
        StudentNode* prev = nullptr;

        while (current != nullptr) {
            if (current->studentID == studentID) {
                if (prev == nullptr) {
                    table[index] = current->next;
                } else {
                    prev->next = current->next;
                }
                std::cout << "Deleted Student ID " << studentID << " ("
                          << current->name << ") from Index " << index << "\n";
                delete current;
                return;
            }
            prev = current;
            current = current->next;
        }
        std::cout << "Student ID " << studentID << " NOT found for deletion.\n";
    }

    // Display all Hash Table indexes and their linked lists
    void display() const {
        std::cout << "\n--- Hash Table (University Student Records) ---\n";
        for (int i = 0; i < TABLE_SIZE; ++i) {
            std::cout << "Index " << i << ": ";
            StudentNode* current = table[i];
            if (current == nullptr) {
                std::cout << "NULL\n";
            } else {
                while (current != nullptr) {
                    std::cout << "[" << current->studentID << " | " << current->name
                              << " | " << current->department << "] -> ";
                    current = current->next;
                }
                std::cout << "NULL\n";
            }
        }
    }

    // Count and display the total number of students stored at each index
    void displayCountsPerIndex() const {
        std::cout << "\n--- Total Number of Students at Each Index ---\n";
        int total = 0;
        for (int i = 0; i < TABLE_SIZE; ++i) {
            int count = 0;
            StudentNode* current = table[i];
            while (current != nullptr) {
                count++;
                current = current->next;
            }
            total += count;
            std::cout << "Index " << i << ": " << count << " student(s)\n";
        }
        std::cout << "Total Students in Hash Table: " << total << "\n";
    }
};

int main() {
    std::cout << "=========================================================\n";
    std::cout << "  UNIVERSITY STUDENT RECORD MANAGEMENT (SEPARATE CHAIN)  \n";
    std::cout << "=========================================================\n\n";

    StudentHashTable studentTable;

    // Insert required Student IDs: 105, 115, 125, 135, 106, 116, 126
    std::cout << "[1] Inserting Student Records:\n";
    studentTable.insert(105, "Ali", "BSDS");
    studentTable.insert(115, "Ayesha", "BSAI");
    studentTable.insert(125, "Bilal", "BSCS");
    studentTable.insert(135, "Fatima", "BSDS");
    studentTable.insert(106, "Hamza", "BSAI");
    studentTable.insert(116, "Zainab", "BSSE");
    studentTable.insert(126, "Usman", "BSDS");

    studentTable.display();
    studentTable.displayCountsPerIndex();

    // Searching
    std::cout << "\n[2] Searching Student Records:\n";
    studentTable.search(125);
    studentTable.search(199);

    // Updating
    std::cout << "\n[3] Updating Student Record (ID 115):\n";
    studentTable.update(115, "Ayesha Khan", "BSDS");
    studentTable.display();

    // Deletion
    std::cout << "\n[4] Deleting Student Record (ID 125):\n";
    studentTable.remove(125);
    studentTable.display();
    studentTable.displayCountsPerIndex();

    return 0;
}
