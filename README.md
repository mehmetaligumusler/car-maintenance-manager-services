# Car Maintenance Manager Services Application

## Overview

The Car Maintenance Manager application is a software tool designed to assist users in cataloging and managing their car maintenance records. With this application, users can organize vehicle maintenance logs, set up reminders for future services, manage expenses, and monitor diagnostics, promoting effective vehicle care.

## Platforms

- ![Ubuntu badge](assets/badge-ubuntu.svg)
- ![macOS badge](assets/badge-macos.svg)
- ![Windows badge](assets/badge-windows.svg)

## Test Coverage

| Coverage Type | Windows OS                                                         | Linux OS (WSL-Ubuntu 20.04)                                          |
| ------------- | ------------------------------------------------------------------ | -------------------------------------------------------------------- |
| Line Based    | ![Line Coverage](assets/codecoveragelibwin/badge_linecoverage.svg) | ![Line Coverage](assets/codecoverageliblinux/badge_linecoverage.svg) |

### Documentation Coverage Ratios

|                    | Windows OS                                                        | Linux OS (WSL-Ubuntu 20.04)                                         |
| ------------------ | ----------------------------------------------------------------- | ------------------------------------------------------------------- |
| **Coverage Ratio** | ![Line Coverage](assets/doccoveragelibwin/badge_linecoverage.svg) | ![Line Coverage](assets/doccoverageliblinux/badge_linecoverage.svg) |

## Project Description

CE205, Final - Car Maintenance Application with Advanced Security Features

### Security Features

This application implements comprehensive security measures including:

#### 🛡️ Code Hardening (Code Obfuscation)
- **Opaque Loops**: Complex loop structures resistant to static analysis
- **MBA Obfuscation**: Mixed Boolean-Arithmetic operations hiding arithmetic
- **String Obfuscation**: Runtime XOR encoding/decoding of sensitive strings
- **Control Flow Flattening**: State machine-based control flow
- **Dead Code Insertion**: Fake branches and unreachable code paths
- **Function Call Hiding**: Obfuscated function pointers
- **Return Value Obfuscation**: Hidden return values and exit points
- **Logging Control**: Automatic logging disablement in release builds

#### 🔐 RASP (Runtime Application Self-Protection)
- **Checksum Verification**: CRC32-based code integrity checks
- **Debugger Detection**: Multi-technique debugger presence detection
  - Windows: IsDebuggerPresent, CheckRemoteDebuggerPresent, NtQueryInformationProcess
  - Linux: /proc/self/status, ptrace checks
- **Anti-Debugging**: Prevents debugger attachment
  - Windows: ThreadHideFromDebugger
  - Linux: PR_SET_DUMPABLE, ptrace TRACEME
- **Hook Detection**: Detects function hooking (inline, IAT)
- **Tamper Detection**: Comprehensive tampering detection and response
- **Control Flow Integrity**: Flow counter verification
- **Device Security**: Emulator/VM detection, system file verification
- **Application Hash Verification**: Binary integrity validation
- **Threat Response System**: Automated response based on threat levels

#### 📋 Security Documentation
- Complete security documentation in `docs/security.md`
- Code hardening guide in `docs/code_hardening.md`
- 40+ unit tests for RASP features in `src/tests/utility/rasp_test.cpp`

For detailed security implementation and usage, see [Security Documentation](docs/security.md)

## Installation

```
https://github.com/mehmetaligumusler/cen429-2025-2026-12-mehmetali-gumusler-cpp.git
```

## Usage

### Step-1 (Run on Windows, Can Effect on WSL)

Run 1-configure-pre-commit.bat file to copy 1-pre-commit script to .git/hooks that checkes. README.md, gitignore and doxygenfiles. Also format code with astyle tool

### Step-2 (Run on Windows, Can Effect on WSL)

If gitignore missing then you can create gitignore with 2-create-git-ignore.bat file run this file.

### Step-3 (Only Windows)

Install package managers that we will use to install applications. Run 3-install-package-manager.bat to install choco and scoop package managers

### Step-4 (Only Windows)

Run 4-install-windows-enviroment.bat to install required applications. 

### Step-5 (Only WSL)

Open powershell as admin and enter WSL then goto project folder and run 4-install-wsl-environment.sh to setup WSL environment

## Generate Development Environment

You can run 9-clean-configure-app-windows.bat to generate Visual Studio Communit Edition Project of this file. Or You can use Cmake project development with Visual Studio Community Edition

## Build, Test and Package Application on Windows

Run 7-build-app-windows.bat to build, test and generate packed binaries for your application on windows.

Also you can run 7-build-doc-windows.bat to only generate documentation and 8-build-test-windows.bat to only test application. 

## Build, Test and Package Application on WSL

Run 7-build-app-linux.sh to build, test and generate packed binaries for your application on WSL environment.

## Clean Project

You can run 9-clean-project.bat to clean project outputs. 

## Contributing

- Mehmet Ali GUMUSLER, (mehmetali_gumusler21@erdogan.edu.tr)

- Gökay DERVISOĞLU, (gokay_dervisoglu21@erdogan.edu.tr)

- Süleyman Mert ALMALI, (suleymanmert_almali21@erdogan.edu.tr)

- Ali EMRE, (ali_emre21@erdogan.edu.tr)

- Eray Burak ÇAKIR , (erayburak_cakir21@erdogan.edu.tr)

## License

This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for more information.

Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES, OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

## Dependencies

- [Doxygen](https://www.doxygen.nl/)

- [Chocolatey](https://chocolatey.org/install)

- [Scoop](https://scoop.sh/)

- [Reportgenerator ](https://reportgenerator.io/)

## Features

1. **Service History Management**  
   
   - Allows users to maintain detailed records of all vehicle services, including the ability to add, view, edit, and delete service entries. Using a B+ tree data structure ensures efficient management and retrieval of service records.

2. **Maintenance Reminders**  
   
   - Proactively notifies users of upcoming maintenance tasks, such as oil changes and tire rotations. A min heap prioritizes reminders based on their scheduled dates, ensuring timely alerts for essential tasks.

3. **Expense Logging**  
   
   - Tracks all vehicle-related expenses, giving users insights into maintenance costs. A linked list structure supports dynamic entry addition and traversal, while sparse matrices and hashing techniques efficiently manage and compute total expenses.

4. **Fuel Efficiency Tracking**  
   
   - Monitors fuel consumption to promote cost savings and environmental sustainability. Stack and queue structures facilitate efficient calculation and reporting of fuel efficiency over time.

5. **Diagnostic Tools**  
   
   - Offers comprehensive diagnostics for identifying vehicle performance issues. It uses the Knuth-Morris-Pratt algorithm for fast searches within sensor data and BFS/DFS algorithms to analyze error logs.

6. **Component Status**  
   
   - Provides real-time monitoring of vehicle component health. Strongly Connected Components (SCC) algorithms assess interconnected parts requiring maintenance, and an XOR linked list manages component history efficiently.

Each module leverages advanced data structures and algorithms, enhancing the application’s performance, reliability, and scalability in managing comprehensive vehicle maintenance data.

### Testing

Tests are Underdevelopment with Real Environment

### Support

Project can be updated according issues.
Contact me if you have any questions.

### Contact

- Mehmet Ali GUMUSLER, (mehmetali_gumusler21@erdogan.edu.tr)

- Gökay DERVISOĞLU, (gokay_dervisoglu21@erdogan.edu.tr)

- Süleyman Mert ALMALI, (suleymanmert_almali21@erdogan.edu.tr)

- Ali EMRE , (ali_emre21@erdogan.edu.tr)

- Eray Burak ÇAKIR , (erayburak_cakir21@erdogan.edu.tr)

### Instructor:

- Ugur CORUH

### Acknowledgments

- [Microsoft](https://visualstudio.microsoft.com/tr/vs/community/)

- [Github](https://github.com/)

- [Doxygen](https://www.doxygen.nl/)

## About

Car Maintenance Services is a comprehensive application designed to efficiently manage vehicle maintenance records, schedule reminders, track expenses, monitor fuel efficiency, and perform diagnostics. Developed in C and C++ with a CMake build system, it uses advanced data structures like B+ trees, min heaps, and linked lists to ensure fast data processing and reliable performance. With an intuitive GUI, SQL-based data storage, and robust backup features, this tool offers a seamless and user-friendly experience, making it invaluable for vehicle owners aiming to optimize maintenance and enhance vehicle longevity.
