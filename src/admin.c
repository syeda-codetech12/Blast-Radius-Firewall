#include <stdio.h>
#include "../include/admin.h"

int initialize_admins(Admin admins[], int count) {
    if (!admins || count <= 0 || count > MAX_ADMINS) return -1;
    for (int i = 0; i < count; i++) {
        admins[i].admin_id = i + 1;
        snprintf(admins[i].name, sizeof(admins[i].name), "Admin%d", i + 1);
        admins[i].role = (AdminRole)(i % 3);
        admins[i].active = 1;
    }
    return count;
}
int save_admins(const Admin admins[], int count, const char *filename) {
    if (!admins || count < 0 || !filename) return -1;
    FILE *f = fopen(filename, "wb");
    if (!f) return -1;
    int ok = (count == 0) || (fwrite(admins, sizeof(Admin), count, f) == (size_t)count);
    fclose(f);
    return ok ? 0 : -1;
}
int load_admins(Admin admins[], int capacity, const char *filename) {
    if (!admins || capacity <= 0 || !filename) return -1;
    FILE *f = fopen(filename, "rb");
    if (!f) return -1;
    int n = (int)fread(admins, sizeof(Admin), capacity, f);
    fclose(f);
    return n;
}
int find_admin_by_id(const Admin admins[], int count, int admin_id) {
    if (!admins || count <= 0) return -1;
    for (int i = 0; i < count; i++)
        if (admins[i].admin_id == admin_id) return i;
    return -1;
}