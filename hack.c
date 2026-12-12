
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define FILE_NAME "contacts.txt"

struct Contact {
    char name[50];
    char phone[20];
    char email[50];
    char address[100];
};

struct Contact contacts[MAX];
int count = 0;

// Save contacts to file
void saveContacts() {
    FILE *fp = fopen(FILE_NAME, "w");

    if (fp == NULL) {
        printf("File error!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s|%s|%s|%s\n",
                contacts[i].name,
                contacts[i].phone,
                contacts[i].email,
                contacts[i].address);
    }

    fclose(fp);
}

// Load contacts from file
void loadContacts() {
    FILE *fp = fopen(FILE_NAME, "r");

    if (fp == NULL)
        return;

    count = 0;

    while (count < MAX &&
           fscanf(fp, "%49[^|]|%19[^|]|%49[^|]|%99[^\n]\n",
                  contacts[count].name,
                  contacts[count].phone,
                  contacts[count].email,
                  contacts[count].address) == 4) {
        count++;
    }

    fclose(fp);
}

// Add contact
void addContact() {
    if (count >= MAX) {
        printf("Contact list is full!\n");
        return;
    }

    printf("Enter Name: ");
    scanf(" %49[^\n]", contacts[count].name);

    printf("Enter Phone: ");
    scanf(" %19s", contacts[count].phone);

    printf("Enter Email: ");
    scanf(" %49s", contacts[count].email);

    printf("Enter Address: ");
    scanf(" %99[^\n]", contacts[count].address);

    count++;
    saveContacts();

    printf("Contact added successfully!\n");
}

// Search contact by starting letters
void searchContact() {
    char key[50];
    int found = 0;

    printf("Enter name or starting letters: ");
    scanf(" %49[^\n]", key);

    for (int i = 0; i < count; i++) {
        if (strncasecmp(contacts[i].name, key, strlen(key)) == 0) {
            printf("\nName: %s\nPhone: %s\nEmail: %s\nAddress: %s\n",
                   contacts[i].name,
                   contacts[i].phone,
                   contacts[i].email,
                   contacts[i].address);
            found = 1;
        }
    }

    if (!found)
        printf("Contact not found!\n");
}

// Edit contact
void editContact() {
    char key[50];

    printf("Enter exact name to edit: ");
    scanf(" %49[^\n]", key);

    for (int i = 0; i < count; i++) {
        if (strcasecmp(contacts[i].name, key) == 0) {
            printf("Enter new phone: ");
            scanf(" %19s", contacts[i].phone);

            printf("Enter new email: ");
            scanf(" %49s", contacts[i].email);

            printf("Enter new address: ");
            scanf(" %99[^\n]", contacts[i].address);

            saveContacts();
            printf("Contact updated successfully!\n");
            return;
        }
    }

    printf("Contact not found!\n");
}

// Delete contact
void deleteContact() {
    char key[50];

    printf("Enter exact name to delete: ");
    scanf(" %49[^\n]", key);

    for (int i = 0; i < count; i++) {
        if (strcasecmp(contacts[i].name, key) == 0) {
            for (int j = i; j < count - 1; j++) {
                contacts[j] = contacts[j + 1];
            }

            count--;
            saveContacts();

            printf("Contact deleted successfully!\n");
            return;
        }
    }

    printf("Contact not found!\n");
}

// Sort contacts alphabetically
void sortContacts() {
    struct Contact temp;

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (strcasecmp(contacts[j].name,
                           contacts[j + 1].name) > 0) {
                temp = contacts[j];
                contacts[j] = contacts[j + 1];
                contacts[j + 1] = temp;
            }
        }
    }
}

// List contacts
void listContacts() {
    if (count == 0) {
        printf("No contacts available!\n");
        return;
    }

    sortContacts();

    printf("\n--- CONTACT LIST (A-Z) ---\n");

    for (int i = 0; i < count; i++) {
        printf("\nName: %s\nPhone: %s\nEmail: %s\nAddress: %s\n",
               contacts[i].name,
               contacts[i].phone,
               contacts[i].email,
               contacts[i].address);
    }
}

// Export contacts to CSV
void exportCSV() {
    FILE *fp = fopen("contacts.csv", "w");

    if (fp == NULL) {
        printf("Unable to create CSV file!\n");
        return;
    }

    fprintf(fp, "Name,Phone,Email,Address\n");

    for (int i = 0; i < count; i++) {
        fprintf(fp, "\"%s\",\"%s\",\"%s\",\"%s\"\n",
                contacts[i].name,
                contacts[i].phone,
                contacts[i].email,
                contacts[i].address);
    }

    fclose(fp);

    printf("Contacts exported to contacts.csv successfully!\n");
}

// Main function
int main() {
    int choice;

    loadContacts();

    do {
        printf("\n===== CONTACT MANAGEMENT SYSTEM =====\n");
        printf("1. Add Contact\n");
        printf("2. Search Contact\n");
        printf("3. Edit Contact\n");
        printf("4. Delete Contact\n");
        printf("5. List Contacts (A-Z)\n");
        printf("6. Export Contacts to CSV\n");
        printf("7. Exit\n");

        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            break;
        }

        switch (choice) {
            case 1: addContact(); break;
            case 2: searchContact(); break;
            case 3: editContact(); break;
            case 4: deleteContact(); break;
            case 5: listContacts(); break;
            case 6: exportCSV(); break;
            case 7: printf("Thank you!\n"); break;
            default: printf("Invalid choice!\n");
        }

    } while (choice != 7);

    return 0;
}
