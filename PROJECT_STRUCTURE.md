## COMPLETE PROJECT FOLDER STRUCTURE

Our project is named **Blast Radius Firewall**.

The final project must follow this exact folder structure. Create only the files assigned to your team member. Do not create or modify files assigned to other members.

```text
Blast-Radius-Firewall/
│
├── PROJECT_GUIDE.md
├── CONTRACTS.md
├── CLAUDE.md
├── README.md
│
├── include/
│   ├── common.h
│   ├── risk.h
│   ├── security.h
│   ├── device.h
│   ├── admin.h
│   ├── command.h
│   ├── audit.h
│   ├── behavior.h
│   ├── approval.h
│   ├── security_controls.h
│   └── report.h
│
├── src/
│   ├── main.c
│   ├── risk.c
│   ├── security.c
│   ├── device.c
│   ├── admin.c
│   ├── command.c
│   ├── audit.c
│   ├── behavior.c
│   ├── approval.c
│   ├── security_controls.c
│   └── report.c
│
├── data/
│
├── tests/
│
└── docs/
    ├── MEMBER_1_TASKS.md
    ├── MEMBER_2_TASKS.md
    └── MEMBER_3_TASKS.md
```

### Folder and File Instructions

- `include/`: Contains all header files (`.h`).
- `src/`: Contains all C source files (`.c`).
- `data/`: Stores simulated device, admin, command and audit data.
- `tests/`: Contains testing files and test cases.
- `docs/`: Contains project documentation and individual member tasks.
- `common.h`: Shared definitions and structures. Do not change it independently.

### Important Rules

1. Maintain the exact folder and file names shown above.
2. Do not rename existing files or folders.
3. Do not create duplicate files.
4. Do not modify `common.h` or `CONTRACTS.md` without team approval.
5. Create only your assigned `.h` and `.c` files.
6. Do not overwrite another member's work.
7. All modules must follow the function declarations and data structures defined in `CONTRACTS.md`.
8. The final project must compile together using:

```bash
gcc -std=c11 -Wall -Wextra -pedantic -Iinclude src/*.c -o blast_radius_firewall
```

**Note:** This is the final target structure. Some files will be created by individual team members during development. Do not create empty placeholder files for another member's assigned work.
