# CineBook (C++ Console Cinema Booking System)

CineBook is a terminal-based movie ticket booking application written in C++17. It supports both **customer** features (accounts, seat selection with undo, checkout, and receipts) and **admin** features (movie management, auditorium seat resets, user list, and booking/revenue reports), storing persistent data in CSV files.

---

## Project Structure & File Paths

```text
CINEBOOK-/
├── main.cpp                          # Entry point & interactive menus (Main, User Account, Admin Panel)
├── Makefile                          # Build, run, and clean automation
├── .gitignore
├── README.md
│
├── include/
│   ├── user/
│   │   ├── Auditorium.h              # 5x10 seat grid (Rows A-E, Columns 1-10)
│   │   ├── BookingCSV.h              # Saves completed bookings to data/bookings.csv
│   │   ├── Movie.h                   # Singly linked list for movies (saved to data/movies.csv)
│   │   ├── SeatStack.h               # Stack structure for undoing booked seats
│   │   ├── Ticket.h                  # Prints ticket receipts & formats history entries
│   │   └── UserAccount.h             # User registration (18+), login, profile & history (data/users.csv)
│   │
│   └── admin/
│       ├── Admin.h                   # Admin login (data/admins.csv), movie CRUD, seat reset, user list
│       └── BookingReport.h           # Reads data/bookings.csv for reports, ID search & revenue totals
│
├── src/
│   ├── userSrc/
│   │   ├── Auditorium.cpp
│   │   ├── BookingCSV.cpp
│   │   ├── Movie.cpp
│   │   ├── SeatStack.cpp
│   │   ├── Ticket.cpp
│   │   └── UserAccount.cpp
│   │
│   └── adminSrc/
│       ├── Admin.cpp
│       └── BookingReport.cpp
│
└── data/                             # Auto-created on startup to store CSV data separately
    ├── users.csv                     # Customer accounts & booking history
    ├── bookings.csv                  # Completed ticket bookings
    ├── admins.csv                    # Admin accounts (auto-seeded with admin / admin123)
    └── movies.csv                    # Movies managed by Admin
```

### Data Files (`data/`)
User data and admin data are stored in separate CSV files inside `data/` and created automatically when the program starts:
- `data/users.csv` — customer accounts and booking history.
- `data/bookings.csv` — completed bookings (`BookID, Name, Email, Phone, Age, Movie, ShowTime, Seats, Payment, PaymentDate`), written during checkout and read by Admin reports.
- `data/admins.csv` — admin usernames and passwords (auto-created with default `admin,admin123`).
- `data/movies.csv` — movie catalog (`Title, Price, Duration`) managed by Admin and reloaded on every startup.

---

## Requirements

- **C++ Compiler:** `g++` supporting C++17 (e.g., MinGW / w64devkit on Windows)
- **Build Tool:** `make` (optional; you can also compile directly with `g++`)

---

## Build & Run Instructions

Open a terminal in the project root (`D:\CineBookC++\CINEBOOK-`).

### Option 1: Using `make` (Recommended)

```bash
# Build cinebook.exe
make

# Build and run immediately
make run

# Remove compiled executable and object files
make clean
```

After building, you can also run the program directly:

```powershell
.\cinebook.exe
```

### Option 2: Compiling Manually with `g++`

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude -Iinclude/user -Iinclude/admin main.cpp src/userSrc/Movie.cpp src/userSrc/Auditorium.cpp src/userSrc/SeatStack.cpp src/userSrc/Ticket.cpp src/userSrc/UserAccount.cpp src/userSrc/BookingCSV.cpp src/adminSrc/Admin.cpp src/adminSrc/BookingReport.cpp -o cinebook.exe
```

Then run:

```powershell
.\cinebook.exe
```

---

## How to Use

### Default Admin Credentials
- **Username:** `admin`
- **Password:** `admin123`

*(Stored in `data/admins.csv`; auto-created on first run. You can add more admins or change passwords from the Admin Panel.)*

### Quick Start Walkthrough
1. **Add Movies (Admin):**
   - Select `6. Admin Panel` from the main menu and log in with `admin` / `admin123`.
   - Choose `2. Add a New Movie` to add titles, ticket prices, and durations (saved automatically to `data/movies.csv`).
   - Choose `13. Logout & Back to Main Menu` when finished.
2. **Book Seats (Customer):**
   - Select `2. Show All Movies` to see available movies.
   - Select `3. Book a Seat` and enter a row (`A`–`E`) and column (`1`–`10`).
   - Use `4. Undo the Last Seat` if you want to cancel your most recently booked seat.
3. **Checkout & Receipt:**
   - Select `5. Checkout & Ticket`.
   - Log in or register an account (must be **18+** with a valid email) if not already signed in.
   - Pick a movie, choose a showtime, and confirm payment (`Y`) to print your ticket and save the booking to `bookings.csv`.
4. **View Reports & Manage Seats (Admin):**
   - Return to `6. Admin Panel` to edit/delete movies, view seat occupancy, reset all seats for a new showtime, view all registered users, list all bookings, search by Booking ID (e.g., `ID1001`), or view total sales revenue.

---

## Menu Overview

### Main Menu
1. User Account (Register, Login, View Profile & History, Logout)
2. Show All Movies
3. Book a Seat
4. Undo the Last Seat
5. Checkout & Ticket
6. Admin Panel
7. Exit

### Admin Panel
1. Show All Movies
2. Add a New Movie
3. Edit a Movie
4. Delete a Movie
5. Seat Map & Summary
6. Reset All Seats
7. View All Users
8. View All Bookings
9. Search Booking by ID
10. Sales Summary
11. Add New Admin
12. Change Admin Password
13. Logout & Back to Main Menu
