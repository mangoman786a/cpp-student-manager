// Student Management System - C++
// This code intentionally contains various code quality issues for analysis

#include <iostream>
#include <string>
#include <vector>
#include <cstring>

using namespace std;

// Poor naming convention
class student {
public:
    char name[50];  // Unsafe: fixed-size buffer
    int age;
    float gpa;
    
    // Missing constructor
    void setData(char* n, int a, float g) {
        strcpy(name, n);  // SECURITY ISSUE: No bounds checking - buffer overflow risk
        age = a;
        gpa = g;
    }
    
    void display() {
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "GPA: " << gpa << endl;
    }
};

// Global variables (code smell)
int totalStudents = 0;
vector<student> students;

// Function with no input validation
void addStudent() {
    student s;
    char name[100];
    int age;
    float gpa;
    
    cout << "Enter name: ";
    cin.getline(name, 100);  // Potential buffer overflow
    
    cout << "Enter age: ";
    cin >> age;  // No validation
    
    cout << "Enter GPA: ";
    cin >> gpa;  // No validation
    
    cin.ignore();
    
    s.setData(name, age, gpa);
    students.push_back(s);
    totalStudents++;
}

// Memory leak potential
int* createArray(int size) {
    int* arr = new int[size];
    // No delete[] anywhere - memory leak
    return arr;
}

// Unused variable
void calculateAverage() {
    float sum = 0;
    int count = 0;  // Unused variable
    
    for(int i = 0; i < students.size(); i++) {
        sum += students[i].gpa;
    }
    
    if(students.size() > 0)
        cout << "Average GPA: " << sum/students.size() << endl;
}

// Division by zero potential
float divide(int a, int b) {
    return a / b;  // No check for b == 0
}

// SQL Injection vulnerability (simulated)
void searchStudent(string query) {
    // Simulated SQL query with no sanitization
    string sql = "SELECT * FROM students WHERE name = '" + query + "'";
    cout << "Executing: " << sql << endl;
}

// Main with magic numbers
int main() {
    int choice;
    
    while(1) {  // Infinite loop with magic number
        cout << "\n=== Student Management ===" << endl;
        cout << "1. Add Student" << endl;
        cout << "2. Display All" << endl;
        cout << "3. Calculate Average" << endl;
        cout << "4. Exit" << endl;
        cout << "Choice: ";
        cin >> choice;
        cin.ignore();
        
        if(choice == 1) {
            addStudent();
        }
        else if(choice == 2) {
            for(int i = 0; i < students.size(); i++) {
                students[i].display();
                cout << "---" << endl;
            }
        }
        else if(choice == 3) {
            calculateAverage();
        }
        else if(choice == 4) {
            break;
        }
        // No default case - code smell
    }
    
    // Memory not freed properly
    return 0;
}
