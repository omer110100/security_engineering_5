$ErrorActionPreference = 'Stop'

Get-Process server -ErrorAction SilentlyContinue | Stop-Process -Force
New-Item -ItemType Directory -Force bin | Out-Null

$gcc = Get-Command gcc -ErrorAction Stop
& $gcc.Source 'src/server.c' '-o' 'bin/server.exe' '-g' '-O0' '-fno-stack-protector' '-fno-omit-frame-pointer' '-lws2_32'
& $gcc.Source 'src/timing_attack.c' '-o' 'bin/timing_attack.exe' '-g' '-O0'

Write-Host 'Build completed: bin/server.exe and bin/timing_attack.exe'
