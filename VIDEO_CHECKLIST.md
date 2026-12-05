# Video Demonstration Checklist

## Required opening
- Display the project structure.
- Run `build.ps1` or `make`.
- Explain that the server intentionally contains three vulnerabilities for academic use in an isolated environment.

## HTTP system
- Start `bin/server.exe http 8080`.
- Open `http://127.0.0.1:8080/`.
- Demonstrate registration with curl or the browser.
- Demonstrate successful login.
- Demonstrate rejected login.
- Show `data/users.txt` and explain plain-text storage.
- Call `/dump` as the hidden debug function.

## Variable overflow
- Open `bin/server.exe` in a debugger and set a breakpoint at `variable_overflow_login`.
- Disassemble it and show the struct layout.
- Show `&data.password` and `&data.authenticated` before input.
- Enter `AAAAAAAAAAAAAAAAA`.
- Stop after `strcpy` and show the authenticated field changed.
- Continue and show authentication succeeds without a real password.

## Return address overwrite
- Set a breakpoint at `return_address_vulnerable`.
- Disassemble it.
- Show `buffer`, saved frame pointer, and saved return address.
- Read 100 bytes from `payloads/crash_payload.bin` and explain the crash.
- Calculate the exact padding by inspecting the debugger and payload length.
- Print `win_authenticated` or `win_dump_users` addresses.
- Build a payload in little-endian for the target architecture.
- Explain and demonstrate the final payload flow.
- Redirect execution to `win_dump_users` to show the hidden function.

## Timing attack
- Run manual commands: `server.exe timing admin s`, `se`, and `sec`.
- Show response times increasing with correct prefix length.
- Run `timing_attack.exe` and enter `admin`.
- Show the recovered prefix and final password.

## End
- Explain mitigations: bounds checking, secure copy APIs, stack canaries, ASLR, DEP, safe stacks, constant-time comparison, password hashing, and least privilege.
