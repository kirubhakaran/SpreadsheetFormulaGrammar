# Building Guide

## Prerequisites

| Platform | Requirements |
|----------|--------------|
| **All** | Flex, Bison, C compiler (GCC/Clang/MSVC) |
| **macOS** | Xcode Command Line Tools |
| **Linux** | build-essential |
| **Windows** | Visual Studio or MinGW |

## Quick Build

```bash
# Using Make
make

# Using CMake
mkdir build && cd build
cmake ..
make
```

---

## macOS

### Install Prerequisites

```bash
# Install Xcode command line tools
xcode-select --install

# Install Flex and Bison via Homebrew
brew install flex bison

# Add newer Bison to PATH (Homebrew version)
export PATH="/opt/homebrew/opt/bison/bin:$PATH"
```

### Build

```bash
cd SpreadsheetFormulaGrammar

# Using Make
make

# Or using CMake
mkdir build && cd build
cmake ..
make
```

### Run

```bash
./formula_parser --test
```

---

## Linux (Ubuntu/Debian)

### Install Prerequisites

```bash
sudo apt-get update
sudo apt-get install -y flex bison gcc make cmake
```

### Build

```bash
cd SpreadsheetFormulaGrammar

# Using Make
make

# Or using CMake
mkdir build && cd build
cmake ..
make
```

### Run

```bash
./formula_parser --test
```

---

## Linux (Fedora/CentOS/RHEL)

### Install Prerequisites

```bash
sudo dnf install flex bison gcc make cmake
```

### Build

```bash
make
```

---

## Windows (Visual Studio)

### Install Prerequisites

1. Install [Visual Studio](https://visualstudio.microsoft.com/) with C++ workload
2. Install [Win flex-bison](https://github.com/lexxmark/winflexbison/releases)
3. Add win_flex and win_bison to PATH

### Build with CMake

```cmd
mkdir build
cd build
cmake .. -G "Visual Studio 17 2022"
cmake --build . --config Release
```

### Build with NMake

```cmd
REM Open Developer Command Prompt for VS
nmake /f Makefile.win
```

---

## Windows (MinGW/MSYS2)

### Install Prerequisites

```bash
# In MSYS2 terminal
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-flex mingw-w64-x86_64-bison make
```

### Build

```bash
make
```

---

## Build Options

### Makefile Targets

| Target | Description |
|--------|-------------|
| `make` or `make all` | Build the parser |
| `make clean` | Remove generated files |
| `make test` | Build and run tests |
| `make interactive` | Build and start interactive mode |
| `make help` | Show available targets |

### CMake Options

```bash
# Debug build
cmake -DCMAKE_BUILD_TYPE=Debug ..

# Release build
cmake -DCMAKE_BUILD_TYPE=Release ..

# Specify compiler
cmake -DCMAKE_C_COMPILER=clang ..
```

---

## Generated Files

After building, these files are generated:

| File | Description |
|------|-------------|
| `formula.tab.c` | Bison-generated parser |
| `formula.tab.h` | Bison-generated token definitions |
| `lex.yy.c` | Flex-generated lexer |
| `formula.output` | Bison state machine report |
| `formula_parser` | Executable (or `.exe` on Windows) |

---

## Troubleshooting

### "flex: command not found"

Install Flex:
```bash
# macOS
brew install flex

# Ubuntu/Debian
sudo apt-get install flex

# Fedora
sudo dnf install flex
```

### "bison: command not found"

Install Bison:
```bash
# macOS
brew install bison

# Ubuntu/Debian
sudo apt-get install bison

# Fedora
sudo dnf install bison
```

### macOS: Using system Bison gives errors

The system Bison on macOS is very old (2.3). Use Homebrew's version:

```bash
brew install bison
export PATH="/opt/homebrew/opt/bison/bin:$PATH"
make clean && make
```

### Windows: Flex/Bison not found

1. Download [Win flex-bison](https://github.com/lexxmark/winflexbison/releases)
2. Extract to a directory (e.g., `C:\winflexbison`)
3. Add to PATH:
   ```cmd
   set PATH=%PATH%;C:\winflexbison
   ```

### Linker errors about math functions

Ensure `-lm` is linked (Unix) or include `<math.h>` (Windows):

```bash
# Makefile
LDFLAGS = -lm
```

### Shift/Reduce conflicts warning

This is normal. The grammar has 3 expected conflicts that are resolved correctly by Bison's default behavior.

---

## Clean Build

If you have issues, try a clean build:

```bash
make clean
rm -rf cmake-build-debug build
make
```

---

## IDE Setup

### CLion

1. Open the project folder
2. CLion auto-detects CMakeLists.txt
3. Build: `Build → Build Project`
4. Run: `Run → Run 'SpreadsheetFormulaGrammar'`

### VS Code

1. Install C/C++ extension
2. Open the project folder
3. Create `.vscode/tasks.json`:

```json
{
    "version": "2.0.0",
    "tasks": [
        {
            "label": "build",
            "type": "shell",
            "command": "make",
            "group": {"kind": "build", "isDefault": true}
        },
        {
            "label": "test",
            "type": "shell",
            "command": "./formula_parser --test"
        }
    ]
}
```

4. Press `Ctrl+Shift+B` to build

### Visual Studio

1. Generate VS solution: `cmake -G "Visual Studio 17 2022" ..`
2. Open `SpreadsheetFormulaGrammar.sln`
3. Build: `Build → Build Solution`

