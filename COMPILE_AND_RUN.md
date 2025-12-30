# How to Compile and Run FinalProject.cpp

## Prerequisites
1. **C++ Compiler**: You already have `g++` installed (version 14.2.0)
2. **json.hpp**: The header file should be in the same directory as `FinalProject.cpp`

## Step-by-Step Instructions

### Method 1: Using Command Line (PowerShell or Command Prompt)

1. **Open PowerShell or Command Prompt**
   - Press `Win + X` and select "Windows PowerShell" or "Terminal"
   - Or search for "PowerShell" in the Start menu

2. **Navigate to your project directory**
   ```powershell
   cd "C:\Users\Nazih El hajj\Desktop\CV Projects"
   ```

3. **Compile the code**
   ```powershell
   g++ -std=c++17 FinalProject.cpp -o FinalProject.exe
   ```
   - `-std=c++17`: Sets the C++ standard to C++17 (required for `<filesystem>`)
   - `FinalProject.cpp`: Your source file
   - `-o FinalProject.exe`: Output executable name

4. **Run the program**
   ```powershell
   .\FinalProject.exe
   ```

### Method 2: Using a Batch File (Easiest)

Create a file named `compile_and_run.bat` in your project folder with this content:
```batch
@echo off
echo Compiling...
g++ -std=c++17 FinalProject.cpp -o FinalProject.exe
if %errorlevel% == 0 (
    echo Compilation successful!
    echo Running program...
    FinalProject.exe
) else (
    echo Compilation failed!
    pause
)
```

Then just double-click `compile_and_run.bat` to compile and run!

### Login Credentials
When the program runs, you'll need to login:
- **Username**: `admin`
- **Password**: `admin123`

## Troubleshooting

### If you get "json.hpp: No such file or directory"
Download the file manually:
```powershell
Invoke-WebRequest -Uri "https://raw.githubusercontent.com/nlohmann/json/develop/single_include/nlohmann/json.hpp" -OutFile "json.hpp"
```

### If you get "g++: command not found"
- Make sure MinGW/MSYS2 is installed and added to your PATH
- Or use Visual Studio's compiler (`cl.exe`) instead

### Alternative: Using Visual Studio
If you have Visual Studio installed:
1. Open Visual Studio
2. Create a new C++ Console Application project
3. Copy your `FinalProject.cpp` code
4. Add `json.hpp` to the project
5. Build and Run (F5)

## Quick Reference Commands

```powershell
# Compile
g++ -std=c++17 FinalProject.cpp -o FinalProject.exe

# Run
.\FinalProject.exe

# Compile and run in one line (PowerShell)
g++ -std=c++17 FinalProject.cpp -o FinalProject.exe; if ($?) { .\FinalProject.exe }
```

