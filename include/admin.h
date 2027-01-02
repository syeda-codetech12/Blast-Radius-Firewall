#ifndef ADMIN_H
#define ADMIN_H

#include "common.h"

int initialize_admins(Admin admins[], int count);
int save_admins(const Admin admins[], int count, const char *filename);
int load_admins(Admin admins[], int capacity, const char *filename);
int find_admin_by_id(const Admin admins[], int count, int admin_id);

#endif