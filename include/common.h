#ifndef COMMON_H
#define COMMON_H

#include <time.h>

#define MAX_DEVICES 50000
#define MAX_ADMINS 20
#define MAX_COMMANDS 10000

#define DEVICES_FILE "data/devices.dat"
#define ADMINS_FILE "data/admins.dat"
#define COMMANDS_FILE "data/commands.dat"
#define AUDIT_FILE "data/audit.dat"

typedef enum {
    LOW = 0,
    MEDIUM,
    HIGH,
    CRITICAL
} Criticality;

typedef enum {
    COMPUTER = 0,
    LAPTOP,
    SERVER
} DeviceType;

typedef enum {
    OPERATOR = 0,
    SECURITY_ADMIN,
    SUPER_ADMIN
} AdminRole;

typedef enum {
    RESTART = 0,
    UPDATE,
    LOCK,
    WIPE
} CommandType;

typedef enum {
    TARGET_ALL = 0,
    TARGET_DEPARTMENT,
    TARGET_DEVICE_TYPE,
    TARGET_CRITICALITY,
    TARGET_SINGLE_DEVICE
} TargetMode;

typedef enum {
    ALLOW = 0,
    HOLD,
    BLOCK
} SecurityDecision;

typedef struct {
    int device_id;
    int department_id;
    DeviceType device_type;
    Criticality criticality;
    int active;
} Device;

typedef struct {
    int admin_id;
    char name[50];
    AdminRole role;
    int active;
} Admin;

typedef struct {
    int command_id;
    int admin_id;
    CommandType type;
    TargetMode target_mode;
    int target_value;
    time_t created_at;
} Command;

typedef struct {
    int command_id;
    int admin_id;
    int approver_id;
    CommandType command_type;
    int affected_devices;
    double risk_score;
    int suspicious;
    int approval_granted;
    SecurityDecision decision;
    time_t timestamp;
} AuditEvent;

#endif
