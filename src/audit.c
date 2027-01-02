#include <stdio.h>
#include "../include/audit.h"

int save_audit_event(const AuditEvent *event, const char *filename) {
    if (!event || !filename) return -1;
    FILE *f = fopen(filename, "ab");
    if (!f) return -1;
    int ok = fwrite(event, sizeof(AuditEvent), 1, f) == 1;
    fclose(f);
    return ok ? 0 : -1;
}
int load_audit_events(AuditEvent events[], int capacity, const char *filename) {
    if (!events || capacity <= 0 || !filename) return -1;
    FILE *f = fopen(filename, "rb");
    if (!f) return -1;
    int n = (int)fread(events, sizeof(AuditEvent), capacity, f);
    fclose(f);
    return n;
}