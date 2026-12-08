
# Personal Expense Tracker in C

A command-line expense management application built using C.
The application allows users to manage daily expenses, store
financial records persistently and generate spending reports.

## Features

- Add new expenses with automatic ID generation.
- View expenses in a formatted table.
- Search expenses by ID.
- Delete existing expenses.
- Edit expense details.
- Calculate total and average expenditure.
- Generate category-wise spending reports.
- Generate monthly spending reports.
- Persistent data storage using CSV files.
- Date validation with leap year support.
- Basic input validation and error handling.

## Technologies Used

- C Programming (C11)
- GCC Compiler
- CSV File Storage
- Ubuntu / WSL
- Visual Studio Code
- Git and GitHub

## Installation and Usage

### Prerequisites

- GCC compiler
- Linux or Ubuntu (WSL)
- Make (optional)

### Compile the Program

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o tracker -lm
```

### Run the Application

```bash
./tracker
```

Alternatively, compile using:

```bash
make
./tracker
```

## Application Menu

```text
1. Add Expense
2. View Expenses
3. Search Expenses
4. Delete Expenses
5. Total Expenses
6. Category-wise Report
7. Monthly Report
8. Edit Expense
9. Exit
```

## Application Screenshots

### Main Menu

![Main Menu](screenshots/menu.png)

### Expense Records

![Expense Records](screenshots/expense-records.png)

### Category-wise Spending Report

![Category Report](screenshots/category-report.png)

### Monthly Spending Report

![Monthly Report](screenshots/monthly-report.png)


## Data Storage

Expense records are stored locally in expenses.csv.

Each record contains:

- Expense ID
- Date
- Category
- Description
- Amount

The CSV file is automatically created when the first
expense is saved.

Personal expense records are excluded from version control.

## Concepts Implemented

- Structures and arrays of structures
- Pointers
- File handling
- Modular programming
- String manipulation
- Linear search
- CRUD operations
- Data aggregation
- Input validation
- Error handling

## Known Limitations

- Categories are case-sensitive.
- Commas are not supported in expense descriptions.
- Monetary values use floating-point representation.
- Category reports support up to 100 unique categories.
- Deleted expense IDs may be reused.
- Advanced malformed-file and input handling can be improved.

## Future Improvements

- Budget limits and spending alerts
- Graphical user interface
- SQLite database integration
- Data visualization
- Exportable financial reports

## Author

Devvrat Namdeo

First-year B.Tech student exploring software development,
C programming and data structures.

## About This Project

This project was developed as a hands-on learning experience
to apply fundamental C programming concepts to a practical
real-world problem.
