# Video Script and Demonstration Checklist

## 1. Project Overview
- Open the project root and show `src`, `data`, `payloads`, `bin`, and `docs`.
- Explain that all vulnerabilities are intentionally included for the controlled academic assignment.

## 2. Build and HTTP Server
- Run `powershell.exe -ExecutionPolicy Bypass -File .\build.ps1`.
- Run `bin\server.exe http 8080`.
- Open `http://127.0.0.1:8080/`.
- Demonstrate registration and login in the browser or through curl.

## 3. Variable Overflow
- Open `bin\server.exe` in GDB or another debugger.
- Set a breakpoint at `variable_overflow_login`.
- Disassemble the function.
- Show `&data.password` and `&data.authenticated`.
- Enter `AAAAAAAAAAAAAAAAA`.
- Show that `authenticated` changes after `strcpy` and authentication succeeds.

## 4. Return Address Overwrite
- Set a breakpoint at `return_address_vulnerable`.
- Disassemble the function.
- Show `&buffer`, the saved frame pointer, and the saved return address.
- Run with `payloads/crash_payload.bin`.
- Explain the exact offset calculated from the debugger.
- Show the addresses of `win_authenticated` and `win_dump_users`.
- Explain the target address encoded in little-endian format.

## 5. Hidden Function
- Show that `dump_users` is absent from the normal menu but present in the executable.
- Redirect the vulnerable return address to `win_dump_users`.
- Show `data/users.txt` printed by `dump_users`.

## 6. Timing Attack
- Run manual checks for `s`, `se`, and `sec`.
- Explain why the delay grows with the correct prefix.
- Run `bin\timing_attack.exe` and enter `admin`.
- Show the recovered password.

## 7. Closing
- Explain that the project is vulnerable by design.
- Summarize the mitigations: bounds-checked copying, stack protection, ASLR, DEP, hashed passwords, and constant-time comparison.
