/******************************************************************************

Welcome to GDB Online.
  GDB online is an online compiler and debugger tool for C, C++, Python, PHP, Ruby, 
  C#, OCaml, VB, Perl, Swift, Prolog, Javascript, Pascal, COBOL, HTML, CSS, JS
  Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/

#include <stdio.h>
#include <string.h>

#define H 5
#define D 7
#define LIMIT 200

// Function declarations
void registerHouseholds(char names[H][30]);
void recordWater(int usage[H][D]);
void displayReport(char names[H][30], int usage[H][D]);
void searchHousehold(char names[H][30], int usage[H][D]);
void communityReport(int usage[H][D]);

int weeklyTotal(int *arr, int n);
int isExcessive(int liters);
void updateUsage(int *location, int liters);
void showMessage(int liters);

// Main function
int main()
{
    char names[H][30];
    int usage[H][D] = {0};
    int choice;

    printf("\n=================================\n");
    printf("       JALARAKSHAK SYSTEM\n");
    printf(" Community Water Conservation\n");
    printf("=================================\n");

    registerHouseholds(names);

    do
    {
        printf("\n\n========== MAIN MENU ==========\n");
        printf("1. Record Water Consumption\n");
        printf("2. Household Report\n");
        printf("3. Search Household\n");
        printf("4. Community Weekly Report\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                recordWater(usage);
                break;

            case 2:
                displayReport(names, usage);
                break;

            case 3:
                searchHousehold(names, usage);
                break;

            case 4:
                communityReport(usage);
                break;

            case 5:
                printf("\nThank you for saving water!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while(choice != 5);

    return 0;
}

// Register household names
void registerHouseholds(char names[H][30])
{
    int i;

    printf("\nEnter names of 5 households:\n");

    for(i = 0; i < H; i++)
    {
        printf("Household %d: ", i + 1);
        scanf("%29s", names[i]);
    }
}

// Record daily consumption
void recordWater(int usage[H][D])
{
    int h, d, liters;

    printf("\nEnter household number (1-5): ");
    scanf("%d", &h);

    printf("Enter day number (1-7): ");
    scanf("%d", &d);

    if(h < 1 || h > H || d < 1 || d > D)
    {
        printf("Invalid household or day!\n");
        return;
    }

    printf("Enter water consumption in litres: ");
    scanf("%d", &liters);

    if(liters < 0)
    {
        printf("Invalid water consumption!\n");
        return;
    }

    // Pointer passed to function (call by reference)
    updateUsage(&usage[h-1][d-1], liters);

    showMessage(liters);
}

// Update using pointer
void updateUsage(int *location, int liters)
{
    *location = liters;
}

// Check excessive usage (call by value)
int isExcessive(int liters)
{
    if(liters > LIMIT)
        return 1;
    else
        return 0;
}

// Display warning
void showMessage(int liters)
{
    if(isExcessive(liters))
    {
        printf("\nWARNING: High water consumption detected!");
        printf("\nPlease check for possible leakage or wastage.\n");
    }
    else
    {
        printf("\nWater consumption recorded successfully.");
        printf("\nKeep conserving water!\n");
    }
}

// Recursive function to calculate weekly usage
int weeklyTotal(int *arr, int n)
{
    if(n == 0)
        return 0;

    return *(arr + n - 1) + weeklyTotal(arr, n - 1);
}

// Display household report
void displayReport(char names[H][30], int usage[H][D])
{
    int i, j, total;

    printf("\n======= HOUSEHOLD REPORT =======\n");

    for(i = 0; i < H; i++)
    {
        total = weeklyTotal(usage[i], D);

        printf("\nHousehold: %s\n", names[i]);

        for(j = 0; j < D; j++)
        {
            printf("Day %d: %d litres", j+1, usage[i][j]);

            if(isExcessive(usage[i][j]))
                printf("  <-- HIGH USAGE");

            printf("\n");
        }

        printf("Weekly Total: %d litres\n", total);
    }
}

// Search household using strings
void searchHousehold(char names[H][30], int usage[H][D])
{
    char key[30];
    int i, found = 0;

    printf("\nEnter household name to search: ");
    scanf("%29s", key);

    for(i = 0; i < H; i++)
    {
        if(strcmp(names[i], key) == 0)
        {
            printf("\nHousehold Found: %s\n", names[i]);

            printf("Weekly Consumption: %d litres\n",
                   weeklyTotal(usage[i], D));

            found = 1;
            break;
        }
    }

    if(found == 0)
        printf("\nHousehold not found!\n");
}

// Community report
void communityReport(int usage[H][D])
{
    int i, grandTotal = 0;

    printf("\n======= COMMUNITY REPORT =======\n");

    for(i = 0; i < H; i++)
    {
        grandTotal += weeklyTotal(usage[i], D);
    }

    printf("Total community water consumption: %d litres\n",
           grandTotal);

    printf("Average household consumption: %.2f litres\n",
           (float)grandTotal / H);

    printf("\nLet's work together to save water!\n");
}
