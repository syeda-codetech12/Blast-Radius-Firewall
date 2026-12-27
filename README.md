# Blast-Radius Firewall

Educational C11 simulation prototype for evaluating the potential impact of administrative commands on virtual enterprise devices.

## Important scope note

This project simulates devices and administrative actions locally. It does not connect to or control real devices, Microsoft Intune, or enterprise servers.

## Requirements

- GCC compiler with C11 support
- Git (for team collaboration)
- Windows, Linux or macOS terminal

No database or external service is required.

## Project layout

- `include/` — shared and module header files
- `src/` — C implementations and `main.c`
- `data/` — local program data files
- `tests/` — module and integration tests
- `docs/` — individual member task sheets

Project rules and architecture are documented in `PROJECT_GUIDE.md` and `CONTRACTS.md`.

## Build

Run this command from the project root:

```bash
gcc -std=c11 -Wall -Wextra -pedantic -Iinclude src/*.c -o blast_radius_firewall
```

On Windows, GCC may produce `blast_radius_firewall.exe`.

The `-Iinclude` option tells GCC to search the `include` folder for header files. `src/*.c` includes all C source files in `src/`.

## Run

Create the `data` directory if it does not exist, then run:

**Windows PowerShell:**
```powershell
.\blast_radius_firewall.exe
```

**Linux/macOS:**
```bash
./blast_radius_firewall
```

The program should handle missing data files gracefully and explain any setup problem. Do not create real device actions; all operations are simulated.

## Team workflow

1. Agree on `CONTRACTS.md` and `include/common.h` before coding.
2. Each member works only on the files assigned in their `docs/MEMBER_*_TASKS.md`.
3. Each member creates a feature branch; do not commit directly to `main`.
4. Compile and test changes before opening a Pull Request.
5. Review and merge changes into `main`.
6. Run the full build and integrated demo after merges.

Suggested branches:
- `feature/member-1-security-engine`
- `feature/member-2-management`
- `feature/member-3-monitoring`

## Build warning

The full build command will not succeed until the project has a `main.c` and all referenced modules have been implemented. Early in development, members may compile their own module with a small temporary test program. Do not hide or ignore errors in the final integrated build.
