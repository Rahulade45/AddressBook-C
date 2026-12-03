#ifndef OPERATIONS_H
#define OPERATIONS_H

#include "contact.h"

int add_contact(Contact contacts[], int *count);
int search_contact(const Contact contacts[], int count, int search_by, const char *term, int matches[]);
int edit_contact(Contact contacts[], int count);
int delete_contact(Contact contacts[], int *count);
void list_contacts(const Contact contacts[], int count);

#endif