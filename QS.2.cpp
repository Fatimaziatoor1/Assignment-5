#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

struct Employee {
    int id;
    string name;
    double monthlySalary;
};

void showEmployee(Employee emp, double yearlySalary) {
    cout << "ID: " << emp.id
         << ", Name: " << emp.name
         << ", Monthly Salary: " << emp.monthlySalary
         << ", Yearly Salary: " << yearlySalary << endl;
}

int main() {
    vector<Employee> employees;
    int numEmployees;
    double salaryLimit;

    cout << "How many employees do you want to enter? ";
    cin >> numEmployees;
    cin.ignore();

    for(int i = 0; i < numEmployees; i++) {
        Employee emp;
        cout << "\nEnter details for employee " << i+1 << ":\n";
        cout << "ID: ";
        cin >> emp.id;
        cin.ignore();
        cout << "Name: ";
        getline(cin, emp.name);
        cout << "Monthly Salary: ";
        cin >> emp.monthlySalary;
        cin.ignore();

        employees.push_back(emp);
    }

    cout << "\nEnter the minimum yearly salary to save to file: ";
    cin >> salaryLimit;

    ofstream outFile("high_salary.txt");
    if(!outFile) {
        cout << "Error! Cannot open file to write.\n";
        return 1;
    }

    for(Employee emp : employees) {
        double yearlySalary = emp.monthlySalary * 12;
        if(yearlySalary > salaryLimit) {
            outFile << emp.id << "," << emp.name << "," << emp.monthlySalary << endl;
        }
    }

    outFile.close();

    ifstream inFile("high_salary.txt");
    if(!inFile) {
        cout << "Error! Cannot open file to read.\n";
        return 1;
    }

    cout << "\nEmployees with yearly salary above " << salaryLimit << ":\n";

    string line;
    while(getline(inFile, line)) {
        cout << line << endl;
    }

    inFile.close();
    return 0;
}
