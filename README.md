✈️ Project 703 – Flight Booking System (C++ Console App)
A fully interactive console-based flight booking system written in C++.
It supports one-way / round-trip, cabin classes, seat selection, meal booking, pricing rules for adults/children/infants, ticket generation, admin logging, and optional hotel and car rental flows.

Prices are in EGP (configurable in code).


🔍 Features


Flight Booking Flow

One-way / Round-trip.
Origin & Destination selection from predefined countries.
Date input (departure & return).
Cabin class per segment (VIP / Business / Economy).
Time-slot selection per cabin.



Passengers & Pricing

Adults / Children / Infants.
Pricing multipliers by cabin.
Child factor 50%, infant factor 10%.
Total price auto-calculated across segments & options.



Seat Selection

Interactive map of 10 seats (A1..E2).
Prevents double-booking within the same run.



Meals

10 predefined meals with ingredients & prices.
User selects meal type & quantity; added to the total.



Health Notes

Optional medical condition note stored on ticket and in admin log.



Payment (Demo)

VISA (9 digits) + CVV (3 digits) validation (format only).
⚠️ For demo only. Do NOT use real payment data.



Outputs

Generates a personalized ticket file: Ticket_<CustomerName>.txt
Appends an admin log entry: All_Bookings_Database.txt



Optional Add-ons

Hotel booking: 5 hotels × 5 room tiers × nights.
Car rental: 5 car models × days.




🧱 Tech Stack

Language: C++17
Stdlib only: <iostream>, <iomanip>, <string>, <cctype>, <fstream>, <vector>
Build: Any g++ / Clang on Linux, macOS, Windows (MinGW)


📦 Project Structure (suggested)
.
├─ src/
│  └─ main.cpp          # Your provided code
├─ build/               # Compiled binaries (optional)
├─ data/                # Generated output files
│  ├─ Ticket_<Name>.txt
│  └─ All_Bookings_Database.txt
└─ README.md


The program currently writes outputs in the working directory.
You can change paths in generateTicketFile() and logAllDataToDatabase().


⚙️ Build & Run
Linux / macOS
g++ -std=c++17 -O2 -o project_x src/main.cpp
./project_x
Windows (MinGW)
g++ -std=c++17 -O2 -o project_x.exe src\main.cpp
project_x.exe
If your file is directly main.cpp in root:
g++ -std=c++17 -O2 -o project_x main.cpp
./project_x

🧭 Quick Walkthrough (What the app asks)

Welcome + important travel instructions are displayed.
Enter Full Name & Contact.
Medical Condition? (optional free text).
Trip Type: One-way or Round-trip.
Select Origin & Destination (1–10).
Enter Dates (yyyy / mm / dd).
Select Passengers: adults/children/infants.
Outbound: Choose cabin and time slot.
Return (if round-trip): Choose cabin and time slot.
Seat Selection: pick from available (A1..E2).
Meals: (optional) pick type + quantity.
Payment (Demo): VISA 9 digits & CVV 3 digits.
Confirm Booking: Generates ticket & logs entry.
Optional: Hotel booking + Car rental flows.


💰 Pricing Model
Base prices are per destination in COUNTRIES[].

Cabin multipliers:

CabinMultiplierVIP Class2.2Business Class1.6Economy Class1.0
Passenger factors:

Adult: 100% of base
Child: 50% of base
Infant: 10% of base

Outbound & Return segments are calculated separately and summed.

🗂️ Data You Can Customize
Located in the code near the top:


Countries & Base Prices
const Country COUNTRIES[10] = {
    {"Canada","CA",22000}, {"USA","US",20000}, {"Mexico","MX",18500},
    {"Cairo","CAI",2500}, {"Saudi Arabia","SA",6000}, {"Austria","AT",12000},
    {"Kuwait","KW",5000}, {"Qatar","QA",4500}, {"Oman","OM",5500}, {"Germany","DE",13000}
};
Cabin Multipliers / Factors
const double CABIN_MULTIPLIER[4] = {0.0, 2.2, 1.6, 1.0}; // index 1..3 used
const double CHILD_FACTOR = 0.50;
const double INFANT_FACTOR = 0.10;
Time Slots per Cabin
const FlightOption FLIGHTS[4][6] = {
    {}, // index 0 unused
    /* VIP */      { {"06:00 AM","10:00 AM"}, ... },
    /* Business */ { {"05:15 AM","09:10 AM"}, ... },
    /* Economy */  { {"04:50 AM","08:30 AM"}, ... }
};
Meal Menu (10 items)
const Meal MEAL_MENU[10] = {
    {"Grilled Chicken","Chicken, Rice, Veggies",150},
    {"Beef Steak","Beef, Mashed Potato, Sauce",250},
    ...
};
Hotels & Rooms
const Hotel HOTELS[5] = {
  {"Hilton",{1000,1200,1500,2000,2500}}, ...
};
Cars
const Car CARS[5] = {
  {"Toyota Camry",500}, {"Mercedes C-Class",1500}, ...
};
📄 Output Files


Ticket_<CustomerName>.txt
Contains: passenger info, contact, health notes (if any), route, cabin, date/time, seats, meal selection, total price.


All_Bookings_Database.txt (append-only)
Admin log: name, contact, medical condition, route, outbound slot, meal summary, total paid, visa number.



⚠️ Security Note: Payment data is written in clear text (demo only).
For any real use:

Never store PAN/CVV (PCI DSS).
Mask numbers (e.g., **** **** *123), or tokenize.
Encrypt logs at rest; restrict access.



🧪 Sample Run (snippet)
=== Welcome to Project X Flight System ===

=== IMPORTANT TRAVEL INSTRUCTIONS===
1. Pets are strictly not allowed onboard.
2. Flammable materials and sharp objects are prohibited.
3. Maximum baggage weight is 23kg per passenger.
4. Smoking is strictly prohibited inside the aircraft.

Enter Full Name: Mohamed Ali
Enter Contact: +201234567890
Do you have any medical conditions? (1: Yes, 2: No): 2

Trip Type (1: One-Way, 2: Round Trip): 1
1) Canada
2) USA
...
10) Germany
Select Origin (1-10): 4
Select Destination (1-10): 10

Departure Year: 2026
Month: 5
Day: 12

Number of Adults: 2
Number of Children: 1
Number of Infants: 0

--- Outbound Flight ---
Select Cabin (1: VIP, 2: Business, 3: Economy): 3
1) Dep: 04:50 AM | Arr: 08:30 AM
...
Select Time Slot (1-6): 2

--- SEAT SELECTION (3 seats required) ---
Available Seats Map:
[A1] [A2]
[B1] [B2]
...
Select Seat for Passenger 1 (1-10):
...


🧩 Code Architecture (high-level)

Core Structs

Country, FlightOption, PassengerCounts, Hotel, Car, Meal, Booking.


Key Helpers

isAllDigits, readIntInRange, readFixedDigits, calculateSegmentPrice.


Flows

handleSeatSelection(Booking&)
generateTicketFile(const Booking&)
logAllDataToDatabase(const Booking&)

Main
Orchestrates CLI prompts → calculations → outputs → optional add-ons.
⚠️ Limitations & Known Issues

Date validation is range-based only (no month/day consistency).
Seats persist only within the current run; no global persistence or per-flight inventory.
Payment: format validation only; no real processing; PII stored in plain text.
Input: expects clean numeric input where prompted; non-numeric handled via re-prompting.
File names: Ticket_<CustomerName>.txt uses the entered name; special characters may break on some OSes.


🗺️ Roadmap (Nice-to-have Enhancements)

Persist seats & inventory per flight (e.g., JSON/SQLite).
Real calendar/date validation & time-zone awareness.
Separate outbound vs return seat selection.
Masking & encryption for sensitive data; remove CVV entirely.
Config files for countries, prices, meals, hotels, cars.
Cleaner modularization (split into headers/translation units).
Unit tests for pricing & input validation.
i18n (Arabic/English prompts from resource file).
Export tickets as PDF and email (instead of .txt).


🤝 Contributing
PRs are welcome. Please:

Open an issue describing the change.
Follow the existing code style.
Keep the CLI experience simple and consistent.


📜 License
Choose a license (e.g., MIT, Apache-2.0).
If unspecified, the default is All rights reserved.


  
