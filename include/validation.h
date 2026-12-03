#ifndef VALIDATION_H
#define VALIDATION_H

#include "contact.h"

int validate_name(const char *name);
int validate_phone(const char *phone);
int validate_email(const char *email);
int is_duplicate_phone(const Contact contacts[], int count, const char *phone, int ignore_index);

#endif