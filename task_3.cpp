#include <iostream>
#include <iomanip>
#include <string>

// ============================================================================
// Data Structure Lab - Lab 11 (Hash Functions & Separate Chaining)
// Task 3: Employee Record Management System
// ============================================================================

class EmployeeNode {
public:
    int employeeID;
    std::string name;
    double salary;
    EmployeeNode* next;

    EmployeeNode(int id, const std::string& empName, double empSalary)
        : employeeID(id), name(empName), salary(empSalary), next(nullptr) {}
};

class EmployeeHashTable {
private:
    static const int TABLE_SIZE = 10;
    EmployeeNode* table[TABLE_SIZE];

    int hashFunction(int employeeID) const {
        return employeeID % TABLE_SIZE;
    }

public:
    EmployeeHashTable() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            table[i] = nullptr;
        }
    }

    ~EmployeeHashTable() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            EmployeeNode* current = table[i];
            while (current != nullptr) {
                EmployeeNode* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }

    // Insertion
    void insert(int employeeID, const std::string& name, double salary) {
        int index = hashFunction(employeeID);
        EmployeeNode* newNode = new EmployeeNode(employeeID, name, salary);

        if (table[index] == nullptr) {
            table[index] = newNode;
        } else {
            EmployeeNode* current = table[index];
            while (current->next != nullptr) {
                if (current->employeeID == employeeID) {
                    std::cout << "[Warning] Employee ID " << employeeID << " already exists.\n";
                    delete newNode;
                    return;
                }
                current = current->next;
            }
            if (current->employeeID == employeeID) {
                std::cout << "[Warning] Employee ID " << employeeID << " already exists.\n";
                delete newNode;
                return;
            }
            current->next = newNode;
        }
        std::cout << "Inserted Employee ID " << employeeID << " (" << name
                  << ", $" << std::fixed << std::setprecision(2) << salary
                  << ") at Index " << index << "\n";
    }

    // Searching
    void search(int employeeID) const {
        int index = hashFunction(employeeID);
        EmployeeNode* current = table[index];

        while (current != nullptr) {
            if (current->employeeID == employeeID) {
                std::cout << "Found Employee at Index " << index << " -> "
                          << "ID: " << current->employeeID
                          << ", Name: " << current->name
                          << ", Salary: $" << std::fixed << std::setprecision(2)
                          << current->salary << "\n";
                return;
            }
            current = current->next;
        }
        std::cout << "Employee ID " << employeeID << " NOT found.\n";
    }

    // Updating
    void update(int employeeID, const std::string& newName, double newSalary) {
        int index = hashFunction(employeeID);
        EmployeeNode* current = table[index];

        while (current != nullptr) {
            if (current->employeeID == employeeID) {
                current->name = newName;
                current->salary = newSalary;
                std::cout << "Updated Employee ID " << employeeID << " -> Name: "
                          << newName << ", Salary: $" << std::fixed
                          << std::setprecision(2) << newSalary << "\n";
                return;
            }
            current = current->next;
        }
        std::cout << "Employee ID " << employeeID << " NOT found for update.\n";
    }

    // Deletion
    void remove(int employeeID) {
        int index = hashFunction(employeeID);
        EmployeeNode* current = table[index];
        EmployeeNode* prev = nullptr;

        while (current != nullptr) {
            if (current->employeeID == employeeID) {
                if (prev == nullptr) {
                    table[index] = current->next;
                } else {
                    prev->next = current->next;
                }
                std::cout << "Deleted Employee ID " << employeeID << " ("
                          << current->name << ") from Index " << index << "\n";
                delete current;
                return;
            }
            prev = current;
            current = current->next;
        }
        std::cout << "Employee ID " << employeeID << " NOT found for deletion.\n";
    }

    // Display all employee records in the Hash Table
    void display() const {
        std::cout << "\n--- Hash Table (Employee Record Management) ---\n";
        for (int i = 0; i < TABLE_SIZE; ++i) {
            std::cout << "Index " << i << ": ";
            EmployeeNode* current = table[i];
            if (current == nullptr) {
                std::cout << "NULL\n";
            } else {
                while (current != nullptr) {
                    std::cout << "[" << current->employeeID << " | " << current->name
                              << " | $" << std::fixed << std::setprecision(2)
                              << current->salary << "] -> ";
                    current = current->next;
                }
                std::cout << "NULL\n";
            }
        }
    }
};

int main() {
    std::cout << "=========================================================\n";
    std::cout << "   EMPLOYEE RECORD MANAGEMENT SYSTEM (SEPARATE CHAINING) \n";
    std::cout << "=========================================================\n\n";

    EmployeeHashTable empTable;

    // Insert required Employee IDs: 301, 311, 321, 302, 312, 322
    std::cout << "[1] Inserting Employee Records:\n";
    empTable.insert(301, "Ahmed", 65000.00);
    empTable.insert(311, "Sara", 72000.00);
    empTable.insert(321, "Hassan", 58000.00);
    empTable.insert(302, "Maryam", 80000.00);
    empTable.insert(312, "Tariq", 61000.00);
    empTable.insert(322, "Nadia", 75000.00);

    std::cout << "\nHash Table after Insertions:";
    empTable.display();

    // Searching
    std::cout << "\n[2] Searching Employee Records:\n";
    empTable.search(311);
    empTable.search(399);

    // Updating
    std::cout << "\n[3] Updating Employee Record (ID 321):\n";
    empTable.update(321, "Hassan Raza", 68000.00);
    std::cout << "\nUpdated Hash Table after Update:";
    empTable.display();

    // Deletion
    std::cout << "\n[4] Deleting Employee Record (ID 302):\n";
    empTable.remove(302);
    std::cout << "\nUpdated Hash Table after Deletion:";
    empTable.display();

    return 0;
}
