/**
 * Project: Taman Buaya Ticket System
 * Description: A console-based application to manage ticket sales,
 * display schedules, and collect visitor feedback.
 * Features: Arrays, File I/O, Input Validation, Logical Pricing.
 */

#include <iostream>
#include <string>
#include <iomanip> // Used for formatting currency (setprecision)
#include <fstream> // Used for file handling (reading/writing text files)
#include <limits>  // Required for numeric_limits (robust buffer clearing)

using namespace std;

// --- GLOBAL CONSTANTS ---
// Using constants ensures discount rates are easily adjustable in the future
const double DISC_RATE = 0.20; // 20% discount for students
const double OKU_RATE = 0.40;  // 40% discount for OKU (PWD) holders

// --- DATA STRUCTURES ---
// Global array to store event times. Easier to maintain than hardcoded couts.
string EVENTS[5] = {
    "11:30 AM - Stop A While With MR.CHRIS",
    "12:30 PM - Crocodile Feeding Demonstration",
    "02:30 PM - Let's Meet The King & The Wives",
    "04:00 PM - Harris In Action",
    "05:30 PM - Photo Session with Reptiles"
};

// --- FUNCTION PROTOTYPES ---
void showMenu();
void showTicketPrice();
void purchaseTicket();
void showSchedule();
void showGeneralInfo();
void collectRating();
void clearScreen();

int main()
{
    int choice;

    do {
        showMenu();
        cout << "\nEnter your choice (1-6): ";
        cin >> choice;

        // --- INPUT VALIDATION ---
        // Checks if the user entered a non-integer (e.g., "abc") which causes cin to fail.
        if (cin.fail()) {
            cin.clear(); // 1. Clear the error flag on cin
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // 2. Discard bad input
            choice = 0; // 3. Set a safe default to trigger the "Invalid choice" message
        }

        switch (choice) {
        case 1:
            purchaseTicket(); // Feature: Ordering Interface
            break;
        case 2:
            showSchedule();   // Feature: Event Schedule (Array Loop)
            break;
        case 3:
            showGeneralInfo();
            break;
        case 4:
            showTicketPrice(); // Feature: Pricing Table
            break;
        case 5:
            collectRating();   // Feature: File I/O for Feedback
            break;
        case 6:
            cout << "\nExiting System. Thank you for visiting Taman Buaya!\n";
            break;
        default:
            cout << "\n[!] Invalid choice. Please try again.\n";
        }

        // --- SYSTEM PAUSE LOGIC ---
        // We pause the screen so the user can read the output before the menu re-appears.
        if (choice != 6) {
            cout << "\nPress Enter to return to main menu...";
            // Ensure buffer is empty so cin.get() actually waits for a keypress
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
            clearScreen();
        }

    } while (choice != 6); // Continue looping until user chooses Exit (6)

    return 0;
}

// --- FUNCTIONS IMPLEMENTATION ---

void showMenu() {
    cout << "========================================\n";
    cout << "   TAMAN BUAYA MELAKA TICKET SYSTEM   \n";
    cout << "========================================\n";
    cout << "1. Purchase Ticket\n";
    cout << "2. View Event Schedule\n";
    cout << "3. General Information\n";
    cout << "4. Show Ticket Price\n";
    cout << "5. Rate System\n";
    cout << "6. Exit\n";
    cout << "========================================\n";
}

// Feature: Event Schedule
void showSchedule() {
    cout << "\n--- DAILY SHOWTIME SCHEDULE ---\n";
    // Loop through the EVENTS array. 
    // Using a loop makes it easy to add more events later without changing this function.
    for (int i = 0; i < 5; i++) {
        cout << (i + 1) << ". " << EVENTS[i] << endl;
    }
}

void showGeneralInfo() {
    cout << "\n--- GENERAL INFORMATION ---\n";
    cout << "Location: Lebuh Ayer Keroh, 75450 Melaka.\n";
    cout << "Operating Hours: 9:00 AM - 6:00 PM (Daily)\n";
    cout << "Contact: +606-232 2350\n";
    cout << "About: Established in 1987, the largest crocodile farm in Malaysia.\n";
}

void showTicketPrice() {
    // Formatting: Manually aligning columns for a table-like appearance
    cout << "\n----------------------------------------------------\n";
    cout << " CATEGORY                   MALAYSIAN      TOURIST  \n";
    cout << "----------------------------------------------------\n";
    cout << " KID (0-12)                 RM 15.00       RM 30.00 \n";
    cout << " YOUNG ADULT (13-25)        RM 25.00       RM 40.00 \n";
    cout << " ADULT (26-60)              RM 35.00       RM 60.00 \n";
    cout << " VETERAN (60+)              RM 25.00       RM 35.00 \n";
    cout << "----------------------------------------------------\n";
    cout << " * Students get 20% Discount\n";
    cout << " * Persons with Disabilities (OKU) get 40% Discount\n";
    cout << "\nNOTE: For online bookings, please wait 24 hours before entry.\n";
}

// Feature: Feedback System (Reading and Writing Files)
void collectRating() {
    string feedback;
    char user;

    // TECHNICAL NOTE: We must clear the buffer here.
    // Why? If we came from the menu 'cin >> choice', a newline is stuck in the buffer.
    // 'getline' would see that newline and skip the first input if we don't ignore it.
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    do {
        cout << "\n--- OUR FEEDBACK SYSTEM ---\n";

        // 1. READ MODE: Display previous feedback
        ifstream readFile("feedback.txt");

        // Check if file is missing (!readFile) or empty (peek == EOF)
        if (!readFile.is_open() || readFile.peek() == EOF) {
            cout << "[Log]: No previous feedback found.\n";
        }
        else {
            cout << "--- Previous Feedback ---\n";
            string line;
            while (getline(readFile, line)) {
                cout << " > " << line << endl;
            }
        }
        readFile.close(); // Always close files after usage to free memory

        // 2. GET INPUT
        cout << "\nEnter Your Feedback: ";
        getline(cin, feedback);

        // 3. WRITE MODE: Append new feedback
        // ios::app ensures we add to the end of the file instead of overwriting existing data.
        ofstream writeFile("feedback.txt", ios::app);

        if (writeFile.is_open()) {
            writeFile << feedback << endl;
            writeFile.close();
            cout << "YOUR FEEDBACK HAS BEEN SAVED.\n";
        }
        else {
            cout << "Error: Unable to save feedback to file.\n";
        }

        cout << "\nDo you want to submit another feedback? (Y/N): ";
        cin >> user;

        // Clear buffer again so the next loop's 'getline' doesn't fail
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (user == 'N' || user == 'n') break;

    } while (true);
}

// Feature: Ticket Calculation Logic
void purchaseTicket() {
    string name;
    int age, nationalityOption;
    char isStudentInput, isDisabilities;
    bool isStudent = false;
    bool isLocal = true;
    bool isOKU = false;

    // Clear buffer entering the function for clean string input
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    // --- SECTION 1: USER INPUTS ---
    cout << "\n--- TICKET COUNTER ---\n";
    cout << "Enter Visitor Name: ";
    getline(cin, name); // Using getline allows names with spaces (e.g., "Ali Baba")

    cout << "Enter Age: ";
    cin >> age;

    cout << "Nationality (1 = Local / 2 = International): ";
    cin >> nationalityOption;
    if (nationalityOption == 2) isLocal = false;

    cout << "Are you a student? (Y/N): ";
    cin >> isStudentInput;
    if (isStudentInput == 'Y' || isStudentInput == 'y') isStudent = true;

    cout << "Are you a person with disabilities (PWD) (Y/N): ";
    cin >> isDisabilities;
    if (isDisabilities == 'Y' || isDisabilities == 'y') isOKU = true;

    // --- SECTION 2: PRICING LOGIC ---
    string category;
    double price = 0.0;

    // Determine category and base price
    // Note: We use the Ternary Operator (condition ? val_if_true : val_if_false) for concise pricing
    if (age >= 0 && age <= 12) {
        category = "Kid";
        price = (isLocal) ? 15.00 : 30.00;
    }
    else if (age >= 13 && age <= 25) {
        category = "Young Adult";
        price = (isLocal) ? 25.00 : 40.00;
    }
    else if (age >= 26 && age <= 59) {
        category = "Adult";
        price = (isLocal) ? 35.00 : 60.00;
    }
    else if (age >= 60) {
        category = "Veteran";
        price = (isLocal) ? 25.00 : 35.00;4;
    }
    else {
        cout << "\n[Error]: Invalid Age Entered. Transaction Cancelled.\n";
        return; // Exit function immediately on error
    }

    // --- SECTION 3: DISCOUNT CALCULATION ---
    double discountAmount = 0.0;

    // Stackable Logic: If a user is both Student and OKU, they get combined savings.
    if (isStudent) discountAmount += (price * DISC_RATE);
    if (isOKU)     discountAmount += (price * OKU_RATE);

    double finalPrice = price - discountAmount;
    if (finalPrice < 0) finalPrice = 0; // Safety check

    // --- SECTION 4: RECEIPT GENERATION ---
    cout << "\n----------------------------------------\n";
    cout << "             TICKET RECEIPT             \n";
    cout << "----------------------------------------\n";
    cout << "Visitor:     " << name << endl;
    cout << "Category:    " << category << " (" << age << " y/o)" << endl;
    cout << "Nationality: " << (isLocal ? "Local (MyKad)" : "International") << endl;
    // Concise status display
    cout << "Status:      " << (isStudent ? "Student " : "") << (isOKU ? "PWD" : "") << endl;

    // Set numeric formatting to 2 decimal places for currency
    cout << fixed << setprecision(2);
    cout << "Base Price:  RM " << price << endl;
    cout << "Discount:   -RM " << discountAmount << endl;
    cout << "----------------------------------------\n";
    cout << "TOTAL:       RM " << finalPrice << endl;
    cout << "----------------------------------------\n";
}

void clearScreen() {
    // Prints newlines to visually clear the terminal
    for (int i = 0; i < 5; i++) cout << "\n";
}