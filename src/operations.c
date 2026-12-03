#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "operations.h"
#include "validation.h"

/* Reads a line safely and strips the trailing newline */
static void read_line(char *buffer, int size) {
    if (fgets(buffer, size, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        } else {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
                /* flush overflow characters */
            }
        }
    } else {
        buffer[0] = '\0';
    }
}

/* Converts a string to lowercase in a temporary buffer */
static void to_lower_copy(char *dest, const char *src, int size) {
    int i = 0;
    for (; src[i] != '\0' && i < size - 1; i++) {
        dest[i] = (char)tolower((unsigned char)src[i]);
    }
    dest[i] = '\0';
}

int add_contact(Contact contacts[], int *count) {
    if (*count >= MAX_CONTACTS) {
        printf("Address book is full.\n");
        return 0;
    }

    Contact temp;

    while (1) {
        printf("Enter name: ");
        read_line(temp.name, NAME_LEN);
        if (validate_name(temp.name)) {
            break;
        }
        printf("Invalid name. Use only letters and spaces.\n");
    }

    while (1) {
        printf("Enter phone: ");
        read_line(temp.phone, PHONE_LEN);
        if (!validate_phone(temp.phone)) {
            printf("Invalid phone number.\n");
        } else if (is_duplicate_phone(contacts, *count, temp.phone, -1)) {
            printf("Phone already exists.\n");
        } else {
            break;
        }
    }

    while (1) {
        printf("Enter email: ");
        read_line(temp.email, EMAIL_LEN);
        if (validate_email(temp.email)) {
            break;
        }
        printf("Invalid email format.\n");
    }

    contacts[*count] = temp;
    (*count)++;
    printf("Contact added successfully.\n");
    return 1;
}

int search_contact(const Contact contacts[], int count, int search_by, const char *term, int matches[]) {
    int match_count = 0;
    char term_lower[EMAIL_LEN];
    char field_lower[EMAIL_LEN];

    to_lower_copy(term_lower, term, sizeof(term_lower));

    for (int i = 0; i < count; i++) {
        int is_match = 0;

        if (search_by == 1) {
            to_lower_copy(field_lower, contacts[i].name, sizeof(field_lower));
            if (strstr(field_lower, term_lower) != NULL) {
                is_match = 1;
            }
        } else if (search_by == 2) {
            if (strcmp(contacts[i].phone, term) == 0) {
                is_match = 1;
            }
        } else if (search_by == 3) {
            to_lower_copy(field_lower, contacts[i].email, sizeof(field_lower));
            if (strcmp(field_lower, term_lower) == 0) {
                is_match = 1;
            }
        }

        if (is_match) {
            matches[match_count] = i;
            match_count++;
        }
    }

    if (match_count == 0) {
        printf("No contacts found.\n");
    } else {
        printf("\n%-4s | %-25s | %-15s | %-30s\n", "#", "Name", "Phone", "Email");
        printf("------------------------------------------------------------------------------------\n");
        for (int i = 0; i < match_count; i++) {
            int idx = matches[i];
            printf("%-4d | %-25s | %-15s | %-30s\n",
                   i + 1, contacts[idx].name, contacts[idx].phone, contacts[idx].email);
        }
    }

    return match_count;
}

/* Helper to search and let the user pick one contact index for edit/delete */
static int select_contact_index(const Contact contacts[], int count) {
    int search_by = 0;
    char term[EMAIL_LEN];
    int matches[MAX_CONTACTS];

    printf("Search by? 1.Name 2.Phone 3.Email: ");
    if (scanf("%d", &search_by) != 1 || search_by < 1 || search_by > 3) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
        printf("Invalid option.\n");
        return -1;
    }
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}

    printf("Enter search term: ");
    read_line(term, sizeof(term));

    int match_count = search_contact(contacts, count, search_by, term, matches);
    if (match_count == 0) {
        return -1;
    }

    if (match_count == 1) {
        return matches[0];
    }

    int selection = 0;
    printf("Enter the number of the contact (1-%d): ", match_count);
    if (scanf("%d", &selection) != 1 || selection < 1 || selection > match_count) {
        while ((ch = getchar()) != '\n' && ch != EOF) {}
        printf("Invalid selection.\n");
        return -1;
    }
    while ((ch = getchar()) != '\n' && ch != EOF) {}

    return matches[selection - 1];
}

int edit_contact(Contact contacts[], int count) {
    if (count == 0) {
        printf("Address book is empty.\n");
        return 0;
    }

    int idx = select_contact_index(contacts, count);
    if (idx < 0) {
        return 0;
    }

    printf("\nEditing: %s | %s | %s\n", contacts[idx].name, contacts[idx].phone, contacts[idx].email);
    printf("Which field to edit? 1.Name 2.Phone 3.Email 4.All: ");

    int field = 0;
    if (scanf("%d", &field) != 1 || field < 1 || field > 4) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
        printf("Invalid choice.\n");
        return 0;
    }
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}

    if (field == 1 || field == 4) {
        char new_name[NAME_LEN];
        while (1) {
            printf("Enter new name: ");
            read_line(new_name, NAME_LEN);
            if (validate_name(new_name)) {
                strcpy(contacts[idx].name, new_name);
                break;
            }
            printf("Invalid name. Use only letters and spaces.\n");
        }
    }

    if (field == 2 || field == 4) {
        char new_phone[PHONE_LEN];
        while (1) {
            printf("Enter new phone: ");
            read_line(new_phone, PHONE_LEN);
            if (!validate_phone(new_phone)) {
                printf("Invalid phone number.\n");
            } else if (is_duplicate_phone(contacts, count, new_phone, idx)) {
                printf("Phone already exists.\n");
            } else {
                strcpy(contacts[idx].phone, new_phone);
                break;
            }
        }
    }

    if (field == 3 || field == 4) {
        char new_email[EMAIL_LEN];
        while (1) {
            printf("Enter new email: ");
            read_line(new_email, EMAIL_LEN);
            if (validate_email(new_email)) {
                strcpy(contacts[idx].email, new_email);
                break;
            }
            printf("Invalid email format.\n");
        }
    }

    printf("Contact updated successfully.\n");
    return 1;
}

int delete_contact(Contact contacts[], int *count) {
    if (*count == 0) {
        printf("No contacts to delete.\n");
        return 0;
    }

    int idx = select_contact_index(contacts, *count);
    if (idx < 0) {
        return 0;
    }

    char confirm;
    while (1) {
        printf("Delete %s? (y/n): ", contacts[idx].name);
        if (scanf(" %c", &confirm) == 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            if (confirm == 'y' || confirm == 'Y') {
                break;
            } else if (confirm == 'n' || confirm == 'N') {
                printf("Deletion cancelled.\n");
                return 0;
            }
        }
        printf("Please enter y or n.\n");
    }

    for (int i = idx; i < *count - 1; i++) {
        contacts[i] = contacts[i + 1];
    }
    (*count)--;

    printf("Contact deleted successfully.\n");
    return 1;
}

void list_contacts(const Contact contacts[], int count) {
    if (count == 0) {
        printf("Address book is empty.\n");
        return;
    }

    printf("\n%-4s | %-25s | %-15s | %-30s\n", "#", "Name", "Phone", "Email");
    printf("------------------------------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-4d | %-25s | %-15s | %-30s\n",
               i + 1, contacts[i].name, contacts[i].phone, contacts[i].email);
    }
    printf("\nTotal contacts: %d / %d\n", count, MAX_CONTACTS);
}