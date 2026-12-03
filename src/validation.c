#include <ctype.h>
#include <string.h>
#include "validation.h"

int validate_name(const char *name) {
    if (name == NULL || name[0] == '\0') {
        return 0;
    }

    for (int i = 0; name[i] != '\0'; i++) {
        if (!isalpha((unsigned char)name[i]) && name[i] != ' ') {
            return 0;
        }
    }
    return 1;
}

int validate_phone(const char *phone) {
    if (phone == NULL || phone[0] == '\0') {
        return 0;
    }

    for (int i = 0; phone[i] != '\0'; i++) {
        if (!isdigit((unsigned char)phone[i])) {
            return 0;
        }
    }
    return 1;
}

int validate_email(const char *email) {
    if (email == NULL || email[0] == '\0') {
        return 0;
    }

    const char *at_pos = strchr(email, '@');
    if (at_pos == NULL || at_pos == email) {
        return 0;
    }

    if (strchr(at_pos + 1, '@') != NULL) {
        return 0; // More than one '@'
    }

    const char *dot_pos = strchr(at_pos + 1, '.');
    if (dot_pos == NULL || dot_pos == at_pos + 1 || *(dot_pos + 1) == '\0') {
        return 0; // Missing '.' after '@'
    }

    return 1;
}

int is_duplicate_phone(const Contact contacts[], int count, const char *phone, int ignore_index) {
    for (int i = 0; i < count; i++) {
        if (i == ignore_index) {
            continue;
        }
        if (strcmp(contacts[i].phone, phone) == 0) {
            return 1;
        }
    }
    return 0;
}