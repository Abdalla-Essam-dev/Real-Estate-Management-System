# Real Estate Management System

A Real Estate Management System written in C++ using linked lists for in-memory data persistence and flat text files for storage. This application supports owner and admin workflows for buying, renting, managing, and reporting over property data.

## Features

### Owner Operations
- **Login / Logout**
- **Browse Properties** with filters for location, property type, and price range
- **Search Owned Properties** by type
- **Buy Property** (only if the property is available)
- **Rent Property** with active rental timeline validation
- **View Transactions** for purchases and rentals

### Admin Operations
- **Login / Logout**
- **Add User** with auto-incrementing ID
- **Manage Properties**
  - Add property
  - Update property details
  - Delete property and cascade delete related sales and rental records
  - View all properties
- **Manage Owners**
  - Update owner details
  - Delete owner and cascade delete related property records
  - View owner list
- **Property Reports**
  - View sales history
  - View rental history
- **Period Statistics**
  - Calculate commission revenue for a date range
  - 30% commission on sales
  - 10% commission on rentals

## Files

- `bodi.cpp`
  - Main application source code.
  - Implements user and property management, sales/rentals, reporting, and persistence.
- `users.txt`
  - Stores user records in comma-separated format.
  - Includes ID, name, password, contact, and user type.
- `properties.txt`
  - Stores property records in comma-separated format.
  - Includes property ID, owner ID, price, location, type, and status.
- `sales.txt`
  - Stores completed sale transactions.
  - Includes sale ID, property ID, buyer ID, sale price, and date.
- `rentals.txt`
  - Stores rental transaction records.
  - Includes rental ID, property ID, tenant name, rent price, duration, and start date.

## Data Structures

This project uses custom linked list implementations for all runtime data:
- `User` nodes represent owners and admins, including login and contact details.
- `Property` nodes represent each real estate asset and its current status.
- `Sales` nodes record completed sales for reporting and commission calculations.
- `Rentals` nodes record rental agreements and active rental timelines.

All data is loaded from the text files at startup into linked lists, and changes are saved back to the files when the application exits or data is updated.

## How to Run

Compile the application with `g++` and run the produced executable.

```bash
g++ bodi.cpp -o re_system
./re_system
```

On Windows, you can run:

```powershell
g++ bodi.cpp -o re_system.exe
./re_system.exe
```

## Notes

- The system uses text-file persistence, so changes are saved to `users.txt`, `properties.txt`, `sales.txt`, and `rentals.txt`.
- The rental conflict check is done using a simple date-based comparison and ensures that new rentals start after the current rental end date.
- Commission statistics are calculated using a 30% sales commission and 10% rental commission within the selected date range.
