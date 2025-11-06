#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class AssignmentRecord {
protected:
    int roll;
    int assignmentId;
public:
    AssignmentRecord(int r, int a) : roll(r), assignmentId(a) {}
    virtual string getStatus() = 0;
    virtual void save() {
        ofstream fout("assignment_records.txt", ios::app);
        if (fout.is_open()) {
            fout << "Roll: " << roll
                 << ", AssignmentID: " << assignmentId
                 << ", Status: " << getStatus() << endl;
            fout.close();
            cout << "\nRecord saved.\n";
        } else {
            cout << "\nError opening assignment_records.txt\n";
        }
    }
    virtual ~AssignmentRecord() {}
};

class SubmittedRecord : public AssignmentRecord {
public:
    SubmittedRecord(int r, int a) : AssignmentRecord(r, a) {}
    string getStatus() override {
        return "Submitted";
    }
};

void addStudent() {
    int roll;
    string name;
    cout << "\nEnter Roll No: ";
    cin >> roll;
    cout << "Enter Name: ";
    cin >> ws;
    getline(cin, name);

    ofstream fout("students.txt", ios::app);
    if (fout.is_open()) {
        fout << "Roll: " << roll << ", Name: " << name << endl;
        fout.close();
        cout << "\nStudent added.\n";
    } else {
        cout << "\nError opening students.txt\n";
    }
}

void addAssignment() {
    int id;
    string title;
    cout << "\nEnter Assignment ID: ";
    cin >> id;
    cout << "Enter Assignment Title: ";
    cin >> ws;
    getline(cin, title);

    ofstream fout("assignments.txt", ios::app);
    if (fout.is_open()) {
        fout << "ID: " << id << ", Title: " << title << endl;
        fout.close();
        cout << "\nAssignment added.\n";
    } else {
        cout << "\nError opening assignments.txt\n";
    }
}

void displayFile(const string &fname, const string &title) {
    ifstream fin(fname);
    string line;
    cout << "\n===== " << title << " =====\n";
    if (fin.is_open()) {
        bool empty = true;
        while (getline(fin, line)) {
            cout << line << endl;
            empty = false;
        }
        if (empty) cout << "No data.\n";
        fin.close();
    } else {
        cout << "Cannot open " << fname << endl;
    }
}

void markAssignmentRecord() {
    int roll, assignmentId;
    cout << "\nEnter Student Roll No: ";
    cin >> roll;

    displayFile("assignments.txt", "Assignments");
    cout << "\nEnter Assignment ID to mark as submitted: ";
    cin >> assignmentId;

    SubmittedRecord rec(roll, assignmentId);
    rec.save();
}

void displayAll() {
    displayFile("students.txt", "Students");
    displayFile("assignments.txt", "Assignments");
    displayFile("assignment_records.txt", "Assignment Records");
}

int main() {
    int choice;
    do {
        cout << "\n==== Student Assignment Management ====\n";
        cout << "1. Add Student\n";
        cout << "2. Add Assignment\n";
        cout << "3. Add Assignment Record (Submitted)\n";
        cout << "4. Display All\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            addStudent();
        } else if (choice == 2) {
            addAssignment();
        } else if (choice == 3) {
            markAssignmentRecord();
        } else if (choice == 4) {
            displayAll();
        } else if (choice == 5) {
            cout << "\nExiting...\n";
        } else {
            cout << "\nInvalid choice.\n";
        }
    } while (choice != 5);

    return 0;
}
