A virtual machine in C11 that executes x86-64 assembly text (NASM syntax) directly.

## Build and run

### Linux / macOS
```bash
make
make test
./x86vm
```

### Windows (PowerShell + MinGW GCC)
```powershell
gcc -std=c11 -Wall -Wextra -Werror -O2 -Iinclude -o x86vm.exe src/main.c src/cpu.c
gcc -std=c11 -Wall -Wextra -Werror -O2 -Iinclude -o test_cpu.exe tests/test_cpu.c src/cpu.c
.\test_cpu.exe
.\x86vm.exe
```
