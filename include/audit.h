#ifndef AUDIT_H
#define AUDIT_H

#include "common.h"

int save_audit_event(const AuditEvent *event, const char *filename);
int load_audit_events(AuditEvent events[], int capacity, const char *filename);

#endif