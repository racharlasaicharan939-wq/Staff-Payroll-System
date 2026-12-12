#include <stdio.h>

#define MAX 100

struct Employee
{
    int id;
    char name[50];
    float basic, da, hra, pf, tax, gross, net;
};

void calculateSalary(struct Employee *e)
{
    e->da = e->basic * 0.10f;
    e->hra = e->basic * 0.20f;
    e->pf = e->basic * 0.12f;
    e->gross = e->basic + e->da + e->hra;
    e->tax = e->gross * 0.05f;
    e->net = e->gross - e->pf - e->tax;
}

void addEmployee(struct Employee emp[], int *count)
{
    if (*count >= MAX)
    {
        printf("\nEmployee limit reached!\n");
        return;
    }

    printf("\nEnter Employee ID: ");
    scanf("%d", &emp[*count].id);

    printf("Enter Employee Name: ");
    scanf(" %49[^\n]", emp[*count].name);

    printf("Enter Basic Salary: ");
    scanf("%f", &emp[*count].basic);

    if (emp[*count].basic <= 0)
    {
        printf("Invalid salary!\n");
        return;
    }

    calculateSalary(&emp[*count]);
    (*count)++;

    printf("\nEmployee added successfully!\n");
}

void displayEmployees(struct Employee emp[], int count)
{
    if (count == 0)
    {
        printf("\nNo employee records found!\n");
        return;
    }

    printf("\n========== EMPLOYEE DETAILS ==========\n");

    for (int i = 0; i < count; i++)
    {
        printf("\nEmployee ID   : %d", emp[i].id);
        printf("\nEmployee Name : %s", emp[i].name);
        printf("\nBasic Salary  : %.2f", emp[i].basic);
        printf("\nGross Salary  : %.2f", emp[i].gross);
        printf("\nNet Salary    : %.2f\n", emp[i].net);
    }
}

void generatePayslip(struct Employee emp[], int count)
{
    int id, found = 0;

    printf("\nEnter Employee ID: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++)
    {
        if (emp[i].id == id)
        {
            found = 1;

            printf("\n====================================");
            printf("\n          MONTHLY PAYSLIP");
            printf("\n====================================");
            printf("\nEmployee ID     : %d", emp[i].id);
            printf("\nEmployee Name   : %s", emp[i].name);
            printf("\n------------------------------------");
            printf("\nBasic Salary    : Rs. %.2f", emp[i].basic);
            printf("\nDA (10%%)        : Rs. %.2f", emp[i].da);
            printf("\nHRA (20%%)       : Rs. %.2f", emp[i].hra);
            printf("\n------------------------------------");
            printf("\nGross Salary    : Rs. %.2f", emp[i].gross);
            printf("\n------------------------------------");
            printf("\nPF (12%%)        : Rs. %.2f", emp[i].pf);
            printf("\nTax (5%%)        : Rs. %.2f", emp[i].tax);
            printf("\n------------------------------------");
            printf("\nNET SALARY      : Rs. %.2f", emp[i].net);
            printf("\n====================================\n");
            break;
        }
    }

    if (!found)
        printf("\nEmployee ID not found!\n");
}

void searchEmployee(struct Employee emp[], int count)
{
    int id, found = 0;

    printf("\nEnter Employee ID to search: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++)
    {
        if (emp[i].id == id)
        {
            printf("\nEmployee found!");
            printf("\nID   : %d", emp[i].id);
            printf("\nName : %s", emp[i].name);
            printf("\nBasic salary : Rs. %.2f\n", emp[i].basic);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nEmployee ID not found!\n");
}

void payrollSummary(struct Employee emp[], int count)
{
    float totalGross = 0.0f;
    float totalNet = 0.0f;

    if (count == 0)
    {
        printf("\nNo employee records found!\n");
        return;
    }

    for (int i = 0; i < count; i++)
    {
        totalGross += emp[i].gross;
        totalNet += emp[i].net;
    }

    printf("\n========== PAYROLL SUMMARY ==========");
    printf("\nNumber of employees : %d", count);
    printf("\nTotal gross payroll : Rs. %.2f", totalGross);
    printf("\nTotal net payroll   : Rs. %.2f\n", totalNet);
}

int main(void)
{
    struct Employee emp[MAX];
    int count = 0;
    int choice;

    do
    {
        printf("\n\n================================");
        printf("\n       STAFF PAYROLL SYSTEM");
        printf("\n================================");
        printf("\n1. Add Employee");
        printf("\n2. Display Employees");
        printf("\n3. Generate Payslip");
        printf("\n4. Search Employee");
        printf("\n5. Payroll Summary");
        printf("\n6. Exit");
        printf("\n================================");
        printf("\nEnter Your Choice: ");

        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addEmployee(emp, &count);
                break;

            case 2:
                displayEmployees(emp, count);
                break;

            case 3:
                generatePayslip(emp, count);
                break;

            case 4:
                searchEmployee(emp, count);
                break;

            case 5:
                payrollSummary(emp, count);
                break;

            case 6:
                printf("\nThank you for using Payroll System!\n");
                break;

            default:
                printf("\nInvalid Choice! Try Again.\n");
        }
    } while (choice != 6);

    return 0;
}