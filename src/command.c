#include <stdio.h>
#include <time.h>
#include "../include/command.h"
#include "../include/device.h"

/* Binary local files: same C structures are read/written.
   This is not a portable long-term data format. */

int create_command(Command *cmd, int command_id, int admin_id,
                   CommandType type, TargetMode target_mode, int target_value) {
    if (!cmd || command_id <= 0 || admin_id <= 0) return -1;
    if (type < RESTART || type > WIPE) return -1;
    if (target_mode < TARGET_ALL || target_mode > TARGET_SINGLE_DEVICE) return -1;
    cmd->command_id = command_id;
    cmd->admin_id = admin_id;
    cmd->type = type;
    cmd->target_mode = target_mode;
    cmd->target_value = target_value;
    cmd->created_at = time(NULL);
    return 0;
}
int validate_command(const Command *cmd, const Device devices[], int device_count) {
    if (!cmd || !devices || device_count <= 0) return -1;
    if (cmd->command_id <= 0 || cmd->admin_id <= 0) return -1;
    if (cmd->type < RESTART || cmd->type > WIPE) return -1;
    if (cmd->target_mode == TARGET_DEVICE_TYPE &&
        (cmd->target_value < COMPUTER || cmd->target_value > SERVER)) return -1;
    if (cmd->target_mode == TARGET_CRITICALITY &&
        (cmd->target_value < LOW || cmd->target_value > CRITICAL)) return -1;
    for (int i = 0; i < device_count; i++) {
        if (!devices[i].active) continue;
        int match = 0;
        switch (cmd->target_mode) {
            case TARGET_ALL: match = 1; break;
            case TARGET_DEPARTMENT:
                match = devices[i].department_id == cmd->target_value; break;
            case TARGET_DEVICE_TYPE:
                match = (int)devices[i].device_type == cmd->target_value; break;
            case TARGET_CRITICALITY:
                match = (int)devices[i].criticality == cmd->target_value; break;
            case TARGET_SINGLE_DEVICE:
                match = devices[i].device_id == cmd->target_value; break;
            default: return -1;
        }
        if (match) return 0;
    }
    return -1;
}
int save_command(const Command *cmd, const char *filename) {
    if (!cmd || !filename) return -1;
    FILE *f = fopen(filename, "ab");
    if (!f) return -1;
    int ok = fwrite(cmd, sizeof(Command), 1, f) == 1;
    fclose(f);
    return ok ? 0 : -1;
}
int load_commands(Command commands[], int capacity, const char *filename) {
    if (!commands || capacity <= 0 || !filename) return -1;
    FILE *f = fopen(filename, "rb");
    if (!f) return -1;
    int n = (int)fread(commands, sizeof(Command), capacity, f);
    fclose(f);
    return n;
}