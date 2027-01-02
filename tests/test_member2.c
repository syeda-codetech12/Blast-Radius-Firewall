#include <stdio.h>
#include <string.h>
#include "../include/common.h"
#include "../include/command.h"
#include "../include/audit.h"

static int passed = 0, failed = 0;
static void check(const char *name, int ok) {
    printf("%s: %s\n", ok ? "PASS" : "FAIL", name);
    if (ok) passed++; else failed++;
}

int main(void) {
    Device devices[2];
    memset(devices, 0, sizeof(devices));
    devices[0].device_id = 1;
    devices[0].department_id = 10;
    devices[0].device_type = COMPUTER;
    devices[0].criticality = LOW;
    devices[0].active = 1;
    devices[1].device_id = 2;
    devices[1].department_id = 20;
    devices[1].device_type = SERVER;
    devices[1].criticality = CRITICAL;
    devices[1].active = 0;

    Command cmd;
    check("create valid command",
        create_command(&cmd, 1, 1, RESTART, TARGET_ALL, 0) == 0);
    check("validate TARGET_ALL with active device",
        validate_command(&cmd, devices, 2) == 0);

    create_command(&cmd, 2, 1, RESTART, TARGET_DEPARTMENT, 10);
    check("validate matching department",
        validate_command(&cmd, devices, 2) == 0);

    create_command(&cmd, 3, 1, RESTART, TARGET_DEPARTMENT, 99);
    check("reject department with no active device",
        validate_command(&cmd, devices, 2) != 0);

    create_command(&cmd, 4, 1, RESTART, TARGET_SINGLE_DEVICE, 2);
    check("reject inactive single device",
        validate_command(&cmd, devices, 2) != 0);

    create_command(&cmd, 5, 1, RESTART, TARGET_DEVICE_TYPE, SERVER);
    check("reject type with only inactive device",
        validate_command(&cmd, devices, 2) != 0);

    create_command(&cmd, 6, 1, RESTART, TARGET_CRITICALITY, LOW);
    check("validate matching criticality",
        validate_command(&cmd, devices, 2) == 0);

    check("reject invalid command id",
        create_command(&cmd, 0, 1, RESTART, TARGET_ALL, 0) != 0);
    check("reject null command",
        validate_command(NULL, devices, 2) != 0);

    remove("test_commands.bin");
    create_command(&cmd, 7, 1, RESTART, TARGET_ALL, 0);
    check("save command", save_command(&cmd, "test_commands.bin") == 0);
    Command loaded[2];
    int n = load_commands(loaded, 2, "test_commands.bin");
    check("load command", n == 1 && loaded[0].command_id == 7);
    remove("test_commands.bin");

    remove("test_audit.bin");
    AuditEvent event;
    memset(&event, 0, sizeof(event));
    event.risk_score = 0.5;
    event.suspicious = 0;
    event.approval_granted = 1;
    check("save audit event", save_audit_event(&event, "test_audit.bin") == 0);
    AuditEvent events[2];
    n = load_audit_events(events, 2, "test_audit.bin");
    check("load audit event", n == 1 && events[0].approval_granted == 1);
    remove("test_audit.bin");

    printf("\n%d passed, %d failed\n", passed, failed);
    return failed ? 1 : 0;
}