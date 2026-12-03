#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include "contact.h"

int save_contacts(const Contact contacts[], int count, const char *filename);
int load_contacts(Contact contacts[], int *count, const char *filename);

#endif