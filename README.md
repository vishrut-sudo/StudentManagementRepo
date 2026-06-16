# Student Management System

A professional, console-based Student Management System written in C++. This application allows users to easily manage student records with persistent file storage.

## Key Features
* **Add Students**: Register new students with a unique ID, Name, and Department.
* **Display Records**: View all existing student records in a clean, tabular format.
* **Update Records**: Modify existing student names and departments using their unique ID.
* **Delete Records**: Remove student records from the database.
* **Persistent Storage**: All changes are automatically saved to `students_db.txt`, ensuring data is not lost between sessions.
* **Menu-Driven Interface**: Simple and intuitive terminal navigation.

## Repository Structure
This repository contains the bare essentials needed to run the program:
* `main.cpp` - The complete C++ source code.
* `README.md` - Documentation and instructions.

## How to Compile and Run
Ensure you have a C++ compiler (like `g++`) installed on your system.

1. Open your terminal or command prompt.
2. Navigate to the directory containing `main.cpp`.
3. Compile the code:
   ```bash
   g++ main.cpp -o student_system
   ```
4. Run the executable:
   * On Linux/Mac: `./student_system`
   * On Windows: `student_system.exe`
