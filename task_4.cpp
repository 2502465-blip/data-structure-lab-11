#include <iostream>
#include <string>

// ============================================================================
// Data Structure Lab - Lab 11 (Hash Functions & Separate Chaining)
// Task 4: Hospital Patient Record Management System
// ============================================================================

class PatientNode {
public:
    int patientID;
    std::string name;
    int age;
    std::string assignedDoctor;
    PatientNode* next;

    PatientNode(int id, const std::string& patientName, int patientAge, const std::string& doctor)
        : patientID(id), name(patientName), age(patientAge),
          assignedDoctor(doctor), next(nullptr) {}
};

class PatientHashTable {
private:
    static const int TABLE_SIZE = 10;
    PatientNode* table[TABLE_SIZE];

    int hashFunction(int patientID) const {
        return patientID % TABLE_SIZE;
    }

public:
    PatientHashTable() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            table[i] = nullptr;
        }
    }

    ~PatientHashTable() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            PatientNode* current = table[i];
            while (current != nullptr) {
                PatientNode* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }

    // Insertion
    void insert(int patientID, const std::string& name, int age, const std::string& assignedDoctor) {
        int index = hashFunction(patientID);
        PatientNode* newNode = new PatientNode(patientID, name, age, assignedDoctor);

        if (table[index] == nullptr) {
            table[index] = newNode;
        } else {
            PatientNode* current = table[index];
            while (current->next != nullptr) {
                if (current->patientID == patientID) {
                    std::cout << "[Warning] Patient ID " << patientID << " already exists.\n";
                    delete newNode;
                    return;
                }
                current = current->next;
            }
            if (current->patientID == patientID) {
                std::cout << "[Warning] Patient ID " << patientID << " already exists.\n";
                delete newNode;
                return;
            }
            current->next = newNode;
        }
        std::cout << "Inserted Patient ID " << patientID << " (" << name
                  << ", Age: " << age << ", Doctor: " << assignedDoctor
                  << ") at Index " << index << "\n";
    }

    // Searching
    void search(int patientID) const {
        int index = hashFunction(patientID);
        PatientNode* current = table[index];

        while (current != nullptr) {
            if (current->patientID == patientID) {
                std::cout << "Found Patient at Index " << index << " -> "
                          << "ID: " << current->patientID
                          << ", Name: " << current->name
                          << ", Age: " << current->age
                          << ", Doctor: " << current->assignedDoctor << "\n";
                return;
            }
            current = current->next;
        }
        std::cout << "Patient ID " << patientID << " NOT found.\n";
    }

    // Updating
    void update(int patientID, const std::string& newName, int newAge, const std::string& newDoctor) {
        int index = hashFunction(patientID);
        PatientNode* current = table[index];

        while (current != nullptr) {
            if (current->patientID == patientID) {
                current->name = newName;
                current->age = newAge;
                current->assignedDoctor = newDoctor;
                std::cout << "Updated Patient ID " << patientID << " -> Name: "
                          << newName << ", Age: " << newAge
                          << ", Doctor: " << newDoctor << "\n";
                return;
            }
            current = current->next;
        }
        std::cout << "Patient ID " << patientID << " NOT found for update.\n";
    }

    // Deletion
    void remove(int patientID) {
        int index = hashFunction(patientID);
        PatientNode* current = table[index];
        PatientNode* prev = nullptr;

        while (current != nullptr) {
            if (current->patientID == patientID) {
                if (prev == nullptr) {
                    table[index] = current->next;
                } else {
                    prev->next = current->next;
                }
                std::cout << "Deleted Patient ID " << patientID << " ("
                          << current->name << ") from Index " << index << "\n";
                delete current;
                return;
            }
            prev = current;
            current = current->next;
        }
        std::cout << "Patient ID " << patientID << " NOT found for deletion.\n";
    }

    // Display all patient records in the Hash Table
    void display() const {
        std::cout << "\n--- Hash Table (Hospital Patient Records) ---\n";
        for (int i = 0; i < TABLE_SIZE; ++i) {
            std::cout << "Index " << i << ": ";
            PatientNode* current = table[i];
            if (current == nullptr) {
                std::cout << "NULL\n";
            } else {
                while (current != nullptr) {
                    std::cout << "[" << current->patientID << " | " << current->name
                              << " | Age:" << current->age << " | "
                              << current->assignedDoctor << "] -> ";
                    current = current->next;
                }
                std::cout << "NULL\n";
            }
        }
    }
};

int main() {
    std::cout << "=========================================================\n";
    std::cout << "  HOSPITAL PATIENT RECORD MANAGEMENT (SEPARATE CHAINING) \n";
    std::cout << "=========================================================\n\n";

    PatientHashTable patientTable;

    // Insert required Patient IDs: 401, 411, 421, 402, 412, 422, 403
    std::cout << "[1] Inserting Patient Records:\n";
    patientTable.insert(401, "Imran", 34, "Dr. Kamran");
    patientTable.insert(411, "Sana", 28, "Dr. Ayesha");
    patientTable.insert(421, "Bilal", 45, "Dr. Salman");
    patientTable.insert(402, "Hina", 22, "Dr. Ayesha");
    patientTable.insert(412, "Junaid", 51, "Dr. Tariq");
    patientTable.insert(422, "Areeba", 30, "Dr. Kamran");
    patientTable.insert(403, "Omar", 39, "Dr. Salman");

    std::cout << "\nHash Table after Insertions:";
    patientTable.display();

    // Searching
    std::cout << "\n[2] Searching Patient Records:\n";
    patientTable.search(412);
    patientTable.search(499);

    // Updating
    std::cout << "\n[3] Updating Patient Record (ID 411):\n";
    patientTable.update(411, "Sana Javed", 29, "Dr. Tariq");
    std::cout << "\nUpdated Hash Table after Update:";
    patientTable.display();

    // Deletion
    std::cout << "\n[4] Deleting Patient Record (ID 421):\n";
    patientTable.remove(421);
    std::cout << "\nUpdated Hash Table after Deletion:";
    patientTable.display();

    return 0;
}
