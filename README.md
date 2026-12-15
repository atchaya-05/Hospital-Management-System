# Hospital Patient Management System (C)

A console-based Hospital Patient Management System written in pure C. It handles patient registration, record search and updates, doctor allocation, discharge and summary reports, with all records saved to a text file so data survives between runs.

## Features

### 1. Patient Registration
- Register patients with name, age, gender, phone number and disease
- A unique **Patient ID** is generated automatically, starting from 1001
- Age is validated to be between 1 and 120
- New patients are marked **Admitted** with no doctor allocated
- Capacity of **100 patients**, with a clear message when the hospital is full

### 2. Search and Display
- Search any patient by Patient ID
- Displays full details: ID, name, age, gender, phone, disease, doctor and status
- Shows "Not allocated" when no doctor has been assigned yet

### 3. Treatment Management
- **Update Details**: change name, age, gender, phone number or disease from a sub-menu, one or more fields in a single session
- **Allocate Doctor**: assign (or reassign) a doctor to an admitted patient
- **Discharge Patient**: mark a patient as discharged

### 4. Patient Report
- Lists the details of every patient in one view
- Ends with a summary: total patients, number admitted and number discharged

### 5. Data Persistence and Input Handling
- Records are saved to `patients.txt` after every change and again on exit
- Records are loaded automatically at startup
- Numeric input is re-prompted until valid, so a wrong key never crashes the program
- Discharged patients are protected: they cannot be updated or assigned a doctor

## Business Rules

| Rule | Value |
|------|-------|
| Maximum patients | 100 |
| Patient ID | Auto-generated, sequential, starts at 1001 |
| Age | Between 1 and 120 |
| Name | Up to 49 characters (spaces allowed) |
| Gender | Single word, up to 9 characters |
| Phone number | Single word (no spaces), up to 14 characters |
| Disease | Up to 49 characters (spaces allowed) |
| Doctor name | Up to 49 characters (spaces allowed) |
| Status on registration | Admitted |
| Discharged patients | Cannot be updated or allocated a doctor |

## Getting Started

### Requirements
- A C compiler such as **GCC** (MinGW on Windows, GCC on Linux/macOS)
- A terminal (Command Prompt, PowerShell, or any Linux/macOS terminal)

### Compile and Run

```bash
gcc hospital.c -o hospital
./hospital          # Linux / macOS
hospital.exe        # Windows
```

> Replace `hospital.c` with the actual name of your source file. Run the program from the folder where you want `patients.txt` to be stored.

### Project Structure

```
Hospital-Patient-Management-System/
├── hospital.c       # Complete source code
├── README.md        # Project documentation
└── patients.txt     # Auto-generated: patient records
```

## Usage

When the program starts, it shows the main menu:

```
===== HOSPITAL PATIENT MANAGEMENT SYSTEM =====
1. Register Patient
2. Search Patient
3. Update Patient Details
4. Allocate Doctor
5. Discharge Patient
6. Generate Patient Report
7. Exit
Enter your choice:
```

### Recommended Flow for Each Patient

| Step | Menu Option | What Happens |
|------|-------------|--------------|
| 1 | Register Patient | Enter details; a Patient ID is assigned |
| 2 | Allocate Doctor | Assign a doctor to the admitted patient |
| 3 | Update Patient Details *(optional)* | Correct or change any detail |
| 4 | Search Patient | View the current record at any time |
| 5 | Discharge Patient | Mark the patient as discharged |
| 6 | Generate Patient Report | Review all patients and the summary |

> Option 7 (Exit) saves all data before closing the program.

### Sample Registration

```
Enter patient name: ABC
Enter age: 34
Enter gender: Male
Enter phone number: 9876543210
Enter disease: Typhoid
Patient registered successfully! Patient ID: 1001
```

### Sample Patient Details

```
----- PATIENT DETAILS -----
Patient ID : 1001
Name       : Arun Kumar
Age        : 34
Gender     : Male
Phone      : 9876543210
Disease    : Typhoid
Doctor     : Dr. Meena
Status     : Admitted
```

### Sample Report Summary

```
========== SUMMARY ==========
Total Patients : 3
Admitted       : 2
Discharged     : 1
```

## Input Validation

| Input | Validation |
|-------|------------|
| Menu choice | Non-numeric input is rejected and re-asked; numbers outside 1 to 7 show "Invalid choice" |
| Numeric fields | Non-numeric input is rejected and the user is asked again |
| Age | Must be between 1 and 120; asked again until valid |
| Patient ID | Must match an existing patient, otherwise "Patient not found!" |
| Update / Allocate | Blocked with a message if the patient is already discharged |
| Discharge | Blocked with a message if the patient is already discharged |
| Registration | Blocked with a message when 100 patients are registered |

## How It Works

### Data Storage

All records are stored in a single plain text file, `patients.txt`, created automatically after the first registration. It is loaded when the program starts and rewritten after every change. Each patient is one line, with fields separated by `|`:

```
ID|Name|Age|Gender|Phone|Disease|Doctor|Status
```

Example:

```
1001|Arun Kumar|34|Male|9876543210|Typhoid|Dr. Meena|1
1002|Priya S|28|Female|9123456780|Fever|-|1
```

A doctor field of `-` means no doctor has been allocated yet. The program converts it back to an empty value when loading.

### Patient Status

| Status Value | Meaning |
|--------------|---------|
| 1 | Admitted |
| 0 | Discharged |

### Data Structure

```c
struct Patient {
    int  id, age;
    char name[50], gender[10], phone[15], disease[50], doctor[50];
    int  status;
};
```

Patients are held in a global array of size `MAX` (100). The Patient ID is generated as `1001 + position in the array`.

## Code Overview

| Function | Purpose |
|----------|---------|
| `main()` | Menu loop; saves data on exit |
| `clearInput()` | Flushes leftover characters from the input buffer |
| `readNumber()` | Safe numeric input with re-prompting |
| `loadFromFile()` | Reads `patients.txt` into memory at startup |
| `saveToFile()` | Writes all records to `patients.txt` |
| `registerPatient()` | Adds a new patient with an auto-generated ID |
| `searchPatient()` | Returns the array index for a Patient ID, or -1 |
| `displayPatient()` | Prints the full details of one patient |
| `updatePatient()` | Sub-menu to edit patient details |
| `allocateDoctor()` | Assigns a doctor to an admitted patient |
| `dischargePatient()` | Marks a patient as discharged |
| `generateReport()` | Lists all patients with an admitted/discharged summary |

## Limitations and Future Improvements

- Patients can only be searched by ID, not by name or phone number
- Patient records cannot be deleted, and discharged patients cannot be readmitted
- Phone numbers are not checked for length or digits
- The `|` character is the file separator, so it should not be typed in text fields
- Text longer than a field's limit is not rejected, and the extra characters can carry over into the next prompt
- Doctors are entered as free text; there is no doctor list or availability tracking
- No admission or discharge dates are recorded

## Technologies Used

- C programming language
- Structures and arrays
- File handling (text files)
- Standard libraries: `stdio.h`, `string.h`

## Author

**ATCHAYA**

