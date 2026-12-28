# Blast-Radius Firewall
## Shared Technical Contracts

**Version:** 1.0  
**Status:** Team baseline — all three members must review and approve before implementation  
**Language:** C11

> This document is the single source of truth for shared data structures, function names, parameters, return values and security rules. Do not let an AI assistant redesign these interfaces independently.

## 1. Shared folder and file layout

```text
Blast-Radius-Firewall/
├── PROJECT_GUIDE.md
├── CONTRACTS.md
├── CLAUDE.md
├── README.md
├── include/
│   ├── common.h
│   ├── device.h
│   ├── admin.h
│   ├── command.h
│   ├── risk.h
│   ├── security.h
│   ├── behavior.h
│   ├── approval.h
│   ├── security_controls.h
│   ├── audit.h
│   └── report.h
├── src/
│   ├── main.c
│   ├── device.c
│   ├── admin.c
│   ├── command.c
│   ├── risk.c
│   ├── security.c
│   ├── behavior.c
│   ├── approval.c
│   ├── security_controls.c
│   ├── audit.c
│   └── report.c
├── data/
├── tests/
└── docs/
    ├── MEMBER_1_TASKS.md
    ├── MEMBER_2_TASKS.md
    └── MEMBER_3_TASKS.md
```

Header files belong in `include/`; implementations belong in `src/`. Do not put `.c` files inside `include/`.

## 2. Constants and shared data types

The actual header file is `include/common.h`. All modules must include it when they use shared types.

```c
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
    int active;                 /* 1 = active, 0 = inactive */
} Device;

typedef struct {
    int admin_id;
    char name[50];
    AdminRole role;
    int active;                 /* 1 = active, 0 = inactive */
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
    int approver_id;            /* -1 when no second approver was used */
    CommandType command_type;
    int affected_devices;
    double risk_score;          /* 0..100; -1 means invalid/unavailable */
    int suspicious;             /* 1 = suspicious, 0 = not suspicious */
    int approval_granted;       /* 1 = valid approval, 0 = no valid approval */
    SecurityDecision decision;
    time_t timestamp;
} AuditEvent;

#endif
```

### Structure meaning

- `Device`: one virtual endpoint. `active` determines whether it is included in blast-radius matching.
- `Admin`: one demo administrator and their role.
- `Command`: one requested simulated action. It describes a target selector rather than storing up to 50,000 device IDs.
- `AuditEvent`: the recorded result after the command has been evaluated.

### Target selector rules

| `target_mode` | Meaning of `target_value` |
|---|---|
| `TARGET_ALL` | Ignored; all active devices |
| `TARGET_DEPARTMENT` | Department ID |
| `TARGET_DEVICE_TYPE` | A `DeviceType` value |
| `TARGET_CRITICALITY` | A `Criticality` value |
| `TARGET_SINGLE_DEVICE` | Device ID |

Only active devices are counted as affected. If no active device matches, command validation must fail.

## 3. Header/source rule

- `.h` files contain declarations and shared type definitions.
- `.c` files contain function implementations.
- Each `.c` file includes its matching header.
- Headers that need shared structures include `common.h`.
- Use include guards in every header.
- Do not define global variables in headers.

## 4. Function contracts

All functions below must use the exact names and signatures. Return conventions are part of the contract.

### Member 1 — Core Security Engine

**Files:** `include/risk.h`, `src/risk.c`, `include/security.h`, `src/security.c`

`risk.h`:

```c
#ifndef RISK_H
#define RISK_H

#include "common.h"

int calculate_blast_radius(
    const Device devices[],
    int device_count,
    const Command *cmd,
    int *affected_count,
    Criticality *highest_criticality
);

double calculate_risk_score(
    CommandType type,
    int affected_count,
    Criticality highest_criticality,
    int suspicious
);

#endif
```

`security.h`:

```c
#ifndef SECURITY_H
#define SECURITY_H

#include "common.h"

SecurityDecision evaluate_command(
    double risk_score,
    int suspicious,
    int lockdown_active,
    CommandType type,
    int second_approval_granted
);

#endif
```

**Return and output rules**
- `calculate_blast_radius`: returns `1` on a valid calculation, `0` on invalid input. Writes the number of matching active devices to `*affected_count` and the highest matching criticality to `*highest_criticality`. For zero matches, writes `0` and `LOW`; the command validation layer is responsible for rejecting zero-match commands.
- `calculate_risk_score`: returns a score from `0.0` to `100.0`; returns `-1.0` for invalid input.
- `evaluate_command`: returns exactly `ALLOW`, `HOLD` or `BLOCK`. Invalid inputs must fail safely by returning `BLOCK`.

### Member 2 — Device, Admin, Command and Audit Storage

**Files:** `device.h/.c`, `admin.h/.c`, `command.h/.c`, `audit.h/.c`

`device.h`:

```c
#ifndef DEVICE_H
#define DEVICE_H

#include "common.h"

int initialize_devices(Device devices[], int count);
int save_devices(const Device devices[], int count, const char *filename);
int load_devices(Device devices[], int capacity, const char *filename);
int find_device_by_id(const Device devices[], int count, int device_id);

#endif
```

`admin.h`:

```c
#ifndef ADMIN_H
#define ADMIN_H

#include "common.h"

int initialize_admins(Admin admins[], int capacity);
int save_admins(const Admin admins[], int count, const char *filename);
int load_admins(Admin admins[], int capacity, const char *filename);
int find_admin_by_id(const Admin admins[], int count, int admin_id);

#endif
```

`command.h`:

```c
#ifndef COMMAND_H
#define COMMAND_H

#include "common.h"

int create_command(
    Command *cmd,
    int command_id,
    int admin_id,
    CommandType type,
    TargetMode target_mode,
    int target_value
);

int validate_command(
    const Command *cmd,
    const Device devices[],
    int device_count
);

int save_command(const Command *cmd, const char *filename);
int load_commands(Command commands[], int capacity, const char *filename);

#endif
```

`audit.h`:

```c
#ifndef AUDIT_H
#define AUDIT_H

#include "common.h"

int save_audit_event(const AuditEvent *event, const char *filename);
int load_audit_events(AuditEvent events[], int capacity, const char *filename);

#endif
```

**Return rules**
- `initialize_devices` / `initialize_admins`: return number initialized; return `-1` for invalid input.
- `save_*`: return `1` on success, `0` on failure. Save functions append records for commands and audit events; device/admin save functions write the current complete list (overwrite the file).
- `load_*`: return number of records loaded; return `-1` on error. Do not write beyond `capacity`.
- `find_*`: return array index if found, otherwise `-1`.
- `create_command`: return `1` on success, `0` on invalid input. Set `created_at` using `time(NULL)`.
- `validate_command`: return `1` if the admin-independent command fields and target are valid and at least one active target device matches; otherwise `0`. Checking that the submitting admin exists/has permission is done by the main workflow using the admin functions.

### Member 3 — Monitoring and Security Controls

**Files:** `behavior.h/.c`, `approval.h/.c`, `security_controls.h/.c`, `report.h/.c`

`behavior.h`:

```c
#ifndef BEHAVIOR_H
#define BEHAVIOR_H

#include "common.h"

int detect_suspicious_activity(
    const Command commands[],
    int command_count,
    const Command *new_command
);

#endif
```

`approval.h`:

```c
#ifndef APPROVAL_H
#define APPROVAL_H

#include "common.h"

int validate_second_approval(
    const Admin admins[],
    int admin_count,
    int requester_admin_id,
    int approver_admin_id
);

#endif
```

`security_controls.h`:

```c
#ifndef SECURITY_CONTROLS_H
#define SECURITY_CONTROLS_H

void activate_lockdown(void);
void deactivate_lockdown(void);
int is_lockdown_active(void);

#endif
```

`report.h`:

```c
#ifndef REPORT_H
#define REPORT_H

#include "common.h"

int display_activity_history(const AuditEvent events[], int count);
int generate_security_report(const AuditEvent events[], int count);

#endif
```

**Return rules**
- `detect_suspicious_activity`: returns `1` if suspicious, `0` if not suspicious; invalid input returns `0`.
- `validate_second_approval`: returns `1` only if the approver exists, is active, has `SECURITY_ADMIN` or `SUPER_ADMIN` role, and is not the requester; otherwise `0`.
- `activate_lockdown` / `deactivate_lockdown`: change the in-memory lockdown state. `is_lockdown_active` returns `1` or `0`.
- Report functions: return `1` on successful display/generation, `0` on invalid input.

**Approval limitation:** this is a demo confirmation by a second authorized admin. Do not implement or claim real OTP, password security, or production authentication.

## 5. Suspicious activity thresholds

Use these initial demonstration rules:
- Five or more commands from the same administrator within 60 seconds; OR
- Three or more `WIPE` or `LOCK` commands from the same administrator within five minutes.

Use the `created_at` timestamps. These are prototype thresholds, not universal security standards. The command history passed to the function should include the relevant earlier commands; the new command is evaluated along with that history.

## 6. Risk scoring rules

Start with the affected-device band, add the applicable criticality and command points, add suspicious points if applicable, then cap the result at 100.

| Factor | Points |
|---|---:|
| 1–5 affected devices | 5 |
| 6–50 affected devices | 15 |
| 51–500 affected devices | 30 |
| 501–5,000 affected devices | 45 |
| More than 5,000 affected devices | 60 |
| At least one HIGH device | +10 |
| At least one CRITICAL device | +20 instead of +10 |
| WIPE command | +20 |
| UPDATE command | +10 |
| RESTART or LOCK command | +5 |
| Suspicious activity | +15 |

Rules:
- A CRITICAL device adds +20, not +10 +20.
- `MEDIUM` and `LOW` add no criticality points.
- Zero affected devices is invalid for command processing.
- The score must be capped at 100.
- These values are fixed for the prototype unless all three members approve a change.

## 7. Security decision rules

Apply these rules in this priority order:

| Priority | Condition | Result |
|---:|---|---|
| 1 | Invalid input or invalid risk score | `BLOCK` |
| 2 | `WIPE` while lockdown is active | `BLOCK` |
| 3 | Risk score is 80 or higher | `BLOCK` |
| 4 | Risk is 50–79 and no valid second approval | `HOLD` |
| 5 | Suspicious activity and no valid second approval | `HOLD` |
| 6 | No Block/Hold condition remains | `ALLOW` |

A valid second approval can clear a `HOLD`, but can **never** override a `BLOCK`. The main workflow must re-call `evaluate_command` after approval, passing `second_approval_granted = 1`. A command that remains subject to a Block condition stays blocked.

## 8. Main processing sequence

The integration owner coordinates `main.c`. The intended sequence is:

1. Create/verify the `data/` directory and load or initialize devices/admins.
2. Receive a simulated command.
3. Validate the command and submitting administrator.
4. Load command history and check suspicious activity.
5. Calculate blast radius.
6. Calculate risk score.
7. Read lockdown state.
8. Call `evaluate_command`.
9. If result is `HOLD`, request a second administrator and validate them.
10. If valid, call `evaluate_command` again with approval granted.
11. Simulate the action only if final result is `ALLOW`.
12. Create and save an `AuditEvent` for the final outcome.
13. Display the result; allow the user to view reports/history.

**Simulation only:** when allowed, update virtual `Device` records in memory and save them. Never perform real operating-system or network actions.

## 9. Audit ownership

Member 2 owns `audit.h` and `audit.c` and implements only persistence:
- `save_audit_event`
- `load_audit_events`

Member 3 owns reporting through `report.h` and `report.c` and uses Member 2's load function. Do not split ownership of the same source file.

## 10. File ownership

| Files | Owner |
|---|---|
| `include/common.h` | Shared; changes require agreement |
| `device.h/.c`, `admin.h/.c`, `command.h/.c`, `audit.h/.c` | Member 2 |
| `risk.h/.c`, `security.h/.c`, `main.c` integration | Member 1 coordinates |
| `behavior.h/.c`, `approval.h/.c`, `security_controls.h/.c`, `report.h/.c` | Member 3 |

All members help with integration and final testing. Member 1 coordinates integration but does not unilaterally own other members' modules.

## 11. Mandatory team rules

1. Do not change `common.h` independently.
2. Do not rename functions or change signatures.
3. Do not add features outside the approved scope.
4. Do not edit another member's module without discussion.
5. Keep one owner per source/header pair.
6. Compile and test your module before requesting a merge.
7. Use Git branches and Pull Requests; do not commit directly to `main`.
8. Explain and document any bug or contract issue before proposing a change.
9. Never accept AI-generated code without reviewing, compiling and understanding it.

## 12. Compilation

Run from the project root:

```bash
gcc -std=c11 -Wall -Wextra -pedantic -Iinclude src/*.c -o blast_radius_firewall
```

The `-Iinclude` option tells GCC where to find header files. `src/*.c` compiles all C source files in `src/`. The `-o` option names the output executable.

On Windows, GCC may create `blast_radius_firewall.exe`. Create the `data` directory before running the program. The program must handle missing data files gracefully (for example, initialize demo data or report a clear error).

## 13. Team approval

Before coding, all three members should read this document and approve:
- shared `common.h`;
- all function signatures and return conventions;
- risk scoring and decision rules;
- module ownership;
- simulation-only scope.

If anything needs to change, agree first, update this document and `include/common.h` together, and only then continue.
