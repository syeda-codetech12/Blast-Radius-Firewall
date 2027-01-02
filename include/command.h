#ifndef COMMAND_H
#define COMMAND_H

#include "common.h"

int create_command(Command *cmd, int command_id, int admin_id, CommandType type, TargetMode target_mode, int target_value);
int validate_command(const Command *cmd, const Device devices[], int device_count);
int save_command(const Command *cmd, const char *filename);
int load_commands(Command commands[], int capacity, const char *filename);

#endif