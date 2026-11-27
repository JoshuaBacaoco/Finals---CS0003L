#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

int main(){

    double hr  = 109.54;        
    double ovr = 136.93;        
    double hpd = 8;           

    int choice, days, irregularDays;
    string ID, name;
    double hours, overtimeHours, underHours;
    bool valid;


    double pay, overtime, gross, undertime, base;
    double msc, phBase, pgBase, sss, philhealth, pagibig;
    double taxable, tax, netPay, deductions;


    int employeeCount = 0;
    double totalGross = 0, totalDeductions = 0, totalNet = 0;

    cout << fixed << setprecision(2);       

    do{

        cout << "\n========================================\n";
        cout << "            PAYROLL SYSTEM\n";
        cout << "========================================\n";
        cout << "  [1] Process Employee Payroll\n";
        cout << "  [2] Show Payroll Summary\n";
        cout << "  [0] Exit\n";
        cout << "----------------------------------------\n";

        while(true){
            cout << "Choose: ";
            if(cin >> choice && choice >= 0 && choice <= 2){
                cin.ignore(100, '\n');     // remove the leftover Enter
                break;                      // valid, leave the loop
            }
            cout << "Invalid Entry. Enter a number from 0 to 2.\n";
            cin.clear();                    // reset cin after a bad input
            cin.ignore(100, '\n');         // throw away what was typed
        }


        if(choice == 1){

            while(true){
                cout << "Enter ID (12 digits): ";
                cin >> ID;
                cin.ignore(1000, '\n');

                valid = (ID.length() == 12);           
                for(int i = 0; i < (int)ID.length(); i++){
                    if(ID[i] < '0' || ID[i] > '9'){     // every character must be a digit
                        valid = false;
                    }
                }
                if(valid){
                    break;
                }
                cout << "Invalid Entry. ID must be 12 digits.\n";
            }


            while(true){
                cout << "Enter Name: ";
                getline(cin, name);
                if(!name.empty()){
                    break;
                }
                cout << "Invalid Entry. Name cannot be empty.\n";
            }


            while(true){
                cout << "How many days are in this pay period?: ";
                if(cin >> days && days >= 1 && days <= 31){
                    cin.ignore(1000, '\n');
                    break;
                }
                cout << "Invalid Entry. Enter a number from 1 to 31.\n";
                cin.clear();
                cin.ignore(1000, '\n');
            }

            while(true){
                cout << "How many days were NOT exactly 8 hours (overtime, undertime, or absent)?: ";
                if(cin >> irregularDays && irregularDays >= 0 && irregularDays <= days){
                    cin.ignore(1000, '\n');
                    break;
                }
                cout << "Invalid Entry. Enter a number from 0 to " << days << ".\n";
                cin.clear();
                cin.ignore(1000, '\n');
            }

            overtimeHours = 0;
            underHours = 0;

            for(int i = 1; i <= irregularDays; i++){
                cout << "Irregular day " << i << endl;
                while(true){
                    cout << "Hours worked (0 if absent): ";
                    if(cin >> hours && hours >= 0 && hours <= 24){
                        cin.ignore(1000, '\n');
                        break;
                    }
                    cout << "Invalid Entry. Enter a number from 0 to 24.\n";
                    cin.clear();
                    cin.ignore(1000, '\n');
                }
                if(hours > hpd){
                    overtimeHours += hours - hpd;   // extra hours = overtime
                } else {
                    underHours += hpd - hours;      // missing hours = undertime
                }
            }

            // pay computation
            pay       = hr * hpd * days;            // basic pay for all scheduled days
            overtime  = ovr * overtimeHours;        // overtime pay
            gross     = pay + overtime;
            undertime = hr * underHours;            // deduction for missing hours
            base      = gross - undertime;          // pay used for the contributions

            msc = (int)((base + 250) / 500) * 500;
            if(msc < 5000)  msc = 5000;
            if(msc > 35000) msc = 35000;
            sss = msc * 0.05;


            phBase = base;
            if(phBase < 10000)  phBase = 10000;
            if(phBase > 100000) phBase = 100000;
            philhealth = phBase * 0.025;


            pgBase = base;
            if(pgBase > 10000) pgBase = 10000;
            pagibig = pgBase * 0.02;


            taxable    = base - sss - philhealth - pagibig;
            tax        = taxable * 0.15;
            netPay     = taxable - tax;
            deductions = undertime + sss + philhealth + pagibig + tax;


            employeeCount++;
            totalGross += gross;
            totalDeductions += deductions;
            totalNet += netPay;


    cout << "\n========================================\n";
    cout << "                PAYSLIP\n";
    cout << "========================================\n";
    cout << left << setw(22) << "Name:"                << name << endl;
    cout << left << setw(22) << "ID Number:"           << ID << endl;
    cout << left << setw(22) << "Days in pay period:"  << days << endl;
    cout << left << setw(22) << "Overtime hours:"      << overtimeHours << endl;
    cout << left << setw(22) << "Undertime hours:"     << underHours << endl;
    cout << "----------------------------------------\n";
    cout << left << setw(22) << "Basic pay:"           << right << setw(14) << pay << endl;
    cout << left << setw(22) << "Overtime pay:"        << right << setw(14) << overtime << endl;
    cout << left << setw(22) << "Gross pay:"           << right << setw(14) << gross << endl;
    cout << "----------------------------------------\n";
    cout << left << setw(22) << "Undertime deduction:" << right << setw(14) << undertime << endl;
    cout << left << setw(22) << "SSS:"                 << right << setw(14) << sss << endl;
    cout << left << setw(22) << "PhilHealth:"          << right << setw(14) << philhealth << endl;
    cout << left << setw(22) << "Pag-IBIG:"            << right << setw(14) << pagibig << endl;
    cout << left << setw(22) << "Tax:"                 << right << setw(14) << tax << endl;
    cout << "----------------------------------------\n";
    cout << left << setw(22) << "NET PAY:"             << right << setw(14) << netPay << endl;
    cout << "========================================\n";


        } else if(choice == 2){
            if(employeeCount == 0){
                cout << "No employees processed yet.\n";
            } else {
                cout << "\n--- PAYROLL SUMMARY ---\n";
                cout << "Employees processed: " << employeeCount << endl;
                cout << "Total gross pay:     " << totalGross << endl;
                cout << "Total deductions:    " << totalDeductions << endl;
                cout << "Total net payroll:   " << totalNet << endl;
            }

        // ----- EXIT -----
        } else {
            cout << "Goodbye!\n";
        }

    } while(choice != 0);

    return 0;
}