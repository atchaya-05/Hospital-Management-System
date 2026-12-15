#include <stdio.h>
#include <string.h>
#define MAX 100

struct Patient {
    int id, age;
    char name[50], gender[10], phone[15], disease[50], doctor[50];
    int status;
};

struct Patient patients[MAX];
int count = 0;

void loadFromFile();
void saveToFile();
void clearInput();
int readNumber();
void registerPatient();
int searchPatient(int id);
void displayPatient(int i);
void updatePatient();
void allocateDoctor();
void dischargePatient();
void generateReport();

int main() {
    int choice, id, index;
    loadFromFile();
    while (1) {
        printf("\n===== HOSPITAL PATIENT MANAGEMENT SYSTEM =====\n");
        printf("1. Register Patient\n");
        printf("2. Search Patient\n");
        printf("3. Update Patient Details\n");
        printf("4. Allocate Doctor\n");
        printf("5. Discharge Patient\n");
        printf("6. Generate Patient Report\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        choice = readNumber();

        switch (choice) {
            case 1:
                registerPatient();
                break;
            case 2:
                printf("Enter Patient ID: ");
                id = readNumber();
                index = searchPatient(id);
                if (index == -1)
                    printf("Patient not found!\n");
                else
                    displayPatient(index);
                break;
            case 3:
                updatePatient();
                break;
            case 4:
                allocateDoctor();
                break;
            case 5:
                dischargePatient();
                break;
            case 6:
                generateReport();
                break;
            case 7:
                saveToFile();
                printf("Data saved. Exiting program.\n");
                return 0;
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
}
void clearInput() {
    while (getchar() != '\n');
}

int readNumber() {
    int n;
    while (scanf("%d", &n) != 1) {
        printf("Invalid input! Enter a number: ");
        clearInput();
    }
    clearInput();
    return n;
}

void loadFromFile() {
    FILE *fp = fopen("patients.txt", "r");
    if (fp == NULL)
        return;
    while (count < MAX &&
           fscanf(fp, "%d|%49[^|]|%d|%9[^|]|%14[^|]|%49[^|]|%49[^|]|%d\n",
                  &patients[count].id, patients[count].name, &patients[count].age,
                  patients[count].gender, patients[count].phone,
                  patients[count].disease, patients[count].doctor,
                  &patients[count].status) == 8) {
        if (strcmp(patients[count].doctor, "-") == 0)
            strcpy(patients[count].doctor, "");
        count++;
    }
    fclose(fp);
}

void saveToFile() {
    int i;
    FILE *fp = fopen("patients.txt", "w");
    if (fp == NULL) {
        printf("Error: cannot open file!\n");
        return;
    }
    for (i = 0; i < count; i++) {
        fprintf(fp, "%d|%s|%d|%s|%s|%s|", patients[i].id, patients[i].name,
                patients[i].age, patients[i].gender, patients[i].phone,
                patients[i].disease);
        if (strlen(patients[i].doctor) == 0)
            fprintf(fp, "-|");
        else
            fprintf(fp, "%s|", patients[i].doctor);
        fprintf(fp, "%d\n", patients[i].status);
    }
    fclose(fp);
}
void registerPatient() {
    int i = count;
    if (count >= MAX) {
        printf("Hospital is full!\n");
        return;
    }
    patients[i].id = 1001 + i;
    printf("Enter patient name: ");
    scanf(" %49[^\n]", patients[i].name);
    printf("Enter age: ");
    patients[i].age = readNumber();
    while (patients[i].age < 1 || patients[i].age > 120) {
        printf("Invalid age! Enter age again: ");
        patients[i].age = readNumber();
    }
    printf("Enter gender: ");
    scanf(" %9s", patients[i].gender);
    printf("Enter phone number: ");
    scanf(" %14s", patients[i].phone);
    printf("Enter disease: ");
    scanf(" %49[^\n]", patients[i].disease);
    strcpy(patients[i].doctor, "");
    patients[i].status = 1;
    count++;
    saveToFile();
    printf("Patient registered successfully! Patient ID: %d\n", patients[i].id);
}

int searchPatient(int id) {
    int i;
    for (i = 0; i < count; i++) {
        if (patients[i].id == id)
            return i;
    }
    return -1;
}

void displayPatient(int i) {
    printf("\n----- PATIENT DETAILS -----\n");
    printf("Patient ID : %d\n", patients[i].id);
    printf("Name       : %s\n", patients[i].name);
    printf("Age        : %d\n", patients[i].age);
    printf("Gender     : %s\n", patients[i].gender);
    printf("Phone      : %s\n", patients[i].phone);
    printf("Disease    : %s\n", patients[i].disease);
    if (strlen(patients[i].doctor) == 0)
        printf("Doctor     : Not allocated\n");
    else
        printf("Doctor     : %s\n", patients[i].doctor);
    if (patients[i].status == 1)
        printf("Status     : Admitted\n");
    else
        printf("Status     : Discharged\n");
}

void updatePatient() {
    int id, i, choice;
    printf("Enter Patient ID to update: ");
    id = readNumber();
    i = searchPatient(id);
    if (i == -1) {
        printf("Patient not found!\n");
        return;
    }
    if (patients[i].status == 0) 
    {
        printf("Patient is discharged.\n");
        return;
    }
    do {
        printf("\nWhich detail do you want to update?\n");
        printf("1. Name\n");
        printf("2. Age\n");
        printf("3. Gender\n");
        printf("4. Phone Number\n");
        printf("5. Disease\n");
        printf("6. Finish Updating\n");
        printf("Enter your choice: ");
        choice = readNumber();
        switch (choice) {
            case 1:
                printf("Enter new name: ");
                scanf(" %49[^\n]", patients[i].name);
                break;
            case 2:
                printf("Enter new age: ");
                patients[i].age = readNumber();
                while (patients[i].age < 1 || patients[i].age > 120) 
                {
                    printf("Invalid age! Enter again: ");
                    patients[i].age = readNumber();
                }
                break;
            case 3:
                printf("Enter new gender: ");
                scanf(" %9s", patients[i].gender);
                break;
            case 4:
                printf("Enter new phone number: ");
                scanf(" %14s", patients[i].phone);
                break;
            case 5:
                printf("Enter new disease: ");
                scanf(" %49[^\n]", patients[i].disease);
                break;
            case 6:
                printf("Finished updating details.\n");
                break;
            default:
                printf("Invalid choice! Try again.\n");
        }
    } while (choice != 6);
    saveToFile();
    printf("Patient details updated successfully!\n");
}
void allocateDoctor() {
    int id, i;
    printf("Enter Patient ID: ");
    id = readNumber();
    i = searchPatient(id);
    if (i == -1) {
        printf("Patient not found!\n");
        return;
    }
    if (patients[i].status == 0) {
        printf("Patient is already discharged.\n");
        return;
    }
    printf("Enter doctor's name: ");
    scanf(" %49[^\n]", patients[i].doctor);
    saveToFile();
    printf("Doctor allocated successfully!\n");
}

void dischargePatient() {
    int id, i;
    printf("Enter Patient ID: ");
    id = readNumber();
    i = searchPatient(id);
    if (i == -1) {
        printf("Patient not found!\n");
        return;
    }
    if (patients[i].status == 0) {
        printf("Patient is already discharged.\n");
        return;
    }
    patients[i].status = 0;
    saveToFile();
    printf("Patient discharged successfully!\n");
}

void generateReport() {
    int i, admitted = 0, discharged = 0;
    printf("\n========== PATIENT REPORT ==========\n");
    if (count == 0) {
        printf("No patient records available.\n");
        return;
    }
    for (i = 0; i < count; i++) {
        displayPatient(i);
        if (patients[i].status == 1)
            admitted++;
        else
            discharged++;
    }
    printf("\n========== SUMMARY ==========\n");
    printf("Total Patients : %d\n", count);
    printf("Admitted       : %d\n", admitted);
    printf("Discharged     : %d\n", discharged);
}