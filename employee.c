#include <stdio.h>
#include <string.h>

#define MAX 100

struct Employee {
    int id;
    char name[50];
    char designation[50];
    int managerId;
    float salary;
};

struct Employee emp[MAX];
int count = 0;

// Add Employee
void addEmployee() {
    if (count >= MAX) {
        printf("\nEmployee limit reached!\n");
        return;
    }

    printf("\nEnter Employee ID: ");
    scanf("%d", &emp[count].id);

    printf("Enter Employee Name: ");
    scanf(" %49[^\n]", emp[count].name);

    printf("Enter Designation: ");
    scanf(" %49[^\n]", emp[count].designation);

    printf("Enter Manager ID (0 if no manager): ");
    scanf("%d", &emp[count].managerId);

    printf("Enter Salary: ");
    scanf("%f", &emp[count].salary);

    count++;

    printf("\nEmployee added successfully!\n");
}

// Display All Employees
void displayEmployees() {
    int i;

    if (count == 0) {
        printf("\nNo employee records found!\n");
        return;
    }

    printf("\n----- EMPLOYEE DETAILS -----\n");

    for (i = 0; i < count; i++) {
        printf("\nID: %d", emp[i].id);
        printf("\nName: %s", emp[i].name);
        printf("\nDesignation: %s", emp[i].designation);
        printf("\nManager ID: %d", emp[i].managerId);
        printf("\nSalary: %.2f\n", emp[i].salary);
    }
}

// Search Employee
void searchEmployee() {
    int id, i, found = 0;

    printf("\nEnter Employee ID to search: ");
    scanf("%d", &id);

    for (i = 0; i < count; i++) {
        if (emp[i].id == id) {
            printf("\nEmployee Found!\n");
            printf("Name: %s\n", emp[i].name);
            printf("Designation: %s\n", emp[i].designation);
            printf("Manager ID: %d\n", emp[i].managerId);
            printf("Salary: %.2f\n", emp[i].salary);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nEmployee not found!\n");
    }
}

// Sort Employees by Salary
void sortEmployees() {
    int i, j;
    struct Employee temp;

    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - i - 1; j++) {
            if (emp[j].salary > emp[j + 1].salary) {
                temp = emp[j];
                emp[j] = emp[j + 1];
                emp[j + 1] = temp;
            }
        }
    }

    printf("\nEmployees sorted by salary (ascending)!\n");
    displayEmployees();
}

// Display Hierarchy
void displayHierarchy() {
    int i, j, found;

    printf("\n----- EMPLOYEE HIERARCHY -----\n");

    for (i = 0; i < count; i++) {
        if (emp[i].managerId == 0) {
            printf("\n%s (%s) [ID: %d]\n",
                   emp[i].name,
                   emp[i].designation,
                   emp[i].id);

            for (j = 0; j < count; j++) {
                if (emp[j].managerId == emp[i].id) {
                    printf("   |-- %s (%s) [ID: %d]\n",
                           emp[j].name,
                           emp[j].designation,
                           emp[j].id);

                    found = emp[j].id;

                    int k;
                    for (k = 0; k < count; k++) {
                        if (emp[k].managerId == found) {
                            printf("       |-- %s (%s) [ID: %d]\n",
                                   emp[k].name,
                                   emp[k].designation,
                                   emp[k].id);
                        }
                    }
                }
            }
        }
    }
}

// Update Employee
void updateEmployee() {
    int id, i;

    printf("\nEnter Employee ID to update: ");
    scanf("%d", &id);

    for (i = 0; i < count; i++) {
        if (emp[i].id == id) {
            printf("Enter new name: ");
            scanf(" %49[^\n]", emp[i].name);

            printf("Enter new designation: ");
            scanf(" %49[^\n]", emp[i].designation);

            printf("Enter new Manager ID: ");
            scanf("%d", &emp[i].managerId);

            printf("Enter new salary: ");
            scanf("%f", &emp[i].salary);

            printf("\nEmployee updated successfully!\n");
            return;
        }
    }

    printf("\nEmployee not found!\n");
}

// Delete Employee
void deleteEmployee() {
    int id, i, j;

    printf("\nEnter Employee ID to delete: ");
    scanf("%d", &id);

    for (i = 0; i < count; i++) {
        if (emp[i].id == id) {
            for (j = i; j < count - 1; j++) {
                emp[j] = emp[j + 1];
            }

            count--;
            printf("\nEmployee deleted successfully!\n");
            return;
        }
    }

    printf("\nEmployee not found!\n");
}

// Main Function
int main() {
    int choice;

    do {
        printf("\n\n===== EMPLOYEE HIERARCHY MANAGEMENT SYSTEM =====\n");
        printf("1. Add Employee\n");
        printf("2. Display All Employees\n");
        printf("3. Search Employee\n");
        printf("4. Sort Employees by Salary\n");
        printf("5. Display Employee Hierarchy\n");
        printf("6. Update Employee\n");
        printf("7. Delete Employee\n");
        printf("8. Total Employee Count\n");
        printf("9. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addEmployee();
                break;

            case 2:
                displayEmployees();
                break;

            case 3:
                searchEmployee();
                break;

            case 4:
                sortEmployees();
                break;

            case 5:
                displayHierarchy();
                break;

            case 6:
                updateEmployee();
                break;

            case 7:
                deleteEmployee();
                break;

            case 8:
                printf("\nTotal Employees: %d\n", count);
                break;

            case 9:
                printf("\nThank you for using the system!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 9);

    return 0;
}