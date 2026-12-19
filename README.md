 # Address Book Management System in C

## 📌 Project Overview

The **Address Book Management System** is a menu-driven application developed using the C programming language. It allows users to manage contact information efficiently through a command-line interface.

The application supports creating, searching, editing, deleting, and displaying contacts. It also uses file handling to store contact details permanently in a text file, so that previously saved contacts can be loaded when the application starts again.

## ✨ Features

- **Create Contact:** Add a new contact with name, phone number, and email address.
- **Search Contact:** Search contacts using name, phone number, or email address.
- **Edit Contact:** Update an existing contact's name, phone number, email, or all details.
- **Delete Contact:** Remove an existing contact from the address book.
- **List Contacts:** Display all stored contacts in a formatted table.
- **Duplicate Validation:** Prevent duplicate names, phone numbers, and email addresses.
- **Input Validation:** Validate names, phone numbers, and email addresses.
- **File Handling:** Save contacts in `contacts.txt` and load them automatically when the application starts.
- **Maximum Capacity:** Supports storing up to 100 contacts.

## 🛠️ Technologies Used

- **Programming Language:** C
- **Concepts Used:**
  - Structures
  - Arrays
  - Functions
  - Pointers
  - String Handling
  - File Handling
  - Input Validation
  - Conditional Statements
  - Loops

## 📂 Project Structure

```text
AddressBook_Project/
│
├── main.c
├── contact.c
├── contact.h
├── contacts.txt
└── README.md
```

### File Description

| File | Description |
|---|---|
| `main.c` | Contains the main menu and controls program execution. |
| `contact.c` | Implements contact creation, searching, editing, deletion, listing, and validation functions. |
| `contact.h` | Contains structure definitions, header files, macros, and function declarations. |
| `contacts.txt` | Stores contact information permanently. |
| `README.md` | Project documentation. |

## ⚙️ Functional Modules

### 1. Create Contact
- Accepts name, phone number, and email address.
- Checks for duplicate entries.
- Validates the entered information.
- Allows a maximum of three attempts for each field.

### 2. Search Contact
Contacts can be searched using:
- Name
- Phone Number
- Email Address

The search functionality supports partial matching.

### 3. Edit Contact
Allows users to modify:
- Name
- Phone Number
- Email Address
- All contact details

### 4. Delete Contact
- Searches for a contact using the name.
- Removes the matching contact.
- Updates the contact count.

### 5. List Contacts
Displays all available contacts in a structured table containing:
- Serial Number
- Name
- Phone Number
- Email Address

### 6. File Handling
- Reads existing contact details from `contacts.txt` during initialization.
- Saves updated contact details into `contacts.txt` when the user exits the application.

## ✅ Input Validation

The application implements the following validation rules:

| Field | Validation |
|---|---|
| Name | Only alphabets and spaces are allowed. |
| Phone Number | Must contain exactly 10 digits. |
| Email Address | Must contain exactly one `@` symbol and end with `.com`. |
| Duplicate Entries | Duplicate names, phone numbers, and email addresses are not allowed. |

## 🚀 How to Compile and Run

### Step 1: Clone the Repository

```bash
git clone https://github.com/kiranagivenkatesh/AddressBook_Project.git
```

### Step 2: Navigate to the Project Directory

```bash
cd AddressBook_Project
```

### Step 3: Compile the Program

Using GCC:

```bash
gcc main.c contact.c -o addressbook
      or
gcc *.c
```

### Step 4: Run the Application

**Linux / Ubuntu / Git Bash:**

```bash
./addressbook
```

**Windows:**

```bash
addressbook.exe
```

## 🖥️ Main Menu

When the application starts, the following menu is displayed:

```text
Address Book Menu:

1. Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contacts
6. Exit

Enter your choice:
```

Select the required option to perform the corresponding operation.

## 🎯 Learning Outcomes

Through this project, I gained practical experience in:

- Implementing real-world applications using C.
- Working with structures and arrays.
- Developing modular programs using functions.
- Managing strings and character arrays.
- Implementing file operations using `fopen()`, `fscanf()`, and `fprintf()`.
- Applying input validation and duplicate checking.
- Understanding CRUD operations (Create, Read, Update, Delete).

## 👨‍💻 Author

**Venkatesh S Kiranagi**

Electronics and Communication Engineering (ECE)

GitHub: [kiranagivenkatesh](https://github.com/kiranagivenkatesh)
