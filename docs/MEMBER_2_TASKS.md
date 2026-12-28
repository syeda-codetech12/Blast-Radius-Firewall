# Member 2 — Development Task Sheet
## Enterprise, Administrator, Command and Audit Storage

**Assigned files:**  
`include/device.h`, `src/device.c`  
`include/admin.h`, `src/admin.c`  
`include/command.h`, `src/command.c`  
`include/audit.h`, `src/audit.c`

## 1. Read before coding
Read `PROJECT_GUIDE.md` and `CONTRACTS.md`. Use the approved `include/common.h` and exact function signatures. Do not redesign the data structures.

## 2. Your implementation tasks

### Task A — Device management
Implement the functions in `device.h`.

They must:
- initialize a requested number of virtual devices, up to `MAX_DEVICES`;
- assign unique IDs and valid department/type/criticality values;
- set active status consistently;
- save the current device array to the supplied file;
- load records without exceeding the supplied capacity;
- find a device by ID and return its array index or `-1`.

The generated data can be simple demo data. It does not need to represent a real company.

### Task B — Administrator management
Implement the functions in `admin.h`.

They must:
- initialize demo administrator records, up to `MAX_ADMINS`;
- use valid unique IDs, names and roles;
- save and load administrator records;
- find an administrator by ID.

At least one demo `SECURITY_ADMIN` or `SUPER_ADMIN` should exist so the approval workflow can be demonstrated.

### Task C — Command management
Implement the functions in `command.h`.

They must:
- create a command using the supplied command ID and administrator ID;
- validate enum values and target selector values;
- set the creation timestamp;
- validate that at least one active device matches the target;
- append submitted commands to the command file;
- load command history up to the requested capacity.

The command module validates command structure and target. The main workflow checks whether the submitting administrator exists and is active.

### Task D — Audit storage
Implement only the persistence functions in `audit.h`.

They must:
- append each final `AuditEvent` to the audit file;
- load audit events without exceeding array capacity;
- report clear failure values when a file cannot be opened or read.

Member 3 will use these functions for reports. Do not implement report display in `audit.c`.

## 3. File handling rules
- Use the filename passed to each save/load function.
- Check every `fopen()` result.
- Check read/write counts.
- Close every opened file.
- Do not write beyond array capacity.
- Use one consistent file format for each record type.
- For this prototype, binary local files are acceptable because the program reads and writes the same C structures. Document that these files are not a portable long-term data format.
- The `data/` directory must already exist; the application should show a helpful message if it cannot open a file.

## 4. Required tests
- Initialize a small device set and the maximum 50,000 devices.
- Confirm IDs are unique.
- Confirm all generated enum values are valid.
- Find an existing and a missing device.
- Save and load devices; compare counts and sample records.
- Initialize admins and confirm an authorized approver exists.
- Find an existing and missing admin.
- Create valid and invalid commands.
- Validate each target mode, including a target with no matching active device.
- Save/load command history.
- Save/load audit events.
- Test file-open failures and insufficient load capacity.

## 5. Collaboration boundaries
- You own the device, admin, command and audit-storage files listed above.
- Do not edit `common.h`, risk/security modules, behavior/approval modules or report modules.
- Tell Member 1 when your function interfaces are implemented and tested.
- Coordinate the audit record format with Member 3, but keep file ownership with you.

## 6. Completion checklist
- [ ] All device functions implemented and tested.
- [ ] All admin functions implemented and tested.
- [ ] All command functions implemented and tested.
- [ ] Audit save/load implemented and tested.
- [ ] No array capacity is exceeded.
- [ ] File errors are handled clearly.
- [ ] Code compiles with the shared GCC command once all modules exist.
- [ ] You can explain how device targeting and local persistence work.
