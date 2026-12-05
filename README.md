# Security Engineering - Assignment 5

C-only vulnerable login system with HTTP interface and debugger demonstrations.

## Requirements

- Windows or Linux
- GCC
- Windows: MinGW/MSYS2 GCC and `ws2_32`
- Optional debugger: GDB or VS Code debugger

## Build

Windows:

```powershell
powershell.exe -ExecutionPolicy Bypass -File .\build.ps1
```

Linux or MSYS2 shell:

```bash
make
```

The Windows build creates `bin/server.exe` and `bin/timing_attack.exe`. The Linux build creates `bin/server` and `bin/timing_attack`.

## Run the HTTP Server

Windows:

```powershell
.\bin\server.exe http 8080
```

Linux:

```bash
./bin/server http 8080
```

Open `http://127.0.0.1:8080/`.

Endpoints:

- `POST /register` with `username` and `password`
- `POST /login` with `username` and `password`
- `POST /timing` with `username` and `guess`
- `POST /variable-overflow` with `input`
- `GET /dump`

Test with curl:

```powershell
curl.exe -X POST -d "username=student&password=pass123" http://127.0.0.1:8080/register
curl.exe -X POST -d "username=admin&password=secret" http://127.0.0.1:8080/login
curl.exe -X POST -d "username=admin&guess=sec" http://127.0.0.1:8080/timing
curl.exe -X POST -d "input=AAAAAAAAAAAAAAAAA" http://127.0.0.1:8080/variable-overflow
curl.exe http://127.0.0.1:8080/dump
```

## Console Demonstrations

Run:

```powershell
.\bin\server.exe
```

The menu provides normal login, variable overflow, return-address overwrite, timing checks, and exit. User data is in `data/users.txt`.

## Payload Files

- `payloads/variable_overflow_payload.txt`: `AAAAAAAAAAAAAAAAA`
- `payloads/crash_payload.bin`: exact 100-byte crash payload
- `payloads/return_address_payload.txt`: final-payload construction notes
- `payloads/notes.txt`: exploit notes

The final return-address payload must be calculated for the local compiler and debugger. It is not portable because ASLR and stack layout vary by system.

## Timing Attack

Windows:

```powershell
.\bin\server.exe timing admin s
.\bin\server.exe timing admin se
.\bin\server.exe timing admin sec
.\bin\timing_attack.exe
```

Enter `admin` when prompted by the timing attack program.

## Video Requirements

Use `docs/video_script.md` as the checklist. The video must show debugger breakpoints, disassembly, variable and stack layouts, payload construction, the hidden function, and timing measurements.

## Full Assignment Notes

Detailed documentation is in `docs/README.md`.
