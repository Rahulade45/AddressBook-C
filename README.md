# Address Book in C

A modular, menu-driven Address Book CLI application built in C featuring persistent CSV storage, strict input validation, and zero-leak static memory management.

## Features

- **Add Contact:** Stores name, 10-digit phone number, and email address with real-time format and duplicate-phone validation.
- **Search Contact:** Case-insensitive partial substring matching across contact names, phone numbers, and email addresses.
- **Edit Contact:** Search by name or phone and update individual fields without triggering false duplicate-phone conflicts.
- **Delete Contact:** Confirmation-prompted deletion with contiguous array shifting (`O(n)`) to keep records gap-free.
- **List All Contacts:** Displays saved contacts in an aligned tabular layout with serial numbering and capacity tracking (`count / 100`).
- **CSV Persistence:** Automatically loads contacts from `data/contacts.csv` at startup and writes updates back on exit.

## Technologies Used

- **Language:** C (C99/C11 standard, compiled with `-Wall -Werror`)
- **Core Concepts:** Structures (`struct Contact`), Pointers & Pass-by-Reference (`int *count`), Fixed-Size Static Arrays, String Manipulation (`fgets`, `strtok`, `strcasecmp`), and File Handling (`fopen`, `fprintf`, `fgets`)
- **Build & Version Control:** GNU Make (`Makefile`), GCC, Git & GitHub

## Project Structure

```text
address_book/
├── include/
│   ├── contact.h         # Contact struct definition and constants
│   ├── file_handler.h    # CSV load/save declarations
│   ├── operations.h      # CRUD operation declarations
│   └── validation.h      # Input & duplicate validation declarations
├── src/
│   ├── main.c            # Menu controller and entry point
│   ├── operations.c      # Add, search, edit, delete, and list logic
│   ├── file_handler.c    # CSV parsing and persistence
│   └── validation.c      # Name, phone, email, and duplicate checks
├── data/
│   └── contacts.csv      # Persistent contact storage
├── screenshots/          # Application demo screenshots
├── Makefile              # Automated build script
└── .gitignore
