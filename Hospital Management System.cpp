#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Patient {
    int id;
    char name[50];
    int age;
    char disease[30];
    int cabinNo;
};

void addPatient();
void viewPatients();
void searchPatient();

int main() {
    int choice;
    while(1) {
        printf("\n--- Hospital Management System ---\n");
        printf("1. Add Patient\n2. View All Patients\n3. Search Patient\n4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addPatient(); break;
            case 2: viewPatients(); break;
            case 3: searchPatient(); break;
            case 4: exit(0);
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}

void addPatient() {
    FILE *fp = fopen("hospital.dat", "ab");
    struct Patient p;
    
    printf("Enter Patient ID: ");
    scanf("%d", &p.id);
    printf("Enter Name: ");
    scanf("%s", p.name);
    printf("Enter Age: ");
    scanf("%d", &p.age);
    printf("Enter Disease: ");
    scanf("%s", p.disease);
    printf("Enter Cabin No: ");
    scanf("%d", &p.cabinNo);

    fwrite(&p, sizeof(struct Patient), 1, fp);
    fclose(fp);
    printf("Record added successfully!\n");
}

void viewPatients() {
    FILE *fp = fopen("hospital.dat", "rb");
    struct Patient p;
    
    printf("\nID\tName\tAge\tDisease\tCabin\n");
    printf("------------------------------------------\n");
    while(fread(&p, sizeof(struct Patient), 1, fp)) {
        printf("%d\t%s\t%d\t%s\t%d\n", p.id, p.name, p.age, p.disease, p.cabinNo);
    }
    fclose(fp);
}

void searchPatient() {
    FILE *fp = fopen("hospital.dat", "rb");
    struct Patient p;
    int id, found = 0;
    
    printf("Enter Patient ID to search: ");
    scanf("%d", &id);
    
    while(fread(&p, sizeof(struct Patient), 1, fp)) {
        if(p.id == id) {
            printf("\nRecord Found:\nName: %s\nDisease: %s\nCabin: %d\n", p.name, p.disease, p.cabinNo);
            found = 1;
            break;
        }
    }
    if(!found) printf("Record not found.\n");
    fclose(fp);
}
