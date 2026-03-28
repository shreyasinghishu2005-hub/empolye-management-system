#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

class Employee {
private:
    string employeeId;
    string name;
    string role;
    string department;
    string phoneNo;
    string emailId;
    string address;
    string accountNo;
    double workingHours;
    double hourlyRate;
    string entryTime;
    string exitTime;
    string attendanceStatus;
    string mood;

    static string readLine(const string &label) {
        string value;
        cout << label;
        getline(cin, value);
        return value;
    }

    static double readPositiveDouble(const string &label) {
        double value;
        while (true) {
            cout << label;
            if (cin >> value && value >= 0) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
            cout << "Invalid value. Try again.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    static bool looksLikeEmail(const string &email) {
        size_t atPos = email.find('@');
        size_t dotPos = email.rfind('.');
        return !email.empty() && atPos != string::npos && dotPos != string::npos && atPos < dotPos;
    }

public:
    Employee()
        : workingHours(0.0), hourlyRate(250.0), attendanceStatus("Present"), mood("Neutral") {}

    string getEmployeeId() const { return employeeId; }
    string getName() const { return name; }
    string getDepartment() const { return department; }
    double getWorkingHours() const { return workingHours; }
    string getAttendanceStatus() const { return attendanceStatus; }

    double getDailyPayEstimate() const { return workingHours * hourlyRate; }

    void inputDetails() {
        cout << "\nEnter employee details\n";
        cout << "----------------------\n";
        employeeId = readLine("Employee ID: ");
        name = readLine("Name: ");
        role = readLine("Role (HR / Manager / Employee): ");
        department = readLine("Department: ");
        phoneNo = readLine("Phone No: ");

        while (true) {
            emailId = readLine("Email ID: ");
            if (looksLikeEmail(emailId))
                break;
            cout << "Invalid email format. Try again.\n";
        }

        address = readLine("Address: ");
        accountNo = readLine("Account No: ");
        workingHours = readPositiveDouble("Working Hours: ");
        hourlyRate = readPositiveDouble("Hourly Rate: ");
        entryTime = readLine("Entry Time (HH:MM): ");
        exitTime = readLine("Exit Time (HH:MM): ");
        attendanceStatus = readLine("Attendance Status (Present / Late / Remote / Leave): ");
        mood = readLine("Mood (Great / Good / Neutral / Tired): ");

        if (attendanceStatus.empty())
            attendanceStatus = "Present";
        if (mood.empty())
            mood = "Neutral";
    }

    void updateDetails() {
        string value;

        cout << "\nUpdate employee details\n";
        cout << "-----------------------\n";

        value = readLine("Name [" + name + "]: ");
        if (!value.empty())
            name = value;

        value = readLine("Role [" + role + "]: ");
        if (!value.empty())
            role = value;

        value = readLine("Department [" + department + "]: ");
        if (!value.empty())
            department = value;

        value = readLine("Phone No [" + phoneNo + "]: ");
        if (!value.empty())
            phoneNo = value;

        value = readLine("Email ID [" + emailId + "]: ");
        if (!value.empty() && looksLikeEmail(value))
            emailId = value;

        value = readLine("Address [" + address + "]: ");
        if (!value.empty())
            address = value;

        value = readLine("Account No [" + accountNo + "]: ");
        if (!value.empty())
            accountNo = value;

        value = readLine("Working Hours [" + to_string(workingHours) + "]: ");
        if (!value.empty()) {
            stringstream ss(value);
            double parsed = 0.0;
            if (ss >> parsed && parsed >= 0)
                workingHours = parsed;
        }

        value = readLine("Hourly Rate [" + to_string(hourlyRate) + "]: ");
        if (!value.empty()) {
            stringstream ss(value);
            double parsed = 0.0;
            if (ss >> parsed && parsed >= 0)
                hourlyRate = parsed;
        }

        value = readLine("Entry Time [" + entryTime + "]: ");
        if (!value.empty())
            entryTime = value;

        value = readLine("Exit Time [" + exitTime + "]: ");
        if (!value.empty())
            exitTime = value;

        value = readLine("Attendance Status [" + attendanceStatus + "]: ");
        if (!value.empty())
            attendanceStatus = value;

        value = readLine("Mood [" + mood + "]: ");
        if (!value.empty())
            mood = value;
    }

    void markAttendance() {
        cout << "\nMark attendance for " << name << "\n";
        cout << "---------------------------\n";

        string value = readLine("Attendance Status [" + attendanceStatus + "]: ");
        if (!value.empty())
            attendanceStatus = value;

        value = readLine("Entry Time [" + entryTime + "]: ");
        if (!value.empty())
            entryTime = value;

        value = readLine("Exit Time [" + exitTime + "]: ");
        if (!value.empty())
            exitTime = value;
    }

    void displayCard() const {
        cout << left << setw(10) << employeeId << setw(18) << name << setw(14) << role
             << setw(14) << department << setw(14) << attendanceStatus << setw(10)
             << fixed << setprecision(1) << workingHours << '\n';
    }

    void displayFullDetails() const {
        cout << "\nEmployee Details\n";
        cout << "----------------\n";
        cout << "Employee ID    : " << employeeId << '\n';
        cout << "Name           : " << name << '\n';
        cout << "Role           : " << role << '\n';
        cout << "Department     : " << department << '\n';
        cout << "Phone No       : " << phoneNo << '\n';
        cout << "Email ID       : " << emailId << '\n';
        cout << "Address        : " << address << '\n';
        cout << "Account No     : " << accountNo << '\n';
        cout << "Working Hours  : " << fixed << setprecision(1) << workingHours << '\n';
        cout << "Hourly Rate    : " << fixed << setprecision(2) << hourlyRate << '\n';
        cout << "Daily Pay Est. : " << fixed << setprecision(2) << getDailyPayEstimate() << '\n';
        cout << "Entry Time     : " << entryTime << '\n';
        cout << "Exit Time      : " << exitTime << '\n';
        cout << "Attendance     : " << attendanceStatus << '\n';
        cout << "Mood           : " << mood << '\n';
    }

    string toFileRow() const {
        ostringstream out;
        out << employeeId << '|'
            << name << '|'
            << role << '|'
            << department << '|'
            << phoneNo << '|'
            << emailId << '|'
            << address << '|'
            << accountNo << '|'
            << workingHours << '|'
            << hourlyRate << '|'
            << entryTime << '|'
            << exitTime << '|'
            << attendanceStatus << '|'
            << mood;
        return out.str();
    }

    static Employee fromFileRow(const string &row) {
        Employee employee;
        vector<string> parts;
        string token;
        stringstream ss(row);

        while (getline(ss, token, '|')) {
            parts.push_back(token);
        }

        if (parts.size() == 13 || parts.size() == 14) {
            employee.employeeId = parts[0];
            employee.name = parts[1];
            employee.role = parts[2];
            employee.department = parts[3];
            employee.phoneNo = parts[4];
            employee.emailId = parts[5];
            employee.address = parts[6];
            employee.accountNo = parts[7];

            stringstream(parts[8]) >> employee.workingHours;

            int offset = 0;
            if (parts.size() == 14) {
                stringstream(parts[9]) >> employee.hourlyRate;
                offset = 1;
            }

            employee.entryTime = parts[9 + offset];
            employee.exitTime = parts[10 + offset];
            employee.attendanceStatus = parts[11 + offset];
            employee.mood = parts[12 + offset];
        }

        return employee;
    }

    bool nameContains(const string &queryLower) const {
        string lowerName = name;
        transform(lowerName.begin(), lowerName.end(), lowerName.begin(), [](unsigned char c) {
            return static_cast<char>(tolower(c));
        });
        return lowerName.find(queryLower) != string::npos;
    }

    string toCsvRow() const {
        ostringstream out;
        out << employeeId << ','
            << name << ','
            << role << ','
            << department << ','
            << phoneNo << ','
            << emailId << ','
            << attendanceStatus << ','
            << fixed << setprecision(1) << workingHours << ','
            << fixed << setprecision(2) << hourlyRate << ','
            << fixed << setprecision(2) << getDailyPayEstimate();
        return out.str();
    }
};

class EmployeeManagementSystem {
private:
    vector<Employee> employees;
    const string storageFile = "employees_data.txt";

    string activeRole;

    static string readLine(const string &label) {
        string value;
        cout << label;
        getline(cin, value);
        return value;
    }

    static int readMenuChoice() {
        int choice;
        while (true) {
            cout << "Choose an option: ";
            if (cin >> choice) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return choice;
            }
            cout << "Invalid menu choice. Try again.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    int findEmployeeIndexById(const string &employeeId) const {
        for (size_t i = 0; i < employees.size(); ++i) {
            if (employees[i].getEmployeeId() == employeeId) {
                return static_cast<int>(i);
            }
        }
        return -1;
    }

    int countByStatus(const string &status) const {
        int count = 0;
        for (const Employee &employee : employees) {
            if (employee.getAttendanceStatus() == status) {
                ++count;
            }
        }
        return count;
    }

    bool canModifyRecords() const {
        return activeRole == "HR" || activeRole == "Manager";
    }

    void denyModifyMessage() const {
        cout << "Only HR/Manager can modify records in this mode.\n";
    }

    static string toLowerCopy(string value) {
        transform(value.begin(), value.end(), value.begin(), [](unsigned char c) {
            return static_cast<char>(tolower(c));
        });
        return value;
    }

public:
    void loadFromFile() {
        employees.clear();
        ifstream file(storageFile);
        string row;
        while (getline(file, row)) {
            if (!row.empty())
                employees.push_back(Employee::fromFileRow(row));
        }
    }

    void saveToFile() const {
        ofstream file(storageFile);
        for (const Employee &employee : employees) {
            file << employee.toFileRow() << '\n';
        }
    }

    void addEmployee() {
        if (!canModifyRecords()) {
            denyModifyMessage();
            return;
        }

        Employee employee;
        employee.inputDetails();
        if (findEmployeeIndexById(employee.getEmployeeId()) != -1) {
            cout << "Employee ID already exists.\n";
            return;
        }
        employees.push_back(employee);
        saveToFile();
        cout << "Employee added successfully.\n";
    }

    void listEmployees() const {
        if (employees.empty()) {
            cout << "\nNo employee records found.\n";
            return;
        }

        cout << '\n' << left << setw(10) << "Emp ID" << setw(18) << "Name"
             << setw(14) << "Role" << setw(14) << "Dept" << setw(14) << "Attendance"
             << setw(10) << "Hours" << '\n';
        cout << string(80, '-') << '\n';

        for (const Employee &employee : employees) {
            employee.displayCard();
        }
    }

    void searchEmployeeById() const {
        string targetId = readLine("\nEnter Employee ID to search: ");
        int index = findEmployeeIndexById(targetId);
        if (index == -1) {
            cout << "Employee not found.\n";
            return;
        }
        employees[index].displayFullDetails();
    }

    void searchEmployeeByName() const {
        string query = toLowerCopy(readLine("\nEnter name keyword: "));
        if (query.empty()) {
            cout << "Please enter a keyword.\n";
            return;
        }

        bool found = false;
        for (const Employee &employee : employees) {
            if (employee.nameContains(query)) {
                employee.displayFullDetails();
                found = true;
            }
        }

        if (!found) {
            cout << "No employee matched this name keyword.\n";
        }
    }

    void updateEmployee() {
        if (!canModifyRecords()) {
            denyModifyMessage();
            return;
        }

        string targetId = readLine("\nEnter Employee ID to update: ");
        int index = findEmployeeIndexById(targetId);
        if (index == -1) {
            cout << "Employee not found.\n";
            return;
        }
        employees[index].updateDetails();
        saveToFile();
        cout << "Employee updated successfully.\n";
    }

    void deleteEmployee() {
        if (!canModifyRecords()) {
            denyModifyMessage();
            return;
        }

        string targetId = readLine("\nEnter Employee ID to delete: ");
        int index = findEmployeeIndexById(targetId);
        if (index == -1) {
            cout << "Employee not found.\n";
            return;
        }
        employees.erase(employees.begin() + index);
        saveToFile();
        cout << "Employee deleted successfully.\n";
    }

    void markAttendance() {
        if (!canModifyRecords()) {
            denyModifyMessage();
            return;
        }

        string targetId = readLine("\nEnter Employee ID to mark attendance: ");
        int index = findEmployeeIndexById(targetId);
        if (index == -1) {
            cout << "Employee not found.\n";
            return;
        }
        employees[index].markAttendance();
        saveToFile();
        cout << "Attendance updated successfully.\n";
    }

    void sortByName() {
        sort(employees.begin(), employees.end(), [](const Employee &a, const Employee &b) {
            return a.getName() < b.getName();
        });
        cout << "Employees sorted by name.\n";
        listEmployees();
    }

    void sortByHoursDesc() {
        sort(employees.begin(), employees.end(), [](const Employee &a, const Employee &b) {
            return a.getWorkingHours() > b.getWorkingHours();
        });
        cout << "Employees sorted by working hours (high to low).\n";
        listEmployees();
    }

    void showPayrollEstimate() const {
        if (employees.empty()) {
            cout << "No employee records found.\n";
            return;
        }

        double totalPay = 0.0;
        for (const Employee &employee : employees) {
            totalPay += employee.getDailyPayEstimate();
        }

        cout << "\nPayroll Estimate (Per Day)\n";
        cout << "--------------------------\n";
        cout << "Total Daily Payout: " << fixed << setprecision(2) << totalPay << '\n';
    }

    void exportCsvReport() const {
        const string csvFile = "employees_report.csv";
        ofstream out(csvFile);
        out << "EmployeeID,Name,Role,Department,Phone,Email,Attendance,WorkingHours,HourlyRate,DailyPayEstimate\n";

        for (const Employee &employee : employees) {
            out << employee.toCsvRow() << '\n';
        }

        cout << "CSV report exported to " << csvFile << "\n";
    }

    void showDashboard() const {
        cout << "\nSmart Dashboard Summary\n";
        cout << "-----------------------\n";
        cout << "Total Employees : " << employees.size() << '\n';
        cout << "Present Today   : " << countByStatus("Present") << '\n';
        cout << "Late Today      : " << countByStatus("Late") << '\n';
        cout << "Remote Today    : " << countByStatus("Remote") << '\n';
        cout << "On Leave        : " << countByStatus("Leave") << '\n';
    }

    void showWorkflowGuide() const {
        cout << "\nEasy Workflow\n";
        cout << "-------------\n";
        cout << "1. Add employee details with working hours and pay rate.\n";
        cout << "2. Mark attendance and update entry/exit times.\n";
        cout << "3. Search and sort employees quickly.\n";
        cout << "4. Check dashboard and payroll estimate.\n";
        cout << "5. Export CSV report for HR records.\n";
    }

    void setupRoleMode() {
        while (true) {
            activeRole = readLine("Login as role (HR / Manager / Employee): ");
            if (activeRole == "HR" || activeRole == "Manager" || activeRole == "Employee") {
                cout << "Logged in as " << activeRole << "\n";
                return;
            }
            cout << "Invalid role. Please choose HR, Manager, or Employee.\n";
        }
    }

    void run() {
        loadFromFile();
        setupRoleMode();

        int choice = 0;
        do {
            cout << "\n========================================\n";
            cout << " Smart Employee Management System\n";
            cout << "========================================\n";
            cout << "1. Add Employee\n";
            cout << "2. View All Employees\n";
            cout << "3. Search Employee by ID\n";
            cout << "4. Search Employee by Name\n";
            cout << "5. Update Employee by ID\n";
            cout << "6. Delete Employee by ID\n";
            cout << "7. Mark Attendance\n";
            cout << "8. Show Dashboard Summary\n";
            cout << "9. Sort Employees by Name\n";
            cout << "10. Sort Employees by Working Hours\n";
            cout << "11. Show Payroll Estimate\n";
            cout << "12. Export CSV Report\n";
            cout << "13. Show Workflow Guide\n";
            cout << "14. Exit\n";

            choice = readMenuChoice();
            switch (choice) {
            case 1:
                addEmployee();
                break;
            case 2:
                listEmployees();
                break;
            case 3:
                searchEmployeeById();
                break;
            case 4:
                searchEmployeeByName();
                break;
            case 5:
                updateEmployee();
                break;
            case 6:
                deleteEmployee();
                break;
            case 7:
                markAttendance();
                break;
            case 8:
                showDashboard();
                break;
            case 9:
                sortByName();
                break;
            case 10:
                sortByHoursDesc();
                break;
            case 11:
                showPayrollEstimate();
                break;
            case 12:
                exportCsvReport();
                break;
            case 13:
                showWorkflowGuide();
                break;
            case 14:
                saveToFile();
                cout << "Saving and closing the system.\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
            }
        } while (choice != 14);
    }
};

int main() {
    EmployeeManagementSystem system;
    system.run();
    return 0;
}
