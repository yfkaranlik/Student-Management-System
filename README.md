# Student Management System

A console-based Student Management System written in C. This project allows users to manage student records through a simple menu-driven interface.

## Features

- Add Students: Register new students with a unique ID, full name, and three exam grades.
- List Students: Display all registered students and their average grades.
- Best & Worst Students:** Find students with the highest and lowest average grades.
- Search by ID: Find a student using their unique ID.
- Search by Name: Search for students by their full name (case-insensitive for English letters).
- Update Records: Modify student IDs, names, and exam grades.
- Delete Students: Remove student records with confirmation.
- Input Validation: Check user inputs and prevent invalid grades, duplicate IDs, and incomplete records.

## Technologies Used

- C Programming Language
- Standard C Libraries:
  - stdio.h
  - string.h

## Concepts Practiced

This project was developed to practice fundamental C programming concepts, including:

- Variables and data types
- Functions and pointers
- Arrays and multidimensional arrays
- Strings and string manipulation
- Loops and conditional statements
- Input validation
- Searching and basic data management

## How to Compile and Run

Make sure GCC is installed on your system.

1. Compile the program:


gcc "student_management_system(C).c" -o student_system -Wall -Wextra -pedantic


2. Run the program:

On Windows:


.\student_system.exe


On Linux / macOS:


./student_system


## Limitations

- Student records are stored in memory.
- All data is lost when the program is closed.
- The system supports up to 100 students.
- Each student has three exam grades.
- Name searching handles basic English uppercase and lowercase letters.

## Future Improvements

- Save and load student records using file handling.
- Add sorting options for student records.
- Improve search functionality.
- Add more flexible grading options.

## Author

Developed as a personal C programming project to improve problem-solving and programming skills.
