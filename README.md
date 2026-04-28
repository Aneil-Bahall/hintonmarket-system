# HintonMarket System

## Description
HintonMarket is a C++ application built with Qt and SQLite for managing vendor bookings, cancellations, and waitlists for a local market system.

The system supports both vendor and market operator functionality, with persistent data storage and object-oriented design.

---

## Tech Stack
- C++
- Qt (GUI)
- SQLite

---

## Features

### Vendor Functionality
- Log in as a vendor
- Browse available market dates
- View remaining stall availability (Food / Artisan)
- Book and cancel market stalls
- Join and leave waitlists
- Receive notifications within the dashboard

### Market Operator Functionality
- Book stalls on behalf of vendors
- Cancel vendor bookings
- Remove vendors from waitlists
- Manage bookings across multiple market dates

---

## System Design
- Object-oriented architecture with separation of concerns
- SQLite database integrated with in-memory objects
- Object-relational mapping for data consistency
- FIFO-based waitlist system for fair vendor allocation

---

## Database
- Pre-populated SQLite database (`hintonMarket.sqlite3`)
- Includes:
  - 4 market weeks
  - Vendor and operator accounts
  - Booking and waitlist structures

---

## How to Run
1. Open the project in Qt Creator
2. Load `hintonmarket.pro`
3. Build the project
4. Run the application

---

## Notes
Developed as part of a team-based software engineering project, focusing on system design, database integration, and feature implementation.
