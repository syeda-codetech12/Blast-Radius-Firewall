# Member 1 — Development Task Sheet
## Core Security Engine and Integration Coordinator

**Primary modules:** Blast radius, risk score, security decision  
**Assigned files:** `include/risk.h`, `src/risk.c`, `include/security.h`, `src/security.c`  
**Integration coordination:** `src/main.c`

## 1. Read before coding
Read `PROJECT_GUIDE.md` and `CONTRACTS.md`. Use `include/common.h` exactly as approved. Do not change shared structures or function signatures independently.

## 2. Your implementation tasks

### Task A — Blast-radius calculation
Implement `calculate_blast_radius()`.

It must:
- validate pointers and `device_count`;
- inspect only active devices;
- match devices according to `target_mode`;
- support all five target modes;
- count matching devices;
- identify the highest criticality among matching devices;
- return `1` on a valid calculation and `0` on invalid input.

Test all target modes, including no-match cases.

### Task B — Risk scoring
Implement `calculate_risk_score()` exactly according to the points table in `CONTRACTS.md`.

It must:
- use the affected-device count band;
- apply the highest-criticality points;
- apply command-type points;
- add suspicious-activity points;
- cap the score at 100;
- return `-1.0` for invalid input.

Do not invent alternative thresholds or formulas.

### Task C — Security decision
Implement `evaluate_command()` using the exact priority order in `CONTRACTS.md`.

It must:
- block invalid scores safely;
- block WIPE during lockdown;
- block risk scores of 80 or higher;
- hold risk scores of 50–79 unless valid second approval is supplied;
- hold suspicious commands unless valid second approval is supplied;
- allow only when no Block/Hold condition remains.

A second approval must never override a Block condition.

### Task D — Main integration coordination
Coordinate the connection of all modules through `main.c` after members' functions are available.

The main workflow must follow the processing sequence in `CONTRACTS.md`. Do not write replacement versions of teammates' modules. Ask the owner to fix their own module or agree on a change together.

## 3. Required tests

- Blast radius for one matching device.
- Blast radius for 50, 5,000 and 50,000 matching devices.
- Inactive devices are not counted.
- Each target mode selects the correct devices.
- No-match target is rejected by command validation.
- Risk score for each command type.
- HIGH and CRITICAL criticality scoring.
- Suspicious score addition and 100-point cap.
- Risk below 50 gives ALLOW when not suspicious.
- Risk 50–79 gives HOLD without approval.
- Risk 80+ gives BLOCK even with approval.
- WIPE during lockdown gives BLOCK even with approval.
- Invalid risk input gives BLOCK.

## 4. Collaboration boundaries
- You coordinate `main.c`; agree with the team before changing shared interfaces.
- Do not edit Member 2's or Member 3's implementation files without agreement.
- Ask Member 2 for device/admin/command/audit persistence functions.
- Ask Member 3 for behavior detection, approval validation and lockdown functions.
- Help all members test the integrated application.

## 5. Completion checklist
- [ ] `risk.c` implements both agreed risk functions.
- [ ] `security.c` implements the agreed decision function.
- [ ] All required tests pass.
- [ ] Code compiles with the shared GCC command once all modules exist.
- [ ] Main integration follows the agreed sequence.
- [ ] You can explain blast radius, risk scoring and decision priorities in your own words.
