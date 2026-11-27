// ============================================================
// PAYROLL SYSTEM - CCS0006L Final Project
// Concepts used: structures, pointers (dynamic memory), file handling
// Compile: g++ -std=c++17 payroll_system.cpp -o payroll_system
// ============================================================

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <sstream>
#include <limits>

using namespace std;

// ---------- STRUCTURES ----------

// Holds the data of one employee
struct Employee {
    int id;
    string name;
    double hourlyRate;
    double hoursWorked;
};

// Holds the computed pay of one employee
struct Payslip {
    double regularPay;
    double overtimePay;
    double grossPay;
    double tax;
    double sss;
    double philhealth;
    double pagibig;
    double totalDeductions;
    double netPay;
};

// Dynamic list of employees (the array is created with new[])
struct EmployeeList {
    Employee* data;   // pointer to the dynamic array
    int count;        // number of employees stored
    int capacity;     // size of the allocated array
};

// ---------- CONSTANTS ----------
// NOTE: rates are simplified for a school project; update them as needed.
const string FILE_NAME        = "employees.txt";
const double REGULAR_HOURS    = 40.0;   // hours before overtime
const double OVERTIME_MULT    = 1.5;    // overtime multiplier
const double TAX_RATE         = 0.12;   // flat withholding tax
const double SSS_RATE         = 0.045;  // SSS employee share
const double PHILHEALTH_RATE  = 0.025;  // PhilHealth employee share
const double PAGIBIG_RATE     = 0.02;   // Pag-IBIG employee share
const double PAGIBIG_CAP      = 200.0;  // Pag-IBIG maximum contribution

// ---------- INPUT HELPERS ----------

// Reads a whole number and keeps asking until it is valid
int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input. Enter a non-negative whole number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Reads a non-negative decimal number and keeps asking until it is valid
double readDouble(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input. Enter a non-negative number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Reads a full line of text (names with spaces); rejects empty input
string readText(const string& prompt) {
    string text;
    do {
        cout << prompt;
        getline(cin, text);
    } while (text.empty());
    return text;
}

// ---------- MEMORY MANAGEMENT (POINTERS) ----------

// Creates the list with a starting capacity
void initList(EmployeeList* list) {
    list->capacity = 4;
    list->count = 0;
    list->data = new Employee[list->capacity];
}

// Doubles the array size when it is full
void growList(EmployeeList* list) {
    int newCapacity = list->capacity * 2;
    Employee* bigger = new Employee[newCapacity];
    for (int i = 0; i < list->count; ++i) {
        bigger[i] = list->data[i];          // copy old records
    }
    delete[] list->data;                    // free the old array
    list->data = bigger;
    list->capacity = newCapacity;
}

// Returns a pointer to the employee with the given ID, or nullptr if not found
Employee* findEmployee(EmployeeList* list, int id) {
    for (int i = 0; i < list->count; ++i) {
        if ((list->data + i)->id == id) {
            return list->data + i;
        }
    }
    return nullptr;
}

// ---------- PAYROLL COMPUTATION ----------

// Computes gross pay, deductions, and net pay for one employee
Payslip computePay(const Employee* e) {
    Payslip p{};
    double regularHours  = (e->hoursWorked < REGULAR_HOURS) ? e->hoursWorked : REGULAR_HOURS;
    double overtimeHours = (e->hoursWorked > REGULAR_HOURS) ? e->hoursWorked - REGULAR_HOURS : 0.0;

    p.regularPay  = regularHours * e->hourlyRate;
    p.overtimePay = overtimeHours * e->hourlyRate * OVERTIME_MULT;
    p.grossPay    = p.regularPay + p.overtimePay;

    p.tax        = p.grossPay * TAX_RATE;
    p.sss        = p.grossPay * SSS_RATE;
    p.philhealth = p.grossPay * PHILHEALTH_RATE;
    p.pagibig    = p.grossPay * PAGIBIG_RATE;
    if (p.pagibig > PAGIBIG_CAP) p.pagibig = PAGIBIG_CAP;

    p.totalDeductions = p.tax + p.sss + p.philhealth + p.pagibig;
    p.netPay          = p.grossPay - p.totalDeductions;
    return p;
}

// ---------- FILE HANDLING ----------

// Saves all employees to a text file (one record per line, separated by |)
bool saveToFile(const EmployeeList* list) {
    ofstream out(FILE_NAME);
    if (!out) return false;
    for (int i = 0; i < list->count; ++i) {
        const Employee* e = list->data + i;
        out << e->id << '|' << e->name << '|'
            << e->hourlyRate << '|' << e->hoursWorked << '\n';
    }
    return true;
}

// Loads employees from the text file when the program starts
void loadFromFile(EmployeeList* list) {
    ifstream in(FILE_NAME);
    if (!in) return;                        // no file yet = nothing to load

    string line;
    while (getline(in, line)) {
        stringstream ss(line);
        string idStr, name, rateStr, hoursStr;
        if (getline(ss, idStr, '|') && getline(ss, name, '|') &&
            getline(ss, rateStr, '|') && getline(ss, hoursStr)) {
            if (list->count == list->capacity) growList(list);
            Employee* e = list->data + list->count;
            e->id          = stoi(idStr);
            e->name        = name;
            e->hourlyRate  = stod(rateStr);
            e->hoursWorked = stod(hoursStr);
            list->count++;
        }
    }
}

// ---------- MENU FEATURES ----------

// ADD EMPLOYEE: asks for details and saves the record if confirmed
void addEmployee(EmployeeList* list) {
    int id = readInt("Employee ID: ");
    if (findEmployee(list, id) != nullptr) {    // prevent duplicate IDs
        cout << "That ID already exists.\n";
        return;
    }
    if (list->count == list->capacity) growList(list);

    Employee* e = list->data + list->count;
    e->id          = id;
    e->name        = readText("Name: ");
    e->hourlyRate  = readDouble("Hourly rate: ");
    e->hoursWorked = readDouble("Hours worked: ");

    char save;
    cout << "Save this record? (y/n): ";
    cin >> save;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (save == 'y' || save == 'Y') {
        list->count++;
        saveToFile(list) ? cout << "Record saved.\n" : cout << "Error saving file.\n";
    } else {
        cout << "Record discarded.\n";
    }
}

// SEARCH EMPLOYEE: finds by ID and prints the full payslip
void searchEmployee(EmployeeList* list) {
    int id = readInt("Enter ID to search: ");
    Employee* e = findEmployee(list, id);
    if (e == nullptr) {
        cout << "Employee not found.\n";
        return;
    }
    Payslip p = computePay(e);
    cout << fixed << setprecision(2);
    cout << "\n--- PAYSLIP ---\n"
         << "ID:               " << e->id << "\n"
         << "Name:             " << e->name << "\n"
         << "Hourly rate:      " << e->hourlyRate << "\n"
         << "Hours worked:     " << e->hoursWorked << "\n"
         << "Regular pay:      " << p.regularPay << "\n"
         << "Overtime pay:     " << p.overtimePay << "\n"
         << "Gross pay:        " << p.grossPay << "\n"
         << "Tax:              " << p.tax << "\n"
         << "SSS:              " << p.sss << "\n"
         << "PhilHealth:       " << p.philhealth << "\n"
         << "Pag-IBIG:         " << p.pagibig << "\n"
         << "Total deductions: " << p.totalDeductions << "\n"
         << "NET PAY:          " << p.netPay << "\n";
}

// UPDATE EMPLOYEE: changes the rate and hours of an existing employee
void updateEmployee(EmployeeList* list) {
    int id = readInt("Enter ID to update: ");
    Employee* e = findEmployee(list, id);
    if (e == nullptr) {
        cout << "Employee not found.\n";
        return;
    }
    e->hourlyRate  = readDouble("New hourly rate: ");
    e->hoursWorked = readDouble("New hours worked: ");
    saveToFile(list);
    cout << "Record updated.\n";
}

// DELETE EMPLOYEE: removes by ID by shifting the remaining records up
void deleteEmployee(EmployeeList* list) {
    int id = readInt("Enter ID to delete: ");
    Employee* e = findEmployee(list, id);
    if (e == nullptr) {
        cout << "Employee not found.\n";
        return;
    }
    Employee* end = list->data + list->count;
    for (Employee* cur = e; cur + 1 < end; ++cur) {
        *cur = *(cur + 1);                  // shift left using pointers
    }
    list->count--;
    saveToFile(list);
    cout << "Record deleted.\n";
}

// SHOW PAYROLL LIST: prints every employee with gross, deductions, and net pay
void showPayroll(const EmployeeList* list) {
    if (list->count == 0) {
        cout << "No employees yet.\n";
        return;
    }
    cout << fixed << setprecision(2);
    cout << "\n" << left << setw(8) << "ID" << setw(20) << "Name"
         << right << setw(12) << "Gross" << setw(14) << "Deductions"
         << setw(12) << "Net" << "\n";
    cout << string(66, '-') << "\n";

    double totalNet = 0;
    for (int i = 0; i < list->count; ++i) {
        const Employee* e = list->data + i;
        Payslip p = computePay(e);
        cout << left << setw(8) << e->id << setw(20) << e->name
             << right << setw(12) << p.grossPay << setw(14) << p.totalDeductions
             << setw(12) << p.netPay << "\n";
        totalNet += p.netPay;
    }
    cout << string(66, '-') << "\n";
    cout << "Total net payroll: " << totalNet << "\n";
}

// ---------- MAIN ----------

int main() {
    EmployeeList list;
    initList(&list);
    loadFromFile(&list);                    // restore saved records

    int choice;
    do {
        cout << "\n===== PAYROLL SYSTEM =====\n"
             << "1. Add Employee\n"
             << "2. Search Employee (Payslip)\n"
             << "3. Update Employee\n"
             << "4. Delete Employee\n"
             << "5. Show Payroll List\n"
             << "0. Exit\n";
        choice = readInt("Choose: ");

        switch (choice) {
            case 1: addEmployee(&list);    break;
            case 2: searchEmployee(&list); break;
            case 3: updateEmployee(&list); break;
            case 4: deleteEmployee(&list); break;
            case 5: showPayroll(&list);    break;
            case 0: cout << "Goodbye!\n";  break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    delete[] list.data;                     // free dynamic memory before exiting
    return 0;
}