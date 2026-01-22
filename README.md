✈️ Project X – Advanced Flight Booking System (C++)
Project X is a fully interactive Flight Booking System built in C++, designed to simulate the core operations of airline reservation platforms.
It allows users to book flights, choose seats, add meals, make hotel reservations, rent cars, and generate an official flight ticket — all from a single, streamlined console application.

🚀 Features Overview
🔹 1. Passenger Data Management

Full name, contact number, and optional medical information.
Support for one-way and round-trip tickets.
Validated date input for departure and return flights.


🔹 2. Built‑in Databases
The program includes predefined datasets for:

10 international destinations with base fares.
6 flight time slots per cabin class.
10 meal options (name, ingredients, price).
5 hotels with 5 room categories each.
5 car models with per‑day rental prices.


🔹 3. Flight Booking System

Select origin and destination.
Choose travel dates.
Cabin selection: VIP, Business, or Economy.
Automatic price calculation with:

Child discount (50%)
Infant discount (90%)
Cabin fare multipliers




🔹 4. Seat Selection System

Interactive seat map (10 seats total).
Real‑time reservation blocks taken seats.
Passengers can choose seats equal to adults + children.


🔹 5. Meal Booking

Displays a detailed menu of 10 meals.
User can select meal type and quantity.
Automatically added to the total fare.


🔹 6. Payment Verification

VISA number validation (9 digits).
CVV validation (3 digits).


🔹 7. Ticket Generation
The system automatically creates a text file:
Ticket_<CustomerName>.txt

Containing:

Passenger information
Flight details
Selected seats
Chosen meals
Total ticket cost


🔹 8. Admin Database Logging
All bookings are stored in:
All_Bookings_Database.txt

Includes: customer info, routes, flight times, meals, payment details, and total payment.

🔹 9. Extra Services
After flight confirmation, the user can optionally:

🏨 Book a hotel (cost calculated by nights).
🚗 Rent a car (cost calculated per day).


🛠️ Technologies Used

Standard C++ libraries:
iostream, string, vector, fstream, iomanip, cctype
Struct-based modular design
Text file handling (database + ticket generation)
Input validation and error handling



/ProjectX
│── main.cpp
│── README.md
│── All_Bookings_Database.txt   (generated automatically)
│── Ticket_<Name>.txt           (generated per booking)
