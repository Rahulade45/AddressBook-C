# Address Book Management System in C

A modular, menu-driven Address Book CLI application developed using C. It provides efficient contact management with CSV-based persistent storage, strict input validation, duplicate detection, and static memory allocation.

## 🚀 Features
- **Add Contact:** Store contact names, 10-digit phone numbers, and email addresses with real-time validation and duplicate-phone detection.
- **Search Contact:** Perform case-insensitive partial searches across names, phone numbers, and email addresses.
- **Edit Contact:** Search contacts by name or phone number and update individual fields without false duplicate-phone conflicts.
- **Delete Contact:** Delete contacts with confirmation and maintain a gap-free array using contiguous shifting.
- **List All Contacts:** Display contacts in an aligned tabular format with serial numbers and capacity tracking (`current contacts / 100`).
- **CSV Persistence:** Automatically load contacts from `data/contacts.csv` at startup and save changes for future use.

## 🛠️ Technologies Used

| Category | Technologies |
| :--- | :--- |
| **Programming Language** | C (C99/C11) |
| **Compiler** | GCC (`-Wall -Werror`) |
| **Build Tool** | GNU Make |
| **Version Control** | Git & GitHub |
| **Storage** | CSV File Handling |
| **Memory Management** | Fixed-size Static Arrays |

### Core C Concepts
- Structures (`struct Contact`)
- Pointers and Pass-by-Reference (`int *count`)
- Modular Programming
- String Manipulation (`fgets`, `strtok`, `strcasecmp`)
- File Handling (`fopen`, `fprintf`, `fgets`)
- Input Validation and Error Handling
- Array Manipulation and Searching

## 📂 Project Structure

```text
AddressBook-C/
│
├── include/
│   ├── contact.h
│   ├── file_handler.h
│   ├── operations.h
│   └── validation.h
│
├── src/
│   ├── main.c
│   ├── operations.c
│   ├── file_handler.c
│   └── validation.c
│
├── data/
│   └── contacts.csv
│
├── screenshots/
│
├── Makefile
├── .gitignore
└── README.md
