# Member 3 — Development Task Sheet
## Monitoring, Approval, Lockdown and Reporting

**Assigned files:**  
`include/behavior.h`, `src/behavior.c`  
`include/approval.h`, `src/approval.c`  
`include/security_controls.h`, `src/security_controls.c`  
`include/report.h`, `src/report.c`

## 1. Read before coding
Read `PROJECT_GUIDE.md` and `CONTRACTS.md`. Use the approved shared structures and exact function signatures. Do not edit Member 2's `audit.c`; call its public load function when reports need stored events.

## 2. Your implementation tasks

### Task A — Suspicious activity detection
Implement `detect_suspicious_activity()`.

Use the command history passed to the function and the new command. Detect either:
- five or more commands by the same administrator within 60 seconds; OR
- three or more WIPE or LOCK commands by the same administrator within five minutes.

Use command timestamps. These are demonstration thresholds only. Return `1` if suspicious and `0` otherwise.

### Task B — Second administrator approval
Implement `validate_second_approval()`.

Approval is valid only when:
- requester and approver IDs are different;
- the approver exists in the supplied admin array;
- the approver is active;
- the approver role is `SECURITY_ADMIN` or `SUPER_ADMIN`.

This prototype uses a separate demo administrator confirmation. Do not implement real OTP, passwords or production authentication. A valid approval does not override a Block decision; Member 1's security engine enforces that.

### Task C — Emergency lockdown
Implement:
- `activate_lockdown()`
- `deactivate_lockdown()`
- `is_lockdown_active()`

Maintain a simple in-memory lockdown state. While active, the security engine must block WIPE commands. Do not perform any real system lock or device operation.

### Task D — Activity history and reports
Implement the two functions in `report.h`.

`display_activity_history()` should display audit records in a readable format, including timestamp, command, requester, affected-device count, risk, suspicious status, approval and final decision.

`generate_security_report()` should calculate and display:
- total commands;
- number allowed, held and blocked;
- suspicious event count;
- total affected-device count.

Use the supplied `AuditEvent` array. Member 2 provides audit persistence functions; the integration code loads the array before calling your report functions.

## 3. Required tests
- Five commands by one admin inside 60 seconds trigger detection.
- Four commands inside 60 seconds do not trigger that rule.
- Three WIPE/LOCK commands inside five minutes trigger detection.
- Commands by different admins are not incorrectly combined.
- Commands outside the time window do not trigger the relevant rule.
- Valid authorized second approver is accepted.
- Inactive, missing, same-person and unauthorized approvers are rejected.
- Lockdown activates, deactivates and reports its state correctly.
- Activity history displays all supplied events.
- Report totals match a manually checked sample dataset, including zero events.

## 4. Collaboration boundaries
- You own only the behavior, approval, lockdown and report files listed above.
- Do not edit `audit.c` or `audit.h`; Member 2 owns persistence.
- Do not change security decision rules; Member 1 owns the security engine.
- Coordinate with Member 1 on the exact point where approval is requested and with Member 2 on audit record loading.

## 5. Completion checklist
- [ ] Suspicious activity detection implemented and tested.
- [ ] Second approval validation implemented and tested.
- [ ] Lockdown controls implemented and tested.
- [ ] Activity history implemented and tested.
- [ ] Security report implemented and tested.
- [ ] Code compiles with the shared GCC command once all modules exist.
- [ ] You can explain the detection thresholds, approval conditions and report calculations.
