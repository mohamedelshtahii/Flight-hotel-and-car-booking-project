#include <iostream>
#include <iomanip>
#include <string>
#include <cctype>
#include <fstream>
#include <vector>

using namespace std;

// ============================================================================
// الثوابت وهياكل البيانات
// ============================================================================

struct Country {
    string name;
    string code;
    double basePrice;
};

struct FlightOption {
    string dep; 
    string arr; 
};

struct PassengerCounts {
    int adults = 0;
    int children = 0;
    int infants = 0;
};

struct Hotel {
    string name;
    double roomPrices[5]; 
};

struct Car {
    string model;
    double pricePerDay;
};

// هيكل بيانات الوجبات الجديد
struct Meal {
    string name;
    string ingredients;
    double price;
};

struct Booking {
    string customerName;
    string contact;
    string medicalCondition; // إضافة الحالة الصحية
    bool roundTrip;
    int fromIndex;
    int toIndex;
    int dDay, dMonth, dYear;
    int rDay, rMonth, rYear;
    PassengerCounts pax;
    int cabinOutbound;
    int cabinReturn;
    int outboundTimeIndex;
    int returnTimeIndex;
    double totalPrice;
    string visaNumber;
    vector<string> selectedSeats; 
    string selectedMealName; // اسم الوجبة المختارة
    int mealCount = 0;       // عدد الوجبات
};

// بيانات الفنادق والسيارات
const Hotel HOTELS[5] = {
    {"Hilton", {1000, 1200, 1500, 2000, 2500}},
    {"Sheraton", {900, 1100, 1400, 1800, 2200}},
    {"Marriott", {1100, 1300, 1600, 2100, 2600}},
    {"Four Seasons", {2000, 2500, 3000, 4000, 5000}},
    {"InterContinental", {1500, 1800, 2200, 2800, 3500}}
};

const Car CARS[5] = {
    {"Toyota Camry", 500},
    {"Mercedes C-Class", 1500},
    {"Hyundai Elantra", 400},
    {"BMW X5", 2000},
    {"Kia Sportage", 600}
};

const Country COUNTRIES[10] = {
    {"Canada", "CA", 22000}, {"USA", "US", 20000}, {"Mexico", "MX", 18500},
    {"Cairo", "CAI", 2500}, {"Saudi Arabia", "SA", 6000}, {"Austria", "AT", 12000},
    {"Kuwait", "KW", 5000}, {"Qatar", "QA", 4500}, {"Oman", "OM", 5500}, {"Germany", "DE", 13000}
};

// بيانات الوجبات الـ 10 الجديدة
const Meal MEAL_MENU[10] = {
    {"Grilled Chicken", "Chicken, Rice, Veggies", 150},
    {"Beef Steak", "Beef, Mashed Potato, Sauce", 250},
    {"Pasta Alfredo", "Pasta, White Sauce, Cheese", 120},
    {"Fish & Chips", "Fried Fish, Potato, Tartar", 180},
    {"Veggie Burger", "Soy Bean, Lettuce, Tomato", 100},
    {"Sea Food Mix", "Shrimp, Calamari, Rice", 300},
    {"Club Sandwich", "Toast, Eggs, Turkey, Mayo", 90},
    {"Lamb Chops", "Lamb Meat, Herbs, Couscous", 280},
    {"Salmon Salad", "Salmon, Lettuce, Lemon", 200},
    {"Kabab & Kofta", "Meat, Oriental Rice, Salad", 220}
};

const double CABIN_MULTIPLIER[4] = {0.0, 2.2, 1.6, 1.0}; 
const double CHILD_FACTOR = 0.50;
const double INFANT_FACTOR = 0.10;
const string CABIN_NAMES[4] = {"", "VIP Class", "Business Class", "Economy Class"};

const FlightOption FLIGHTS[4][6] = {
    {}, 
    {{"06:00 AM", "10:00 AM"}, {"08:30 AM", "12:15 PM"}, {"11:00 AM", "03:30 PM"}, {"02:00 PM", "06:20 PM"}, {"06:30 PM", "10:10 PM"}, {"10:45 PM", "03:15 AM"}}, 
    {{"05:15 AM", "09:10 AM"}, {"07:00 AM", "10:40 AM"}, {"10:00 AM", "02:30 PM"}, {"01:30 PM", "05:20 PM"}, {"05:00 PM", "08:45 PM"}, {"09:15 PM", "01:50 AM"}}, 
    {{"04:50 AM", "08:30 AM"}, {"06:20 AM", "10:00 AM"}, {"09:35 AM", "01:10 PM"}, {"12:10 PM", "04:00 PM"}, {"04:40 PM", "08:10 PM"}, {"08:55 PM", "01:20 AM"}}   
};

// ============================================================================
// دالات المساعدة
// ============================================================================

bool isAllDigits(const string& s) {
    if (s.empty()) return false;
    for (char c : s) if (!isdigit(c)) return false;
    return true;
}

int readIntInRange(string prompt, int mn, int mx) {
    string input;
    while (true) {
        cout << prompt;
        getline(cin, input);
        if (isAllDigits(input)) {
            int val = stoi(input);
            if (val >= mn && val <= mx) return val;
        }
        cout << ">> Error: Please enter a number between " << mn << " and " << mx << ".\n";
    }
}

string readFixedDigits(string prompt, int length) {
    string input;
    while (true) {
        cout << prompt;
        getline(cin, input);
        if (isAllDigits(input) && input.length() == length) return input;
        cout << ">> Error: Must be exactly " << length << " digits.\n";
    }
}

double calculateSegmentPrice(int destIdx, int cabin, PassengerCounts p) {
    double base = COUNTRIES[destIdx].basePrice * CABIN_MULTIPLIER[cabin];
    return (base * p.adults) + (base * CHILD_FACTOR * p.children) + (base * INFANT_FACTOR * p.infants);
}

// دالة جديدة لحفظ جميع البيانات في سجل الشركة (Admin Log)
void logAllDataToDatabase(const Booking& b) {
    ofstream dbFile("All_Bookings_Database.txt", ios::app); // ios::app للإضافة للملف دون المسح
    if (dbFile.is_open()) {
        dbFile << "--- NEW BOOKING RECORD ---\n";
        dbFile << "Name: " << b.customerName << " | Contact: " << b.contact << "\n";
        dbFile << "Medical Condition: " << b.medicalCondition << "\n";
        dbFile << "Route: " << COUNTRIES[b.fromIndex].name << " to " << COUNTRIES[b.toIndex].name << "\n";
        dbFile << "Outbound: " << b.dDay << "/" << b.dMonth << "/" << b.dYear << " at " << FLIGHTS[b.cabinOutbound][b.outboundTimeIndex].dep << "\n";
        dbFile << "Meal: " << (b.mealCount > 0 ? b.selectedMealName + " (Count: " + to_string(b.mealCount) + ")" : "None") << "\n";
        dbFile << "Total Paid: " << b.totalPrice << " EGP\n";
        dbFile << "Visa Used: " << b.visaNumber << "\n";
        dbFile << "------------------------------------------\n";
        dbFile.close();
    }
}

void handleSeatSelection(Booking &b) {
    string seatNames[10] = {"A1", "A2", "B1", "B2", "C1", "C2", "D1", "D2", "E1", "E2"};
    static bool seatStatus[10] = {false}; 
    int numToSelect = b.pax.adults + b.pax.children; 
    b.selectedSeats.clear(); 
    cout << "\n--- SEAT SELECTION (" << numToSelect << " seats required) ---\n";
    for (int i = 0; i < numToSelect; i++) {
        cout << "\nAvailable Seats Map:\n";
        for (int j = 0; j < 10; j++) {
            if (seatStatus[j]) cout << "[XX] "; 
            else cout << "[" << seatNames[j] << "] ";
            if ((j + 1) % 2 == 0) cout << endl; 
        }
        while (true) {
            int seatIdx = readIntInRange("Select Seat for Passenger " + to_string(i + 1) + " (1-10): ", 1, 10) - 1;
            if (!seatStatus[seatIdx]) {
                seatStatus[seatIdx] = true; 
                b.selectedSeats.push_back(seatNames[seatIdx]);
                break;
            } else {
                cout << ">> Error: Seat already taken!\n";
            }
        }
    }
}

void generateTicketFile(const Booking& b) {
    string fileName = "Ticket_" + b.customerName + ".txt";
    ofstream outFile(fileName);
    if (outFile.is_open()) {
        outFile << "============================================\n";
        outFile << "           OFFICIAL FLIGHT TICKET           \n";
        outFile << "============================================\n";
        outFile << "Passenger: " << b.customerName << "\n";
        outFile << "Contact  : " << b.contact << "\n";
        outFile << "Health Notes: " << b.medicalCondition << "\n"; // تضمين الحالة الصحية
        outFile << "Route    : " << COUNTRIES[b.fromIndex].name << " to " << COUNTRIES[b.toIndex].name << "\n";
        outFile << "Cabin    : " << CABIN_NAMES[b.cabinOutbound] << "\n";
        outFile << "Outbound Date: " << b.dDay << "/" << b.dMonth << "/" << b.dYear << "\n";
        outFile << "Outbound Time: " << FLIGHTS[b.cabinOutbound][b.outboundTimeIndex].dep << "\n";
        if (b.roundTrip) {
            outFile << "Return Date  : " << b.rDay << "/" << b.rMonth << "/" << b.rYear << "\n";
        }
        outFile << "Seats: ";
        for (size_t i = 0; i < b.selectedSeats.size(); i++) 
            outFile << b.selectedSeats[i] << (i == b.selectedSeats.size() - 1 ? "" : ", ");
        
        if(b.mealCount > 0) {
            outFile << "\nMeal Selected: " << b.selectedMealName << " (x" << b.mealCount << ")";
        }

        outFile << "\nTotal Price: " << b.totalPrice << " EGP\n";
        outFile << "============================================\n";
        outFile.close();
        cout << "\n[System] Ticket saved to " << fileName << endl;
    }
}

// ============================================================================
// Main
// ============================================================================

int main() {
    Booking b;
    cout << "=== Welcome to Project X Flight System ===\n";
    cout << "\n=== IMPORTANT TRAVEL INSTRUCTIONS===\n";
    cout << "1. Pets are strictly not allowed onboard. \n";
    cout << "2.Flammable materials and sharp objects are prohibited.\n";
    cout << "3.Maximum baggage weight is 23kg per passenger. \n";
    cout << "4.Smoking is strictly prohibited inside the aircraft.\n";


    cout << "\nEnter Full Name: "; getline(cin, b.customerName);
    cout << "Enter Contact: "; getline(cin, b.contact);

    // إضافة منطق الحالة الصحية
    if (readIntInRange("Do you have any medical conditions? (1: Yes, 2: No): ", 1, 2) == 1) {
        cout << "Please describe your condition: ";
        getline(cin, b.medicalCondition);
    } else {
        b.medicalCondition = "None";
    }

    b.roundTrip = (readIntInRange("\nTrip Type (1: One-Way, 2: Round Trip): ", 1, 2) == 2);
    
    for (int i = 0; i < 10; i++) cout << i + 1 << ") " << COUNTRIES[i].name << endl;
    b.fromIndex = readIntInRange("Select Origin (1-10): ", 1, 10) - 1;
    b.toIndex = readIntInRange("Select Destination (1-10): ", 1, 10) - 1;

    b.dYear = readIntInRange("Departure Year: ", 2025, 2030);
    b.dMonth = readIntInRange("Month: ", 1, 12);
    b.dDay = readIntInRange("Day: ", 1, 31);

    if (b.roundTrip) {
        b.rYear = readIntInRange("Return Year: ", b.dYear, 2030);
        b.rMonth = readIntInRange("Month: ", 1, 12);
        b.rDay = readIntInRange("Day: ", 1, 31);
    }

    b.pax.adults = readIntInRange("Number of Adults: ", 1, 10);
    b.pax.children = readIntInRange("Number of Children: ", 0, 10);
    b.pax.infants = readIntInRange("Number of Infants: ", 0, 10);

    cout << "\n--- Outbound Flight ---\n";
    b.cabinOutbound = readIntInRange("Select Cabin (1: VIP, 2: Business, 3: Economy): ", 1, 3);
    for (int i = 0; i < 6; i++) 
        cout << i + 1 << ") Dep: " << FLIGHTS[b.cabinOutbound][i].dep << " | Arr: " << FLIGHTS[b.cabinOutbound][i].arr << endl;
    b.outboundTimeIndex = readIntInRange("Select Time Slot (1-6): ", 1, 6) - 1;

    if (b.roundTrip) {
        cout << "\n--- Return Flight ---\n";
        b.cabinReturn = readIntInRange("Select Cabin for Return: ", 1, 3);
        for (int i = 0; i < 6; i++) 
            cout << i + 1 << ") Dep: " << FLIGHTS[b.cabinReturn][i].dep << " | Arr: " << FLIGHTS[b.cabinReturn][i].arr << endl;
        b.returnTimeIndex = readIntInRange("Select Time Slot (1-6): ", 1, 6) - 1;
    }

    handleSeatSelection(b);

    b.totalPrice = calculateSegmentPrice(b.toIndex, b.cabinOutbound, b.pax);
    if (b.roundTrip) b.totalPrice += calculateSegmentPrice(b.fromIndex, b.cabinReturn, b.pax);

    // ---------------------------------------------------------
    // إضافة نظام الوجبات قبل الدفع
    // ---------------------------------------------------------
    if (readIntInRange("\nWould you like to book Meals? (1: Yes, 2: No): ", 1, 2) == 1) {
        cout << "\n--- MEAL MENU ---\n";
        cout << left << setw(5) << "#" << setw(20) << "Name" << setw(30) << "Ingredients" << "Price" << endl;
        for (int i = 0; i < 10; i++) {
            cout << left << setw(5) << (i + 1) 
                 << setw(20) << MEAL_MENU[i].name 
                 << setw(30) << MEAL_MENU[i].ingredients 
                 << MEAL_MENU[i].price << " EGP" << endl;
        }
        int mealIdx = readIntInRange("Select Meal Number (1-10): ", 1, 10) - 1;
        int qty = readIntInRange("How many meals of this type? ", 1, 10);
        
        b.selectedMealName = MEAL_MENU[mealIdx].name;
        b.mealCount = qty;
        b.totalPrice += (MEAL_MENU[mealIdx].price * qty);
        cout << ">> Meals added to your booking.\n";
    }

    b.visaNumber = readFixedDigits("\nEnter VISA (9 digits): ", 9);
    readFixedDigits("Enter CVV (3 digits): ", 3);

    // طباعة التذكرة وحفظ سجل الشركة
    if (readIntInRange("\nConfirm Flight Booking? (1: Yes, 2: No): ", 1, 2) == 1) {
        generateTicketFile(b);
        logAllDataToDatabase(b); // حفظ كل البيانات في ملف الشركة
    }

    // [باقي كود الفندق والسيارات كما هو بدون تغيير...]
    if (readIntInRange("\nWould you like to book a Hotel Room? (1: Yes, 2: No): ", 1, 2) == 1) {
        cout << "\n--- Available Hotels ---\n";
        for (int i = 0; i < 5; i++) {
            cout << i + 1 << ") " << HOTELS[i].name << " (Starting from " << HOTELS[i].roomPrices[0] << " EGP)\n";
        }
        int hotelIdx = readIntInRange("Select Hotel (1-5): ", 1, 5) - 1;

        cout << "\nAvailable Rooms in " << HOTELS[hotelIdx].name << ":\n";
        for (int i = 0; i < 5; i++) {
            cout << i + 1 << ") Room #" << (i + 101) << " - Price: " << HOTELS[hotelIdx].roomPrices[i] << " EGP/Night\n";
        }
        int roomIdx = readIntInRange("Select Room (1-5): ", 1, 5) - 1;
        int nights = readIntInRange("How many nights? ", 1, 30);
        
        double hotelCost = HOTELS[hotelIdx].roomPrices[roomIdx] * nights;
        cout << "\nTotal Hotel Cost: " << hotelCost << " EGP\n";

        if (readIntInRange("Confirm Hotel Booking? (1: Yes, 2: No): ", 1, 2) == 1) {
            cout << ">> Hotel Booked Successfully!\n";
        }
    }

    if (readIntInRange("\nWould you like to rent a Car? (1: Yes, 2: No): ", 1, 2) == 1) {
        cout << "\n--- Available Cars ---\n";
        for (int i = 0; i < 5; i++) {
            cout << i + 1 << ") " << CARS[i].model << " - Price: " << CARS[i].pricePerDay << " EGP/Day\n";
        }
        int carIdx = readIntInRange("Select Car (1-5): ", 1, 5) - 1;
        int carDays = readIntInRange("How many days for rental? ", 1, 30);

        double carCost = CARS[carIdx].pricePerDay * carDays;
        cout << "\nTotal Car Rental Cost: " << carCost << " EGP\n";

        if (readIntInRange("Confirm Car Rental? (1: Yes, 2: No): ", 1, 2) == 1) {
            cout << ">> Car Rented Successfully!\n";
        }
    } else {
        cout << "\nThank you for using Project X Flight System. Have a nice trip!\n";
    }

    return 0;
}
