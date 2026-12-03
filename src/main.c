#include <stdio.h>
#include <string.h>
#include "contact.h"
#include "operations.h"
#include "file_handler.h"

static void clear_input_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard remaining characters */
    }
}

int main(void) {
    Contact contacts[MAX_CONTACTS];
    int count = 0;
    int choice = 0;

    load_contacts(contacts, &count, DATA_FILE);

    do {
        printf("\n==============================\n");
        printf("ADDRESS BOOK MENU\n");
        printf("==============================\n");
        printf("1. Add Contact\n");
        printf("2. Search Contact\n");
        printf("3. Edit Contact\n");
        printf("4. Delete Contact\n");
        printf("5. List All Contacts\n");
        printf("6. Save & Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            clear_input_buffer();
            printf("Invalid choice. Please enter 1-6.\n");
            continue;
        }
        clear_input_buffer();

        switch (choice) {
            case 1:
                add_contact(contacts, &count);
                break;
            case 2: {
                int search_by = 0;
                char term[EMAIL_LEN];
                int matches[MAX_CONTACTS];

                printf("Search by? 1.Name 2.Phone 3.Email: ");
                if (scanf("%d", &search_by) != 1 || search_by < 1 || search_by > 3) {
                    clear_input_buffer();
                    printf("Invalid option.\n");
                    break;
                }
                clear_input_buffer();

                printf("Enter search term: ");
                if (fgets(term, sizeof(term), stdin) != NULL) {
                    size_t len = strlen(term);
                    if (len > 0 && term[len - 1] == '\n') {
                        term[len - 1] = '\0';
                    }
                    search_contact(contacts, count, search_by, term, matches);
                }
                break;
            }
            case 3:
                edit_contact(contacts, count);
                break;
            case 4:
                delete_contact(contacts, &count);
                break;
            case 5:
                list_contacts(contacts, count);
                break;
            case 6:
                save_contacts(contacts, count, DATA_FILE);
                printf("Saving and Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please enter 1-6.\n");
        }
    } while (choice != 6);

    return 0;
}