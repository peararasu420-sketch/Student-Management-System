/*
 * ============================================================
 *          STUDENT MANAGEMENT SYSTEM
 *  Console-based | File-persistent | Menu-driven (C++)
 * ============================================================
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <limits>

using namespace std;

// ─────────────────────────────────────────────
//  DATA MODEL
// ─────────────────────────────────────────────
struct Student {
    int    id;
    string name;
    int    age;
    string course;
    float  gpa;
};

// ─────────────────────────────────────────────
//  CONSTANTS
// ─────────────────────────────────────────────
const string DATA_FILE = "students.dat";

// ─────────────────────────────────────────────
//  UTILITY: clear input buffer
// ─────────────────────────────────────────────
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// ─────────────────────────────────────────────
//  UTILITY: trim leading/trailing whitespace
// ─────────────────────────────────────────────
string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    size_t end   = s.find_last_not_of(" \t\r\n");
    return (start == string::npos) ? "" : s.substr(start, end - start + 1);
}

// ─────────────────────────────────────────────
//  FILE I/O  – CSV format: id|name|age|course|gpa
// ─────────────────────────────────────────────
vector<Student> loadAll() {
    vector<Student> students;
    ifstream file(DATA_FILE);
    if (!file.is_open()) return students;   // first run – file absent

    string line;
    while (getline(file, line)) {
        if (trim(line).empty()) continue;
        istringstream ss(line);
        Student s;
        string token;

        getline(ss, token, '|'); s.id     = stoi(token);
        getline(ss, token, '|'); s.name   = token;
        getline(ss, token, '|'); s.age    = stoi(token);
        getline(ss, token, '|'); s.course = token;
        getline(ss, token, '|'); s.gpa    = stof(token);

        students.push_back(s);
    }
    file.close();
    return students;
}

void saveAll(const vector<Student>& students) {
    ofstream file(DATA_FILE, ios::trunc);
    for (const auto& s : students) {
        file << s.id     << '|'
             << s.name   << '|'
             << s.age    << '|'
             << s.course << '|'
             << fixed << setprecision(2) << s.gpa << '\n';
    }
    file.close();
}

// ─────────────────────────────────────────────
//  DISPLAY helpers
// ─────────────────────────────────────────────
void printDivider() {
    cout << string(70, '-') << "\n";
}

void printHeader() {
    printDivider();
    cout << left
         << setw(6)  << "ID"
         << setw(22) << "Name"
         << setw(6)  << "Age"
         << setw(22) << "Course"
         << setw(6)  << "GPA"
         << "\n";
    printDivider();
}

void printRow(const Student& s) {
    cout << left
         << setw(6)  << s.id
         << setw(22) << s.name
         << setw(6)  << s.age
         << setw(22) << s.course
         << setw(6)  << fixed << setprecision(2) << s.gpa
         << "\n";
}

// ─────────────────────────────────────────────
//  NEXT AUTO-INCREMENT ID
// ─────────────────────────────────────────────
int nextId(const vector<Student>& students) {
    int maxId = 0;
    for (const auto& s : students)
        if (s.id > maxId) maxId = s.id;
    return maxId + 1;
}

// ─────────────────────────────────────────────
//  OPERATIONS
// ─────────────────────────────────────────────

// 1. ADD
void addStudent() {
    vector<Student> students = loadAll();
    Student s;
    s.id = nextId(students);

    cout << "\n  ── Add New Student (ID assigned: " << s.id << ") ──\n";

    clearInput();
    cout << "  Full Name   : "; getline(cin, s.name);
    s.name = trim(s.name);
    if (s.name.empty()) { cout << "  [!] Name cannot be empty.\n"; return; }

    cout << "  Age         : "; cin >> s.age;
    if (cin.fail() || s.age <= 0 || s.age > 120) {
        cout << "  [!] Invalid age.\n"; clearInput(); return;
    }

    clearInput();
    cout << "  Course      : "; getline(cin, s.course);
    s.course = trim(s.course);
    if (s.course.empty()) { cout << "  [!] Course cannot be empty.\n"; return; }

    cout << "  GPA (0-4.0) : "; cin >> s.gpa;
    if (cin.fail() || s.gpa < 0 || s.gpa > 4.0) {
        cout << "  [!] Invalid GPA.\n"; clearInput(); return;
    }

    students.push_back(s);
    saveAll(students);
    cout << "  [✓] Student added successfully!\n";
}

// 2. DISPLAY ALL
void displayAll() {
    vector<Student> students = loadAll();
    if (students.empty()) {
        cout << "\n  No records found.\n";
        return;
    }
    cout << "\n  ── All Students (" << students.size() << " record"
         << (students.size() != 1 ? "s" : "") << ") ──\n";
    printHeader();
    for (const auto& s : students) printRow(s);
    printDivider();
}

// 3. SEARCH by ID
void searchById() {
    int id;
    cout << "\n  Enter Student ID to search: "; cin >> id;
    if (cin.fail()) { cout << "  [!] Invalid ID.\n"; clearInput(); return; }

    vector<Student> students = loadAll();
    auto it = find_if(students.begin(), students.end(),
                      [&](const Student& s){ return s.id == id; });

    if (it == students.end()) {
        cout << "  [!] Student with ID " << id << " not found.\n";
    } else {
        cout << "\n";
        printHeader();
        printRow(*it);
        printDivider();
    }
}

// 4. SEARCH by Name (partial, case-insensitive)
void searchByName() {
    clearInput();
    string query;
    cout << "\n  Enter name (or part of name) to search: ";
    getline(cin, query);
    query = trim(query);

    // lowercase for comparison
    string ql = query;
    transform(ql.begin(), ql.end(), ql.begin(), ::tolower);

    vector<Student> students = loadAll();
    vector<Student> results;
    for (const auto& s : students) {
        string nl = s.name;
        transform(nl.begin(), nl.end(), nl.begin(), ::tolower);
        if (nl.find(ql) != string::npos) results.push_back(s);
    }

    if (results.empty()) {
        cout << "  [!] No student found matching \"" << query << "\".\n";
    } else {
        cout << "\n  Found " << results.size() << " match(es):\n";
        printHeader();
        for (const auto& s : results) printRow(s);
        printDivider();
    }
}

// 5. UPDATE
void updateStudent() {
    int id;
    cout << "\n  Enter Student ID to update: "; cin >> id;
    if (cin.fail()) { cout << "  [!] Invalid ID.\n"; clearInput(); return; }

    vector<Student> students = loadAll();
    auto it = find_if(students.begin(), students.end(),
                      [&](const Student& s){ return s.id == id; });

    if (it == students.end()) {
        cout << "  [!] Student not found.\n"; return;
    }

    cout << "\n  Current record:\n";
    printHeader(); printRow(*it); printDivider();
    cout << "  (Press ENTER to keep existing value)\n\n";

    clearInput();
    string input;

    cout << "  New Name [" << it->name << "]: ";
    getline(cin, input);
    if (!trim(input).empty()) it->name = trim(input);

    cout << "  New Age  [" << it->age << "]: ";
    getline(cin, input);
    if (!trim(input).empty()) {
        try { int v = stoi(input); if (v > 0 && v <= 120) it->age = v; }
        catch (...) { cout << "  [!] Invalid age – keeping existing.\n"; }
    }

    cout << "  New Course [" << it->course << "]: ";
    getline(cin, input);
    if (!trim(input).empty()) it->course = trim(input);

    cout << "  New GPA [" << fixed << setprecision(2) << it->gpa << "]: ";
    getline(cin, input);
    if (!trim(input).empty()) {
        try { float v = stof(input); if (v >= 0 && v <= 4.0) it->gpa = v; }
        catch (...) { cout << "  [!] Invalid GPA – keeping existing.\n"; }
    }

    saveAll(students);
    cout << "  [✓] Record updated successfully!\n";
}

// 6. DELETE
void deleteStudent() {
    int id;
    cout << "\n  Enter Student ID to delete: "; cin >> id;
    if (cin.fail()) { cout << "  [!] Invalid ID.\n"; clearInput(); return; }

    vector<Student> students = loadAll();
    auto it = find_if(students.begin(), students.end(),
                      [&](const Student& s){ return s.id == id; });

    if (it == students.end()) {
        cout << "  [!] Student not found.\n"; return;
    }

    cout << "\n  Record to delete:\n";
    printHeader(); printRow(*it); printDivider();

    clearInput();
    cout << "  Confirm deletion? (y/n): ";
    string confirm; getline(cin, confirm);
    if (confirm == "y" || confirm == "Y") {
        students.erase(it);
        saveAll(students);
        cout << "  [✓] Student deleted.\n";
    } else {
        cout << "  Deletion cancelled.\n";
    }
}

// 7. SORT & DISPLAY
void sortAndDisplay() {
    vector<Student> students = loadAll();
    if (students.empty()) { cout << "\n  No records found.\n"; return; }

    cout << "\n  Sort by:\n"
         << "    [1] Name (A-Z)\n"
         << "    [2] GPA  (High → Low)\n"
         << "    [3] ID   (Ascending)\n"
         << "  Choice: ";
    int choice; cin >> choice;

    switch (choice) {
        case 1: sort(students.begin(), students.end(),
                     [](const Student& a, const Student& b){ return a.name < b.name; }); break;
        case 2: sort(students.begin(), students.end(),
                     [](const Student& a, const Student& b){ return a.gpa > b.gpa; });  break;
        case 3: sort(students.begin(), students.end(),
                     [](const Student& a, const Student& b){ return a.id  < b.id;  });  break;
        default: cout << "  [!] Invalid choice.\n"; return;
    }

    printHeader();
    for (const auto& s : students) printRow(s);
    printDivider();
}

// 8. STATISTICS
void showStats() {
    vector<Student> students = loadAll();
    if (students.empty()) { cout << "\n  No records to analyse.\n"; return; }

    float sum = 0, maxGpa = -1, minGpa = 5;
    string topName, botName;

    for (const auto& s : students) {
        sum += s.gpa;
        if (s.gpa > maxGpa) { maxGpa = s.gpa; topName = s.name; }
        if (s.gpa < minGpa) { minGpa = s.gpa; botName = s.name; }
    }

    cout << "\n  ── Statistics ──────────────────────\n";
    cout << "  Total Students : " << students.size()               << "\n";
    cout << "  Average GPA    : " << fixed << setprecision(2) << sum / students.size() << "\n";
    cout << "  Highest GPA    : " << maxGpa << "  (" << topName << ")\n";
    cout << "  Lowest  GPA    : " << minGpa << "  (" << botName << ")\n";
    cout << "  ────────────────────────────────────\n";
}

// ─────────────────────────────────────────────
//  MAIN MENU
// ─────────────────────────────────────────────
void showMenu() {
    cout << "\n";
    cout << "  ╔══════════════════════════════════╗\n";
    cout << "  ║    STUDENT MANAGEMENT SYSTEM     ║\n";
    cout << "  ╠══════════════════════════════════╣\n";
    cout << "  ║  [1]  Add Student                ║\n";
    cout << "  ║  [2]  Display All Students       ║\n";
    cout << "  ║  [3]  Search by ID               ║\n";
    cout << "  ║  [4]  Search by Name             ║\n";
    cout << "  ║  [5]  Update Student             ║\n";
    cout << "  ║  [6]  Delete Student             ║\n";
    cout << "  ║  [7]  Sort & Display             ║\n";
    cout << "  ║  [8]  Statistics                 ║\n";
    cout << "  ║  [0]  Exit                       ║\n";
    cout << "  ╚══════════════════════════════════╝\n";
    cout << "  Choice: ";
}

int main() {
    int choice;
    do {
        showMenu();
        cin >> choice;
        if (cin.fail()) { clearInput(); choice = -1; }

        switch (choice) {
            case 1: addStudent();    break;
            case 2: displayAll();    break;
            case 3: searchById();    break;
            case 4: searchByName();  break;
            case 5: updateStudent(); break;
            case 6: deleteStudent(); break;
            case 7: sortAndDisplay();break;
            case 8: showStats();     break;
            case 0: cout << "\n  Goodbye!\n\n"; break;
            default: cout << "\n  [!] Invalid option – try again.\n"; break;
        }
    } while (choice != 0);

    return 0;
}
