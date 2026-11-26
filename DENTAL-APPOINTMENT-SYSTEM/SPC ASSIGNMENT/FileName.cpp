#include <iostream>
#include <string>
#include <iomanip>
#include <cctype>
#include <limits>
#include <sstream>
#include <cstdlib>

using namespace std;

// Maximum capacity constants
const int MAX_PATIENTS = 100;
const int MAX_SERVICES = 5;
const int MAX_APPOINTMENTS = 100;

// Structure definitions
struct Patient {
    string patientID;
    string patientName;
    string icNumber;
    string phoneNumber;
    char gender;
    int age;
};

struct Service {
    string serviceCode;
    string serviceName;
    double treatmentPrice;
    int duration;
    string description;
};

struct Appointment {
    string appointmentID;
    string patientID;
    string patientName;
    string serviceCode;
    int day;
    int month;
    int year;
    int timeSlot;
    string assignedDentist;
};

// Clear input stream buffer
void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Validate numeric string
bool isNumeric(const string& str) {
    if (str.empty()) return false;
    for (char c : str) {
        if (!isdigit(c)) return false;
    }
    return true;
}

// Validate alphabetic name
bool isValidName(const string& str) {
    if (str.empty()) return false;
    for (char c : str) {
        if (!isalpha(c) && !isspace(c)) return false;
    }
    return true;
}

// Validate patient ID format (P followed by non-zero digits)
bool isValidPatientID(const string& id) {
    if (id.length() < 4) return false;
    if (id[0] != 'P' && id[0] != 'p') return false;

    bool hasNonZeroDigit = false;
    for (size_t i = 1; i < id.length(); i++) {
        if (!isdigit(id[i])) return false;
        if (id[i] != '0') {
            hasNonZeroDigit = true;
        }
    }
    return hasNonZeroDigit;
}

// Validate calendar date range and leap year
bool isValidDate(int d, int m, int y) {
    if (y < 2026 || y > 2030)
        return false;

    if (m < 1 || m > 12)
        return false;

    if (d < 1 || d > 31)
        return false;

    if (m == 2) {
        bool isLeap = (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
        if (isLeap && d > 29) return false;
        if (!isLeap && d > 28) return false;
    }

    if ((m == 4 || m == 6 || m == 9 || m == 11) && d > 30)
        return false;

    return true;
}

// Parse and validate date string in DD/MM/YYYY format
bool parseDate(const string& dateStr, int& day, int& month, int& year) {
    if (dateStr.length() < 8 || dateStr.length() > 10) return false;

    size_t firstSlash = dateStr.find('/');
    if (firstSlash == string::npos) return false;

    size_t secondSlash = dateStr.find('/', firstSlash + 1);
    if (secondSlash == string::npos) return false;

    string dStr = dateStr.substr(0, firstSlash);
    string mStr = dateStr.substr(firstSlash + 1, secondSlash - firstSlash - 1);
    string yStr = dateStr.substr(secondSlash + 1);

    if (!isNumeric(dStr) || !isNumeric(mStr) || !isNumeric(yStr)) return false;
    if (dStr.empty() || mStr.empty() || yStr.empty()) return false;

    day = stoi(dStr);
    month = stoi(mStr);
    year = stoi(yStr);

    return isValidDate(day, month, year);
}

// Option 1: Display available dental services
void displayServices(const Service services[], int serviceCount) {
    cout << "\n========================================================================================\n";
    cout << "                                  DENTAL SERVICES MENU                                  \n";
    cout << "========================================================================================\n";

    cout << setfill(' ') << left
        << setw(8) << "Code"
        << setw(24) << "Service Name"
        << setw(14) << "Duration"
        << setw(14) << "Price (RM)"
        << "Description"
        << endl;

    cout << "----------------------------------------------------------------------------------------\n";

    for (int i = 0; i < serviceCount; i++) {
        cout << setfill(' ') << left
            << setw(8) << services[i].serviceCode
            << setw(24) << services[i].serviceName
            << setw(4) << services[i].duration << " mins      "
            << "RM "
            << right
            << setw(6)
            << fixed
            << setprecision(2)
            << services[i].treatmentPrice
            << "   "
            << left
            << services[i].description
            << endl;
    }

    cout << "========================================================================================\n";
}

// Option 2: Register a new patient record
void registerPatient(Patient patients[], int& patientCount) {
    if (patientCount >= MAX_PATIENTS) {
        cout << "\n[ERROR] Patient database is full!\n";
        return;
    }

    Patient newPatient;
    bool isDuplicate, isValidFormat;

    cout << "\n--------------------------------------------------\n";
    cout << "              PATIENT REGISTRATION                \n";
    cout << "--------------------------------------------------\n";

    // Validate patient ID format and uniqueness
    do {
        isDuplicate = false;

        cout << "Enter Patient ID (e.g., P001): ";
        cin >> newPatient.patientID;

        if (!newPatient.patientID.empty()) {
            newPatient.patientID[0] = toupper(newPatient.patientID[0]);
        }

        isValidFormat = isValidPatientID(newPatient.patientID);

        if (!isValidFormat) {
            cout << "[ERROR] Invalid Patient ID! "
                << "Must start with 'P' followed by at least 3 digits "
                << "(not P000).\n";
            continue;
        }

        for (int i = 0; i < patientCount; i++) {
            if (patients[i].patientID == newPatient.patientID) {
                cout << "[ERROR] Duplicate Patient ID! "
                    << "Please try again.\n";
                isDuplicate = true;
                break;
            }
        }

    } while (!isValidFormat || isDuplicate);

    clearInputBuffer();

    // Validate full name
    do {
        cout << "Enter Full Name: ";
        getline(cin, newPatient.patientName);

        if (!isValidName(newPatient.patientName)) {
            cout << "[ERROR] Invalid Name! Letters and spaces only.\n";
        }

    } while (!isValidName(newPatient.patientName));

    // Validate 12-digit IC number
    do {
        cout << "Enter IC Number (12 digits): ";
        cin >> newPatient.icNumber;

        if (!isNumeric(newPatient.icNumber) || newPatient.icNumber.length() != 12) {
            cout << "[ERROR] Invalid IC Number! 12 digits required.\n";
        }

    } while (!isNumeric(newPatient.icNumber) || newPatient.icNumber.length() != 12);

    // Validate 10-11 digit phone number
    do {
        cout << "Enter Phone Number (10-11 digits): ";
        cin >> newPatient.phoneNumber;

        if (!isNumeric(newPatient.phoneNumber) ||
            newPatient.phoneNumber.length() < 10 ||
            newPatient.phoneNumber.length() > 11) {
            cout << "[ERROR] Invalid Phone Number!\n";
        }

    } while (!isNumeric(newPatient.phoneNumber) ||
        newPatient.phoneNumber.length() < 10 ||
        newPatient.phoneNumber.length() > 11);

    // Validate single character gender
    string genderInput;
    do {
        cout << "Enter Gender (M/F): ";
        cin >> genderInput;
        clearInputBuffer();

        if (genderInput.length() == 1 && (genderInput[0] == 'M' || genderInput[0] == 'm')) {
            newPatient.gender = 'M';
            break;
        }
        else if (genderInput.length() == 1 && (genderInput[0] == 'F' || genderInput[0] == 'f')) {
            newPatient.gender = 'F';
            break;
        }
        else {
            cout << "[ERROR] Invalid Gender! Please enter 'M' or 'F' only.\n";
        }

    } while (true);

    // Validate age range
    while (true) {
        cout << "Enter Age (1-120): ";

        if (cin >> newPatient.age && newPatient.age >= 1 && newPatient.age <= 120) {
            break;
        }

        cout << "[ERROR] Invalid Age!\n";
        clearInputBuffer();
    }

    clearInputBuffer();

    patients[patientCount] = newPatient;
    patientCount++;

    cout << "\n[SUCCESS] Patient registered successfully!\n";
}

// Convert slot number to time string
string getTimeString(int slot) {
    switch (slot) {
    case 1:
        return "09:00 AM";
    case 2:
        return "10:30 AM";
    case 3:
        return "12:00 PM";
    case 4:
        return "02:30 PM";
    case 5:
        return "04:00 PM";
    default:
        return "Unknown";
    }
}

// Option 3: Book a dental appointment with clash verification
void bookAppointment(
    const Patient patients[],
    int patientCount,
    const Service services[],
    int serviceCount,
    Appointment appointments[],
    int& apptCount,
    int& totalLifetimeBookings
) {
    if (patientCount == 0) {
        cout << "\n[ERROR] No patients registered. Please register a patient first!\n";
        return;
    }

    if (apptCount >= MAX_APPOINTMENTS) {
        cout << "\n[ERROR] Appointment slots are completely full!\n";
        return;
    }

    Appointment newAppt;
    bool patientFound = false;

    cout << "\n--------------------------------------------------\n";
    cout << "              BOOK AN APPOINTMENT                 \n";
    cout << "--------------------------------------------------\n";

    // Verify patient existence
    string searchPatientID;
    cout << "Enter Patient ID: ";
    cin >> searchPatientID;

    if (!searchPatientID.empty()) {
        searchPatientID[0] = toupper(searchPatientID[0]);
    }

    for (int i = 0; i < patientCount; i++) {
        if (patients[i].patientID == searchPatientID) {
            patientFound = true;
            newAppt.patientID = patients[i].patientID;
            newAppt.patientName = patients[i].patientName;
            break;
        }
    }

    if (!patientFound) {
        cout << "[ERROR] Patient ID not found in system!\n";
        clearInputBuffer();
        return;
    }

    // Verify service selection
    bool serviceFound = false;
    displayServices(services, serviceCount);

    cout << "\nEnter Service Code (e.g., S01): ";
    cin >> newAppt.serviceCode;

    for (size_t i = 0; i < newAppt.serviceCode.length(); i++) {
        newAppt.serviceCode[i] = toupper(newAppt.serviceCode[i]);
    }

    for (int i = 0; i < serviceCount; i++) {
        if (services[i].serviceCode == newAppt.serviceCode) {
            serviceFound = true;
            break;
        }
    }

    if (!serviceFound) {
        cout << "[ERROR] Invalid Service Code!\n";
        clearInputBuffer();
        return;
    }

    // Input and validate booking date
    string inputDateStr;
    do {
        cout << "Enter Appointment Date (DD/MM/YYYY): ";
        cin >> inputDateStr;

        if (!parseDate(inputDateStr, newAppt.day, newAppt.month, newAppt.year)) {
            cout << "[ERROR] Invalid Date format or out-of-range date! Please use DD/MM/YYYY.\n";
            clearInputBuffer();
        }
        else {
            break;
        }
    } while (true);

    cout << "\nAvailable Slots: "
        << "[1] 09:00 AM  "
        << "[2] 10:30 AM  "
        << "[3] 12:00 PM  "
        << "[4] 02:30 PM  "
        << "[5] 04:00 PM\n";

    // Select time slot
    do {
        cout << "Select Time Slot (1-5): ";

        if (!(cin >> newAppt.timeSlot) || newAppt.timeSlot < 1 || newAppt.timeSlot > 5) {
            cout << "[ERROR] Invalid choice. Select 1 to 5.\n";
            clearInputBuffer();
        }
        else {
            break;
        }
    } while (true);

    // Assign dentist
    int dentistChoice;
    cout << "\nAvailable Dentists: "
        << "[1] Dr. Tan   "
        << "[2] Dr. Sarah\n";

    do {
        cout << "Select Dentist (1-2): ";

        if (!(cin >> dentistChoice) || (dentistChoice != 1 && dentistChoice != 2)) {
            cout << "[ERROR] Invalid choice. Select 1 or 2.\n";
            clearInputBuffer();
        }
        else {
            newAppt.assignedDentist = (dentistChoice == 1) ? "Dr. Tan" : "Dr. Sarah";
            break;
        }
    } while (true);

    clearInputBuffer();

    // Check doctor schedule conflicts
    bool clashDetected = false;
    for (int i = 0; i < apptCount; i++) {
        if (appointments[i].year == newAppt.year &&
            appointments[i].month == newAppt.month &&
            appointments[i].day == newAppt.day &&
            appointments[i].timeSlot == newAppt.timeSlot &&
            appointments[i].assignedDentist == newAppt.assignedDentist) {
            clashDetected = true;
            break;
        }
    }

    if (clashDetected) {
        cout << "\n[ERROR] SCHEDULE CLASH! "
            << newAppt.assignedDentist
            << " already has a patient scheduled at "
            << getTimeString(newAppt.timeSlot)
            << " on that date.\n"
            << "Booking failed.\n";
    }
    else {
        totalLifetimeBookings++;
        ostringstream idStream;
        idStream << "A" << setfill('0') << setw(3) << totalLifetimeBookings;
        newAppt.appointmentID = idStream.str();

        appointments[apptCount] = newAppt;
        apptCount++;

        cout << "\n[SUCCESS] Appointment Confirmed!\n";
        cout << "Appt ID: " << newAppt.appointmentID
            << " | Patient: " << newAppt.patientName << "\n";

        cout << "Date: "
            << right << setfill('0') << setw(2) << newAppt.day << "/"
            << right << setfill('0') << setw(2) << newAppt.month << "/"
            << newAppt.year
            << left << setfill(' ')
            << " | Time: " << getTimeString(newAppt.timeSlot)
            << " | Dentist: " << newAppt.assignedDentist << "\n";
    }
}

// Option 4: Cancel appointment and shift remaining array elements
bool cancelAppointment(Appointment appointments[], int& apptCount) {
    if (apptCount == 0) {
        cout << "\n[ERROR] No appointments exist to cancel.\n";
        return false;
    }

    string targetID;

    cout << "\n--------------------------------------------------\n";
    cout << "             CANCEL AN APPOINTMENT                \n";
    cout << "--------------------------------------------------\n";

    cout << "Enter Appointment ID to cancel (e.g., A001): ";
    cin >> targetID;
    clearInputBuffer();

    if (!targetID.empty()) {
        targetID[0] = toupper(targetID[0]);
    }

    // Locate appointment and shift array elements left
    for (int i = 0; i < apptCount; i++) {
        if (appointments[i].appointmentID == targetID) {
            for (int j = i; j < apptCount - 1; j++) {
                appointments[j] = appointments[j + 1];
            }
            apptCount--;
            return true;
        }
    }

    return false;
}

// Option 5: View all active scheduled appointments
void viewAppointments(const Appointment appointments[], int apptCount) {
    if (apptCount == 0) {
        cout << "\n[INFO] No upcoming appointments found.\n";
        return;
    }

    cout << "\n=================================================================================\n";
    cout << "                              UPCOMING APPOINTMENTS                              \n";
    cout << "=================================================================================\n";

    cout << left << setfill(' ')
        << setw(8) << "ID"
        << setw(12) << "Patient ID"
        << setw(10) << "Service"
        << setw(14) << "Date"
        << setw(14) << "Time"
        << "Dentist"
        << endl;

    cout << "---------------------------------------------------------------------------------\n";

    for (int i = 0; i < apptCount; i++) {
        cout << left << setfill(' ')
            << setw(8) << appointments[i].appointmentID
            << setw(12) << appointments[i].patientID
            << setw(10) << appointments[i].serviceCode
            << right
            << setfill('0') << setw(2) << appointments[i].day << "/"
            << setfill('0') << setw(2) << appointments[i].month << "/"
            << appointments[i].year
            << setfill(' ') << "    "
            << left
            << setw(14) << getTimeString(appointments[i].timeSlot)
            << appointments[i].assignedDentist
            << endl;
    }

    cout << "=================================================================================\n";
}

// Option 6: Search patient records or filter appointments by date
void searchRecords(
    const Patient patients[],
    int patientCount,
    const Appointment appointments[],
    int apptCount
) {
    int searchChoice;
    cout << "\n=========================================\n";
    cout << "          SEARCH CLINIC RECORDS          \n";
    cout << "=========================================\n";
    cout << "1. Search Patient by ID or IC\n";
    cout << "2. Search Appointment by Date\n";
    cout << "Enter choice: ";

    if (!(cin >> searchChoice)) {
        cout << "[ERROR] Invalid choice!\n";
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    // Sub-option 1: Search patient by ID or IC
    if (searchChoice == 1) {
        if (patientCount == 0) {
            cout << "\n[INFO] No patients registered yet.\n";
            return;
        }
        string query;
        cout << "Enter Patient ID or IC Number: ";
        cin >> query;
        clearInputBuffer();
        if (!query.empty()) query[0] = toupper(query[0]);

        bool found = false;
        for (int i = 0; i < patientCount; i++) {
            if (patients[i].patientID == query || patients[i].icNumber == query) {
                cout << "\n--- Patient Record Found ---\n";
                cout << "Patient ID:   " << patients[i].patientID << endl;
                cout << "Name:         " << patients[i].patientName << endl;
                cout << "IC Number:    " << patients[i].icNumber << endl;
                cout << "Phone Number: " << patients[i].phoneNumber << endl;
                cout << "Gender:       " << patients[i].gender << endl;
                cout << "Age:          " << patients[i].age << endl;
                found = true;
                break;
            }
        }
        if (!found) cout << "\n[ERROR] No matching patient record found.\n";

    }
    // Sub-option 2: Filter appointments by date
    else if (searchChoice == 2) {
        if (apptCount == 0) {
            cout << "\n[INFO] No appointments found.\n";
            return;
        }
        string dateStr;
        int d, m, y;
        cout << "Enter Date to filter (DD/MM/YYYY): ";
        cin >> dateStr;
        clearInputBuffer();

        if (!parseDate(dateStr, d, m, y)) {
            cout << "[ERROR] Invalid Date format! Please use DD/MM/YYYY.\n";
            return;
        }

        bool found = false;
        cout << "\n--- Appointments on "
            << right << setfill('0') << setw(2) << d << "/"
            << right << setfill('0') << setw(2) << m << "/"
            << y << " ---\n";
        cout << left << setfill(' ')
            << setw(8) << "ID"
            << setw(12) << "Patient ID"
            << setw(10) << "Service"
            << setw(14) << "Time"
            << "Dentist" << endl;
        cout << "---------------------------------------------------------\n";

        for (int i = 0; i < apptCount; i++) {
            if (appointments[i].day == d && appointments[i].month == m && appointments[i].year == y) {
                cout << left << setfill(' ')
                    << setw(8) << appointments[i].appointmentID
                    << setw(12) << appointments[i].patientID
                    << setw(10) << appointments[i].serviceCode
                    << setw(14) << getTimeString(appointments[i].timeSlot)
                    << appointments[i].assignedDentist << endl;
                found = true;
            }
        }
        if (!found) cout << "[INFO] No appointments scheduled for this date.\n";
    }
    else {
        cout << "[ERROR] Invalid search option selected.\n";
    }
}

// Option 7: Reschedule an existing appointment
void rescheduleAppointment(Appointment appointments[], int apptCount) {
    if (apptCount == 0) {
        cout << "\n[ERROR] No appointments scheduled to reschedule.\n";
        return;
    }

    string targetID;
    cout << "\n--------------------------------------------------\n";
    cout << "             RESCHEDULE APPOINTMENT               \n";
    cout << "--------------------------------------------------\n";
    cout << "Enter Appointment ID to reschedule: ";
    cin >> targetID;
    clearInputBuffer();

    if (!targetID.empty()) targetID[0] = toupper(targetID[0]);

    int apptIndex = -1;
    for (int i = 0; i < apptCount; i++) {
        if (appointments[i].appointmentID == targetID) {
            apptIndex = i;
            break;
        }
    }

    if (apptIndex == -1) {
        cout << "[ERROR] Appointment ID not found!\n";
        return;
    }

    int newDay, newMonth, newYear, newSlot;
    string dateStr;
    do {
        cout << "Enter New Date (DD/MM/YYYY): ";
        cin >> dateStr;

        if (!parseDate(dateStr, newDay, newMonth, newYear)) {
            cout << "[ERROR] Invalid Date format. Please use DD/MM/YYYY.\n";
            clearInputBuffer();
        }
        else {
            break;
        }
    } while (true);

    cout << "\nAvailable Slots: "
        << "[1] 09:00 AM  [2] 10:30 AM  [3] 12:00 PM  [4] 02:30 PM  [5] 04:00 PM\n";
    do {
        cout << "Select New Time Slot (1-5): ";
        if (!(cin >> newSlot) || newSlot < 1 || newSlot > 5) {
            cout << "[ERROR] Invalid choice. Select 1 to 5.\n";
            clearInputBuffer();
        }
        else {
            break;
        }
    } while (true);

    clearInputBuffer();

    // Check doctor availability on the new date and slot
    bool clash = false;
    for (int i = 0; i < apptCount; i++) {
        if (i != apptIndex) {
            if (appointments[i].year == newYear &&
                appointments[i].month == newMonth &&
                appointments[i].day == newDay &&
                appointments[i].timeSlot == newSlot &&
                appointments[i].assignedDentist == appointments[apptIndex].assignedDentist) {
                clash = true;
                break;
            }
        }
    }

    if (clash) {
        cout << "\n[ERROR] SCHEDULE CLASH! " << appointments[apptIndex].assignedDentist
            << " is already occupied at that time slot. Rescheduling aborted.\n";
    }
    else {
        appointments[apptIndex].day = newDay;
        appointments[apptIndex].month = newMonth;
        appointments[apptIndex].year = newYear;
        appointments[apptIndex].timeSlot = newSlot;
        cout << "\n[SUCCESS] Appointment " << targetID << " successfully rescheduled to "
            << right << setfill('0') << setw(2) << newDay << "/"
            << right << setfill('0') << setw(2) << newMonth << "/"
            << newYear
            << left << setfill(' ')
            << " at " << getTimeString(newSlot) << "!\n";
    }
}

// Calculate treatment invoice with 6% SST
double calculateBill(double servicePrice) {
    const double SST = 0.06;

    double subtotal = servicePrice;
    double taxAmount = subtotal * SST;
    double totalPayable = subtotal + taxAmount;

    cout << setfill(' ');
    cout << "\n=============================================\n";
    cout << "              DENTAL INVOICE                 \n";
    cout << "=============================================\n";

    cout << left << setw(25) << "Service Price:"
        << "RM " << right << setw(8) << fixed << setprecision(2) << subtotal << endl;

    cout << left << setw(25) << "SST (6%):"
        << "RM " << right << setw(8) << fixed << setprecision(2) << taxAmount << endl;

    cout << "---------------------------------------------\n";

    cout << left << setw(25) << "Total Payable:"
        << "RM " << right << setw(8) << fixed << setprecision(2) << totalPayable << endl;

    cout << "=============================================\n";

    return totalPayable;
}

// Process cash payment and validate tender amount
double processPayment(double totalPayable) {
    double payment;

    cout << fixed << setprecision(2) << setfill(' ');

    cout << "\n=============================================\n";
    cout << "               PAYMENT                       \n";
    cout << "=============================================\n";
    cout << "Total Payable: RM " << totalPayable << endl;

    cout << "Enter Payment Amount: RM ";
    cin >> payment;

    while (payment < totalPayable) {
        cout << "\n[ERROR] Insufficient Payment. Please enter again.\n";
        cout << "Total Payable: RM " << totalPayable << endl;
        cout << "Enter Payment Amount: RM ";
        cin >> payment;
    }

    clearInputBuffer();

    double change = payment - totalPayable;

    cout << "\n---------------------------------------------\n";
    cout << "Payment Received: RM " << payment << endl;
    cout << "Change:           RM " << change << endl;
    cout << "---------------------------------------------\n";
    cout << "[SUCCESS] Payment completed successfully!\n";
    cout << "=============================================\n";

    return change;
}

// Option 8: Billing and payment settlement
void processBilling(
    Appointment appointments[],
    int& apptCount,
    const Service services[],
    int serviceCount,
    double& totalCollectedRevenue,
    int& completedPaymentsCount,
    int serviceCompletedUsage[],
    int& paidDrTan,
    int& paidDrSarah
) {
    if (apptCount == 0) {
        cout << "\n[ERROR] No appointments available for billing.\n";
        return;
    }

    string targetID;

    cout << "\n--------------------------------------------------\n";
    cout << "                BILLING MODULE                   \n";
    cout << "--------------------------------------------------\n";

    cout << "Enter Appointment ID (e.g., A001): ";
    cin >> targetID;
    clearInputBuffer();

    if (!targetID.empty()) {
        targetID[0] = toupper(targetID[0]);
    }

    int appointmentIndex = -1;

    for (int i = 0; i < apptCount; i++) {
        if (appointments[i].appointmentID == targetID) {
            appointmentIndex = i;
            break;
        }
    }

    if (appointmentIndex == -1) {
        cout << "[ERROR] Appointment ID not found!\n";
        return;
    }

    string serviceCode = appointments[appointmentIndex].serviceCode;
    double servicePrice = 0.0;
    int matchedServiceIdx = -1;

    for (int i = 0; i < serviceCount; i++) {
        if (services[i].serviceCode == serviceCode) {
            servicePrice = services[i].treatmentPrice;
            matchedServiceIdx = i;
            break;
        }
    }

    if (matchedServiceIdx == -1) {
        cout << "[ERROR] Service information not found!\n";
        return;
    }

    cout << "\nPatient:        " << appointments[appointmentIndex].patientName << endl;
    cout << "Appointment ID: " << appointments[appointmentIndex].appointmentID << endl;
    cout << "Service Code:   " << serviceCode << endl;

    double totalPayable = calculateBill(servicePrice);
    processPayment(totalPayable);

    // Update financial and workload metrics permanently
    totalCollectedRevenue += totalPayable;
    completedPaymentsCount++;
    serviceCompletedUsage[matchedServiceIdx]++;

    if (appointments[appointmentIndex].assignedDentist == "Dr. Tan") {
        paidDrTan++;
    }
    else {
        paidDrSarah++;
    }

    // Remove settled appointment from active queue
    for (int j = appointmentIndex; j < apptCount - 1; j++) {
        appointments[j] = appointments[j + 1];
    }
    apptCount--;
}

// Option 9: Generate clinic analytics and management report
void generateSystemReport(
    const Patient patients[],
    int patientCount,
    const Service services[],
    int serviceCount,
    const Appointment appointments[],
    int apptCount,
    double totalCollectedRevenue,
    int completedPaymentsCount,
    const int serviceCompletedUsage[],
    int paidDrTan,
    int paidDrSarah
) {
    cout << setfill(' ');
    cout << "\n========================================================================================\n";
    cout << "                         DENTAL CLINIC SYSTEM MANAGEMENT REPORT                         \n";
    cout << "========================================================================================\n";

    // Section 1: Overview
    cout << " [1] CLINIC SUMMARY OVERVIEW\n";
    cout << "     ---------------------------------------------------\n";
    cout << "     Total Registered Patients     : " << patientCount << " / " << MAX_PATIENTS << endl;
    cout << "     Pending Scheduled Consultations: " << apptCount << " / " << MAX_APPOINTMENTS << endl;
    cout << "     Completed Paid Treatments     : " << completedPaymentsCount << endl;

    double pendingRevenue = 0.0;
    int pendingDrTan = 0;
    int pendingDrSarah = 0;
    int totalServiceDemand[MAX_SERVICES] = { 0 };

    for (int i = 0; i < serviceCount; i++) {
        totalServiceDemand[i] = serviceCompletedUsage[i];
    }

    for (int i = 0; i < apptCount; i++) {
        if (appointments[i].assignedDentist == "Dr. Tan") {
            pendingDrTan++;
        }
        else if (appointments[i].assignedDentist == "Dr. Sarah") {
            pendingDrSarah++;
        }

        for (int j = 0; j < serviceCount; j++) {
            if (appointments[i].serviceCode == services[j].serviceCode) {
                pendingRevenue += services[j].treatmentPrice;
                totalServiceDemand[j]++;
                break;
            }
        }
    }

    double pendingSST = pendingRevenue * 0.06;
    double pendingTotal = pendingRevenue + pendingSST;

    // Section 2: Revenue Analysis
    cout << "\n [2] REVENUE ANALYSIS\n";
    cout << "     ---------------------------------------------------\n";
    cout << "     Actual Collected Revenue (Paid) : RM " << fixed << setprecision(2) << totalCollectedRevenue << endl;
    cout << "     Pending Unbilled Pipeline       : RM " << pendingTotal << " (Incl. 6% SST)" << endl;
    cout << "     Total Clinic Lifetime Value     : RM " << (totalCollectedRevenue + pendingTotal) << endl;

    // Section 3: Dentist Workload
    cout << "\n [3] DENTIST WORKLOAD (COMPLETED / PENDING)\n";
    cout << "     ---------------------------------------------------\n";
    cout << "     Dr. Tan Consultations   : " << paidDrTan << " Completed | " << pendingDrTan << " Pending (Total: " << (paidDrTan + pendingDrTan) << ")\n";
    cout << "     Dr. Sarah Consultations : " << paidDrSarah << " Completed | " << pendingDrSarah << " Pending (Total: " << (paidDrSarah + pendingDrSarah) << ")\n";

    // Section 4: Service Demand
    cout << "\n [4] SERVICE POPULARITY & USAGE BREAKDOWN\n";
    cout << "     -------------------------------------------------------------------\n";
    cout << "     " << left << setw(8) << "Code"
        << setw(26) << "Service Name"
        << setw(13) << "Price (RM)"
        << setw(10) << "Paid"
        << "Total Demand" << endl;
    cout << "     -------------------------------------------------------------------\n";

    for (int i = 0; i < serviceCount; i++) {
        cout << "     " << left << setw(8) << services[i].serviceCode
            << setw(26) << services[i].serviceName
            << "RM " << right << setw(7) << fixed << setprecision(2) << services[i].treatmentPrice << "   "
            << left << setw(10) << serviceCompletedUsage[i]
            << totalServiceDemand[i] << endl;
    }

    cout << "========================================================================================\n";
}

int main() {
    // Initial treatment catalogue
    Service services[MAX_SERVICES] = {
        {"S01", "Scaling & Polishing",  150.00, 30, "Teeth cleaning and stain removal"},
        {"S02", "Dental Filling",       120.00, 45, "Composite tooth restoration"},
        {"S03", "Tooth Extraction",     180.00, 45, "Simple dental extraction"},
        {"S04", "Teeth Whitening",      450.00, 60, "Professional bleaching treatment"},
        {"S05", "Root Canal Treatment", 800.00, 90, "Endodontic therapy"}
    };

    // Core storage arrays and counters
    Patient patients[MAX_PATIENTS];
    Appointment appointments[MAX_APPOINTMENTS];

    int patientCount = 0;
    int apptCount = 0;
    int totalLifetimeBookings = 0;

    // Analytics and financial metrics
    double totalCollectedRevenue = 0.0;
    int completedPaymentsCount = 0;
    int serviceCompletedUsage[MAX_SERVICES] = { 0 };
    int paidDrTan = 0;
    int paidDrSarah = 0;

    int choice;

    // Main system menu loop
    do {
        cout << setfill(' ');
        cout << "\n=========================================\n";
        cout << "        DENTAL APPOINTMENT SYSTEM        \n";
        cout << "=========================================\n";
        cout << "1. Display Service Directory\n";
        cout << "2. Register New Patient\n";
        cout << "3. Book Appointment\n";
        cout << "4. Cancel Appointment\n";
        cout << "5. View All Appointments\n";
        cout << "6. Search & Filter Records\n";
        cout << "7. Reschedule Appointment\n";
        cout << "8. Billing & Payment\n";
        cout << "9. Generate Clinic Analytics & Reporting\n";
        cout << "10. Exit\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            cout << "[ERROR] Invalid input! Please enter a number (1 - 10).\n";
            clearInputBuffer();
            continue;
        }

        switch (choice) {
        case 1:
            displayServices(services, MAX_SERVICES);
            break;

        case 2:
            registerPatient(patients, patientCount);
            break;

        case 3:
            bookAppointment(patients, patientCount, services, MAX_SERVICES, appointments, apptCount, totalLifetimeBookings);
            break;

        case 4:
            if (cancelAppointment(appointments, apptCount)) {
                cout << "\n[SUCCESS] Appointment successfully cancelled and removed from system.\n";
            }
            else if (apptCount > 0) {
                cout << "\n[ERROR] Cancellation failed! Appointment ID not found.\n";
            }
            break;

        case 5:
            viewAppointments(appointments, apptCount);
            break;

        case 6:
            searchRecords(patients, patientCount, appointments, apptCount);
            break;

        case 7:
            rescheduleAppointment(appointments, apptCount);
            break;

        case 8:
            processBilling(
                appointments,
                apptCount,
                services,
                MAX_SERVICES,
                totalCollectedRevenue,
                completedPaymentsCount,
                serviceCompletedUsage,
                paidDrTan,
                paidDrSarah
            );
            break;

        case 9:
            generateSystemReport(
                patients,
                patientCount,
                services,
                MAX_SERVICES,
                appointments,
                apptCount,
                totalCollectedRevenue,
                completedPaymentsCount,
                serviceCompletedUsage,
                paidDrTan,
                paidDrSarah
            );
            break;

        case 10:
            cout << "\nExiting Dental Appointment System... Goodbye!\n";
            break;

        default:
            cout << "[ERROR] Invalid menu choice! Enter 1 - 10.\n";
        }

    } while (choice != 10);

    return 0;
}