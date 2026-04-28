# COMP 3004 Group 57 - HintonMarket Deliverable 2

# Team Members
- Happiness Edet - 101241353
- Malikah Bain - 101240163
- Aneil Bahall - 101273715

# Deliverable 2 Summary
This project extends our Deliverable 1 HintonMarket prototype with:
- SQLite persistence
- vendor functionality backed by SQLite and in-memory objects
- market operator functionality for managing vendor bookings and waitlists

All application data is stored in both SQLite and in-memory objects. When the application starts, data is loaded from hintonMarket.sqlite3 into objects in memory.

- Default Usernames
# Food Vendors
- food_vendor_1
- food_vendor_2
- food_vendor_3
- food_vendor_4

# Artisan Vendors
- artisan_vendor_1
- artisan_vendor_2
- artisan_vendor_3
- artisan_vendor_4

# Other Users
- market_operator
- system_admin

- What Is Implemented
# Vendor Features
- log in as a vendor
- browse all 4 market dates
- see remaining food/artisan stall availability
- see current vendor status for each date
- book a stall
- cancel a booking
- join a waitlist when the selected date is full for that vendor category
- cancel a waitlist entry
- see notifications in the vendor dashboard

# Market Operator Features
After logging in as market_operator the operator can:
- book a stall for a selected vendor on a selected market date
- cancel an active booking on behalf of a selected vendor
- remove a selected vendor from the waitlist for a selected market date

These changes are persisted to the database and are reflected when the vendor logs back in.

# Database Notes
- Database file included: hintonMarket.sqlite3
- The database is pre-populated with:
  - 4 market weeks
  - 10 users total
  - empty bookings/waitlists/notifications tables ready for testing
- The .pro file includes QT += sql
- The .pro file also includes an automatic copy rule that copies hintonMarket.sqlite3 into the build directory on first build

# Build and Run Instructions
1. Extract the zip file.
2. Open Qt Creator.
3. Open hintonmarket.pro.
4. Let Qt Creator configure the project using the default desktop kit available on the VM.
5. Build the project.
6. Run the project.


# Main Files
- hintonmarket.pro
- hintonMarket.sqlite3
- src/control/DatabaseManager.*
- src/control/SystemController.h
- src/control/LoginController.h
- src/boundary/StartupWindow.*`
- src/boundary/VendorDashboardWindow.*
- src/boundary/BrowseDatesWindow.*
- src/boundary/OperatorDashboardWindow.*
- src/boundary/UserTypeWindow.*
