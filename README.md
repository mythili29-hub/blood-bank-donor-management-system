# Blood Bank and Donor Management System

A menu-driven C programming project for demonstrating basic donor record management and blood-stock tracking.

## Features

- Register donor records
- Display registered donors
- Search donors by donor ID or blood group
- Record blood donations and update stock
- Check availability across eight blood groups (A+, A-, B+, B-, AB+, AB-, O+, O-)
- Record demonstration blood requests
- View donation and request histories
- Add or remove stock units
- Save records in text files for later runs

## Built With

- C programming language
- Structures and unions
- Functions, arrays, loops, and conditional statements
- File handling

## Files

| File | Description |
|---|---|
| `blood_bank_management.c` | Main C source code |
| `README.md` | Project documentation |
| `.gitignore` | Excludes generated data and compiled files |

## Compile and Run

### GCC on Windows

```bash
gcc blood_bank_management.c -o blood_bank
blood_bank.exe
```

### GCC on Linux/macOS

```bash
gcc blood_bank_management.c -o blood_bank
./blood_bank
```

### Dev-C++

1. Open `blood_bank_management.c` in Dev-C++.
2. Select **Execute → Compile & Run**.
3. Follow the menu displayed in the console.

## Data Files Created at Runtime

The program may create these files in its working directory:

- `donors.txt`
- `stock.txt`
- `donations.txt`
- `requests.txt`

They are excluded from Git by `.gitignore`.

## Important: Educational Demonstration Only

This project is intended for learning C programming. It is not a real blood-bank or clinical system. Do not enter real people's personal information or use this program for medical, compatibility, transfusion, or emergency decisions. Real blood collection, testing, storage, matching, and issue must be handled by qualified professionals under applicable standards.

## Contributors

- Muthukrishnan E
- Mythili R
- Parkavi S
- Ragavi N

---

Student project developed for learning and demonstration.
