#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

// Student Structure
struct Student {
    int id;
    string name;
    string department;
};

const string FILE_NAME = "students_db.txt";

// StudentManager Class
class StudentManager {
private:
    vector<Student> students;

    // Load data from file into memory
    void loadFromFile() {
        students.clear();
        ifstream file(FILE_NAME);
        if (!file.is_open()) return;

        Student s;
        while (file >> s.id >> ws && getline(file, s.name, ',') && getline(file, s.department)) {
            students.push_back(s);
        }
        file.close();
    }

    // Save data from memory to file
    void saveToFile() {
        ofstream file(FILE_NAME, ios::trunc);
        for (const auto& s : students) {
            file << s.id << " " << s.name << "," << s.department << "\n";
        }
        file.close();
    }

public:
    StudentManager() {
        loadFromFile();
    }

    void addStudent() {
        Student s;
        cout << "\n--- Add New Student ---\n";
        cout << "Enter Student ID: ";
        cin >> s.id;

        // Check if ID already exists
        for (const auto& existing : students) {
            if (existing.id == s.id) {
                cout << "Error: Student ID " << s.id << " already exists.\n";
                return;
            }
        }

        cin.ignore();
        cout << "Enter Student Name: ";
        getline(cin, s.name);
        cout << "Enter Department: ";
        getline(cin, s.department);

        students.push_back(s);
        saveToFile();
        cout << "Student added successfully!\n";
    }

    void displayStudents() {
        if (students.empty()) {
            cout << "\nNo student records found.\n";
            return;
        }

        cout << "\n---------------------------------------------------\n";
        cout << left << setw(10) << "ID" << setw(25) << "Name" << setw(20) << "Department" << "\n";
        cout << "---------------------------------------------------\n";
        for (const auto& s : students) {
            cout << left << setw(10) << s.id << setw(25) << s.name << setw(20) << s.department << "\n";
        }
        cout << "---------------------------------------------------\n";
    }

    void updateStudent() {
        int targetId;
        cout << "\nEnter Student ID to update: ";
        cin >> targetId;

        for (auto& s : students) {
            if (s.id == targetId) {
                cin.ignore();
                cout << "Enter New Name (Current: " << s.name << "): ";
                getline(cin, s.name);
                cout << "Enter New Department (Current: " << s.department << "): ";
                getline(cin, s.department);
                
                saveToFile();
                cout << "Student record updated successfully!\n";
                return;
            }
        }
        cout << "Error: Student with ID " << targetId << " not found.\n";
    }

    void deleteStudent() {
        int targetId;
        cout << "\nEnter Student ID to delete: ";
        cin >> targetId;

        for (auto it = students.begin(); it != students.end(); ++it) {
            if (it->id == targetId) {
                students.erase(it);
                saveToFile();
                cout << "Student record deleted successfully!\n";
                return;
            }
        }
        cout << "Error: Student with ID " << targetId << " not found.\n";
    }
};

int main() {
    StudentManager sm;
    int choice;

    do {
        cout << "\n=================================\n";
        cout << "    Student Management System    \n";
        cout << "=================================\n";
        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Update Student Record\n";
        cout << "4. Delete Student Record\n";
        cout << "5. Exit\n";
        cout << "Enter your choice (1-5): ";
        
        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        switch (choice) {
            case 1: sm.addStudent(); break;
            case 2: sm.displayStudents(); break;
            case 3: sm.updateStudent(); break;
            case 4: sm.deleteStudent(); break;
            case 5: cout << "Exiting system. Goodbye!\n"; break;
            default: cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 5);

    return 0;
}
