#include <stdio.h>
#include <string.h>
#include "file_handler.h"

int save_contacts(const Contact contacts[], int count, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error: Could not open %s for writing.\n", filename);
        return 0;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s,%s,%s\n", contacts[i].name, contacts[i].phone, contacts[i].email);
    }

    fclose(fp);
    return 1;
}

int load_contacts(Contact contacts[], int *count, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        /* First run: file does not exist yet, start with empty list */
        *count = 0;
        return 0;
    }

    char line[256];
    *count = 0;

    while (*count < MAX_CONTACTS && fgets(line, sizeof(line), fp) != NULL) {
        size_t len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';
        }

        if (sscanf(line, "%49[^,],%14[^,],%49[^\n]",
                   contacts[*count].name,
                   contacts[*count].phone,
                   contacts[*count].email) == 3) {
            (*count)++;
        }
    }

    fclose(fp);
    return *count;
}