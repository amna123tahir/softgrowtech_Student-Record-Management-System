#include <iostream>
#include <fstream>
using namespace std;

class Student {
public:
    string name;
    int rollNo;
    float marks;

    void input() {
        cout << "-- enter name: " << endl;
        cin >> name;
        cout << "-- enter roll number: " << endl;
        cin >> rollNo;
        cout << "-- enter marks: " << endl;
        cin >> marks;
    }

    void display() {
        cout << "NAME: " << name  << "| ROLL NO: " << rollNo  << "| MARKS: " << marks << endl;
    }
};

void addStudent() {
    Student s;
    ofstream file("students.txt", ios::app);
    s.input();
    file << s.name << " " << s.rollNo << " " << s.marks << endl;
    file.close();
    cout << "Student added successfully!" << endl;
}

void displayStudents() {
    Student s;
    ifstream file("students.txt");
    cout << endl;
    cout << "-- Student Records --" << endl;
    while (file >> s.name >> s.rollNo >> s.marks) {
        s.display();
    }
    file.close();
}
void updateMarks() {
    int roll;
    cout << "enter Roll Number to update: ";
    cin >> roll;

    ifstream file("students.txt");
    ofstream temp("temp.txt");
    Student s;
    bool found = false;
    while (file >> s.name >> s.rollNo >> s.marks) {
        if (s.rollNo == roll) {
            cout << "Enter new marks: ";
            cin >> s.marks;
            found = true;
        }
        temp << s.name << " " << s.rollNo << " " << s.marks << endl;
    }
    file.close();
    temp.close();
    remove("students.txt");
    rename("temp.txt", "students.txt");
    if (found) cout << "Marks updated successfully!" << endl;
    else cout << "Student not found!" << endl;
}

int main() {
    int choice;

    do {
        cout << endl;
        cout << "--- Student Record System ---" << endl;
        cout << "1. Add Student" << endl;
        cout << "2. Display All Students" << endl;
        cout << "3. Update Marks" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1: addStudent(); break;
        case 2: displayStudents(); break;
        case 3: updateMarks(); break;
        }

    } while (choice != 4);

    return 0;
}