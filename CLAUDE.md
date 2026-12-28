# Claude Code Project Instructions

You are assisting with the Blast-Radius Firewall educational simulation, written in C11.

## Read first
Before changing code, read:
1. `PROJECT_GUIDE.md`
2. `CONTRACTS.md`
3. The relevant member task sheet in `docs/`

Treat `CONTRACTS.md` and `include/common.h` as authoritative. If they disagree, stop and report the mismatch. Do not choose one silently.

## Non-negotiable rules
- Core application must be C11 and compile with GCC.
- Use only the agreed project scope. This is a virtual simulation, not a real firewall or Intune integration.
- Do not introduce another programming language, database, cloud service, GUI, or unnecessary library.
- Keep code beginner-friendly, modular and explainable.
- Put headers in `include/` and implementations in `src/`.
- Use the exact shared structures, enum values, function names, parameters and return conventions from `CONTRACTS.md`.
- Do not modify `include/common.h`, shared function signatures, another member's files, or project architecture without explicit team approval.
- Do not invent functions or duplicate another module's responsibility.
- Do not claim code is tested unless you actually ran the relevant compiler/tests.

## Working method
1. First inspect the existing files and explain what is already present.
2. For a new task, state which files you intend to create or edit.
3. Work only on the assigned member's files.
4. Implement one small feature at a time.
5. Compile and test after each feature using the agreed command, adapting only if the project is still missing `main.c` or other modules. Do not hide missing-module errors.
6. Explain the implementation in simple language and list test results.
7. If a contract appears incomplete or impossible, stop and propose the smallest change; do not implement a private workaround.

## Compilation command

```bash
gcc -std=c11 -Wall -Wextra -pedantic -Iinclude src/*.c -o blast_radius_firewall
```

On Windows the executable may be `blast_radius_firewall.exe`.

## Safety and simulation boundary
Only update virtual device records in the program. Never run shell commands that alter real devices, wipe files, restart computers, or perform network administration. Commands named `WIPE`, `LOCK`, `RESTART` and `UPDATE` are labels for simulated actions only.

## Code quality
- Validate pointers, counts, enum ranges and file-open results.
- Avoid buffer overflows and out-of-bounds array access.
- Respect array capacities.
- Close files on every path.
- Avoid unexplained magic numbers; use agreed constants.
- Do not use unsafe input patterns such as unbounded `scanf("%s", ...)`.
- Keep comments useful and concise.
- Do not over-engineer.

## Important for AI-generated changes
Do not rewrite the whole project to solve a small task. Do not delete or rename files without approval. Before editing, summarize the planned change. After editing, list changed files, compiler output and tests run. If you cannot run GCC, say so clearly.
