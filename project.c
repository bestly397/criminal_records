#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for criminal record node
struct Criminal {
    char name[50];
    char crime_type[50];
    char crime_date[20];
    char crime_level[20]; // NEW FIELD: Degree/Level of Crime
    struct Criminal* next;
};

struct Criminal* head = NULL;

/**
 * @brief Add a new criminal record at the end of the list.
 */
void add_record() {
    struct Criminal* new_record = (struct Criminal*)malloc(sizeof(struct Criminal));

    if (new_record == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    printf("\nEnter Criminal Name: ");
    scanf("%s", new_record->name);

    printf("Enter Crime Type: ");
    scanf("%s", new_record->crime_type);

    printf("Enter Crime Date (DD-MM-YYYY): ");
    scanf("%s", new_record->crime_date);

    printf("Enter Crime Level (Low/Medium/High/Severe): ");
    scanf("%s", new_record->crime_level);

    new_record->next = NULL;

    if (head == NULL) {
        head = new_record;
    } else {
        struct Criminal* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = new_record;
    }

    printf("\nRecord Added Successfully!\n");
}

/**
 * @brief Display all criminal records in a table format.
 */
void display_records() {
    if (head == NULL) {
        printf("\nNo records to display.\n");
        return;
    }

    struct Criminal* temp = head;

    printf("\n=======================================================================================\n");
    printf("| %-20s | %-15s | %-12s | %-10s |\n",
           "NAME", "CRIME TYPE", "CRIME LEVEL", "DATE");
    printf("=======================================================================================\n");

    while (temp != NULL) {
        printf("| %-20s | %-15s | %-12s | %-10s |\n",
               temp->name,
               temp->crime_type,
               temp->crime_level,
               temp->crime_date);
        temp = temp->next;
    }

    printf("=======================================================================================\n");
}

/**
 * @brief Search for a criminal by name.
 */
void search_record() {
    if (head == NULL) {
        printf("\nNo records available to search.\n");
        return;
    }

    char search_name[50];
    printf("\nEnter the name to search: ");
    scanf("%s", search_name);

    struct Criminal* temp = head;
    int found = 0;

    while (temp != NULL) {
        if (strcmp(temp->name, search_name) == 0) {
            printf("\n*** RECORD FOUND ***\n");
            printf("Name: %s\n", temp->name);
            printf("Crime Type: %s\n", temp->crime_type);
            printf("Crime Level: %s\n", temp->crime_level);
            printf("Crime Date: %s\n", temp->crime_date);
            found = 1;
            break;
        }
        temp = temp->next;
    }

    if (!found) {
        printf("\nNo criminal record matching '%s' found.\n", search_name);
    }
}

/**
 * @brief Delete a criminal record by name.
 */
void delete_record() {
    if (head == NULL) {
        printf("\nNo records available to delete.\n");
        return;
    }

    char del_name[50];
    printf("\nEnter the name of the criminal to delete: ");
    scanf("%s", del_name);

    struct Criminal *temp = head, *prev = NULL;

    while (temp != NULL) {
        if (strcmp(temp->name, del_name) == 0) {
            if (prev == NULL) {
                head = temp->next; // Delete first
            } else {
                prev->next = temp->next;
            }

            free(temp);
            printf("\nRecord deleted successfully!\n");
            return;
        }

        prev = temp;
        temp = temp->next;
    }

    printf("\nNo record found with that name.\n");
}

/**
 * @brief Count total number of criminal records.
 */
void count_records() {
    int count = 0;
    struct Criminal* temp = head;

    while (temp != NULL) {
        count++;
        temp = temp->next;
    }

    printf("\nTotal Criminal Records: %d\n", count);
}

/**
 * @brief Free memory on exit.
 */
void free_records() {
    struct Criminal* temp = head;
    struct Criminal* next_node;

    while (temp != NULL) {
        next_node = temp->next;
        free(temp);
        temp = next_node;
    }

    head = NULL;
}

int main() {
    int choice;

    do {
        printf("\n*** CRIMINAL RECORD MANAGEMENT SYSTEM ***\n");
        printf("1. Add New Record\n");
        printf("2. Display All Records\n");
        printf("3. Search Record by Name\n");
        printf("4. Delete a Record\n");
        printf("5. Count Total Records\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        scanf("%d", &choice);

        switch (choice) {
            case 1: add_record(); break;
            case 2: display_records(); break;
            case 3: search_record(); break;
            case 4: delete_record(); break;
            case 5: count_records(); break;
            case 6:
                free_records();
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice, try again.\n");
        }

    } while (choice != 6);

    return 0;
}


 git config --global user.email "bestlyj080@gmail.com" 00A1-A7D8