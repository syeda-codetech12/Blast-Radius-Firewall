# Blast-Radius Firewall
## Project Guide

**Project type:** Educational C simulation prototype  
**Language:** C11  
**Compiler:** GCC  
**Team:** 3 members

## 1. Project purpose

Blast-Radius Firewall is a small educational simulation that evaluates administrative commands according to how many virtual enterprise devices they may affect and how important those devices are.

The prototype demonstrates how a security layer could make a decision before a simulated administrative action is carried out.

It is designed to demonstrate:
- virtual device and administrator management;
- administrative command creation;
- blast-radius calculation;
- risk scoring;
- suspicious activity detection;
- Allow / Hold / Block decisions;
- second-administrator approval;
- emergency lockdown;
- audit history and security reports;
- simulated attack scenarios.

## 2. Strict project boundary

This is a **simulation only**. It does not connect to, intercept, or control real computers, company servers, Microsoft Intune, or any other endpoint-management platform. Device actions only update virtual records in this program.

Do not describe the prototype as a production firewall, an Intune integration, or a system that protects real enterprise devices.

## 3. Agreed technology

| Item | Decision |
|---|---|
| Core language | C |
| Language standard | C11 |
| Compiler | GCC |
| Storage | Local files |
| Maximum virtual devices | 50,000 |
| Maximum demo administrators | 20 |
| Maximum command history loaded at once | 10,000 |
| External database/services | Not used |
| Core application frameworks | Not used |

Use standard C library functions only unless the whole team approves an exception.

## 4. Required features

1. **Device management:** create and store virtual devices with ID, department, type, criticality and active status.
2. **Administrator management:** create demo administrators with roles and active status.
3. **Command management:** create, validate, save and load simulated administrative commands.
4. **Blast-radius calculation:** count active devices matching a command's target and identify the highest criticality among them.
5. **Risk scoring:** calculate a score from 0 to 100 using the agreed rules in `CONTRACTS.md`.
6. **Suspicious activity detection:** detect the agreed rapid/repeated command patterns.
7. **Security decision:** return Allow, Hold or Block using the agreed decision rules.
8. **Second approval:** validate a second, different, active and authorized administrator.
9. **Emergency lockdown:** block WIPE commands while lockdown is active.
10. **Audit and reporting:** save decisions and display activity history and summary reports.
11. **Attack simulation:** demonstrate a simulated compromised administrator attempting high-impact actions.

## 5. Out of scope

Do not add these unless all three members agree first:
- real endpoint or Intune integration;
- network packet inspection;
- real authentication, OTP delivery or password management;
- cloud services or databases;
- GUI/web dashboard;
- machine-learning models;
- encryption systems;
- unrelated features that do not support the agreed demonstration.

## 6. Architecture and source of truth

- `CONTRACTS.md` is the authoritative source for shared structures, enums, function signatures and security rules.
- `include/common.h` is the actual shared C header corresponding to the contract.
- `CLAUDE.md` gives additional working instructions to Claude Code. The same project rules apply even when another AI tool is used.
- The three `MEMBER_*_TASKS.md` files define individual ownership and tests.
- If a document and `include/common.h` ever disagree, stop and resolve the discrepancy with all three members before coding. Do not guess.

## 7. Development principles

- Build one module at a time.
- Keep functions small and beginner-friendly.
- Use the exact agreed function names, parameters and return conventions.
- Do not silently change shared structures or interfaces.
- Every member must understand and be able to explain their code.
- Test each module before integration.
- Commit work to an individual Git branch; do not work directly on `main`.
- Do not claim a feature works until it has been run and tested.

## 8. Definition of done

A feature is complete only when:
1. its agreed function signatures are implemented;
2. it compiles under the agreed GCC C11 command;
3. normal and invalid-input cases have been tested;
4. it follows the shared rules;
5. its owner can explain the code;
6. it has been committed to the member's branch and reviewed before merging.

## 9. Team decision rule

No member or AI assistant may independently expand project scope or change shared contracts. Propose the change, explain why it is needed, and get agreement from all three members before modifying the contract and implementation.
