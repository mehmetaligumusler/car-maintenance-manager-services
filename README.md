[![CMake Build Matrix](https://github.com/mehmetaligumusler/cen429-2025-2026-12-mehmetali-gumusler-cpp/actions/workflows/cpp6.yml/badge.svg)](https://github.com/mehmetaligumusler/cen429-2025-2026-12-mehmetali-gumusler-cpp/actions/workflows/cpp6.yml)
 # Car Maintenance Manager Services Application

## Overview

The Car Maintenance Manager application is a software tool designed to assist users in cataloging and managing their car maintenance records. With this application, users can organize vehicle maintenance logs, set up reminders for future services, manage expenses, and monitor diagnostics, promoting effective vehicle care.

## Platforms

- ![Ubuntu badge](assets/badge-ubuntu.svg)
- ![macOS badge](assets/badge-macos.svg)
- ![Windows badge](assets/badge-windows.svg)

## Test Coverage

| Coverage Type | Windows OS | Linux OS (WSL-Ubuntu 20.04) |
|---------------|------------|----------------------------|
| Line Based | ![Line Coverage](assets/codecoveragelibwin/badge_linecoverage.svg) | ![Line Coverage](assets/codecoverageliblinux/badge_linecoverage.svg) |

---

## Documentation Coverage Ratios

| | Windows OS | Linux OS (WSL-Ubuntu 20.04) |
|---|------------|----------------------------|
| **Coverage Ratio** | ![Line Coverage](assets/doccoveragelibwin/badge_linecoverage.svg) | ![Line Coverage](assets/doccoverageliblinux/badge_linecoverage.svg) |

---

## Project Description

**CEN429, Final** - Car Maintenance Application with Advanced Security Features

### Security Features

This application implements comprehensive security measures:

#### Code Hardening (Code Obfuscation)

| Technique | Description |
|-----------|-------------|
| Opaque Loops | Complex loop structures resistant to static analysis |
| MBA Obfuscation | Mixed Boolean-Arithmetic operations hiding arithmetic |
| String Obfuscation | Runtime XOR encoding/decoding of sensitive strings |
| Control Flow Flattening | State machine-based control flow |
| Dead Code Insertion | Fake branches and unreachable code paths |
| Function Call Hiding | Obfuscated function pointers |
| Return Value Obfuscation | Hidden return values and exit points |
| Logging Control | Automatic logging disablement in release builds |

#### RASP (Runtime Application Self-Protection)

| Feature | Description |
|---------|-------------|
| Checksum Verification | CRC32-based code integrity checks |
| Debugger Detection | Multi-technique debugger presence detection |
| Anti-Debugging | Prevents debugger attachment |
| Hook Detection | Detects function hooking (inline, IAT) |
| Tamper Detection | Comprehensive tampering detection and response |
| Control Flow Integrity | Flow counter verification |
| Device Security | Emulator/VM detection, system file verification |
| Application Hash | Binary integrity validation |
| Threat Response | Automated response based on threat levels |

#### Security Documentation

| Document | Location |
|----------|----------|
| Security Documentation | [docs/security.md](docs/security.md) |
| Code Hardening Guide | [docs/code_hardening.md](docs/code_hardening.md) |
| RASP Unit Tests | [src/tests/utility/rasp_test.cpp](src/tests/utility/rasp_test.cpp) |

---

## Installation

```bash
git clone https://github.com/mehmetaligumusler/cen429-2025-2026-12-mehmetali-gumusler-cpp.git
cd cen429-2025-2026-12-mehmetali-gumusler-cpp
```

---

## Quick Start Guide

### Prerequisites

| Requirement | Windows | Linux/WSL |
|-------------|---------|-----------|
| Git | Required | Required |
| CMake 3.20+ | Required | Required |
| Visual Studio 2022 | Required | Not needed |
| GCC/G++ | Not needed | Required |
| Python 3.x | Required | Required |

---

## Setup Instructions (Run in Order)

### Step 0 - Initialize Git Submodules

| # | Platform | Command | Description |
|---|----------|---------|-------------|
| 0a | Windows | `0-init-submodules.bat` | Initialize Git submodules (first time) |
| 0b | Windows | `0-update-submodules.bat` | Update submodules to latest |

### Step 1 - Configure Git Hooks

| # | Platform | Command | Description |
|---|----------|---------|-------------|
| 1 | Windows | `1-configure-git-hooks.bat` | Sets up pre-commit/pre-push hooks |

> Configures automatic code formatting with AStyle before each commit.

### Step 2 - Create .gitignore

| # | Platform | Command | Description |
|---|----------|---------|-------------|
| 2 | Windows | `2-create-git-ignore.bat` | Generates comprehensive .gitignore |

### Step 3 - Install Package Manager

| # | Platform | Command | Description |
|---|----------|---------|-------------|
| 3 | Windows | `3-install-package-manager.bat` | Installs Chocolatey and Scoop |

### Step 4 - Install Development Environment

| # | Platform | Command | Description |
|---|----------|---------|-------------|
| 4a | Windows | `4-install-windows-enviroment.bat` | Installs all required tools (CMake, Doxygen, etc.) |
| 4b | WSL/Linux | `./4-install-wsl-environment.sh` | Sets up Linux environment |

> **Note:** Run WSL script from within WSL terminal with sudo privileges.

### Step 5 - Format Code (Optional)

| # | Platform | Command | Description |
|---|----------|---------|-------------|
| 5 | Windows | `5-format-code.bat` | Formats all source code with AStyle |

### Step 6 - Download PlantUML (Optional)

| # | Platform | Command | Description |
|---|----------|---------|-------------|
| 6 | Windows | `6_download_plantuml.bat` | Downloads PlantUML for diagrams |

---

## Build Commands

### Windows Build Scripts

| # | Command | Purpose | Output |
|---|---------|---------|--------|
| 7a | `7-build-app-windows.bat` | **Full Build** - Compile + Docs + Tests + Coverage | `release_win/` |
| 7b | `7-build-doc-windows.bat` | Documentation only (Doxygen + MkDocs) | `docs/` |
| 8 | `8-build-test-windows.bat` | Run unit tests only | `build_win/` |
| 9a | `9-clean-configure-app-windows.bat` | Generate Visual Studio project | `build_win/*.sln` |
| 9b | `9-clean-project.bat` | Clean all build outputs | - |

### Linux/WSL Build Scripts

| # | Command | Purpose | Output |
|---|---------|---------|--------|
| 7 | `./7-build-app-linux.sh` | Full Build (Compile + Docs + Tests) | `release_linux/` |

---

## Build Outputs

```
release_win/
├── windows-publish-binaries.tar.gz           # Application binaries
├── windows-release-binaries.tar.gz           # Release build
├── windows-debug-binaries.tar.gz             # Debug build
├── windows-test-coverage-report.tar.gz       # Code coverage report
├── windows-lib-doc-coverage-report.tar.gz    # Library doc coverage
├── windows-test-doc-coverage-report.tar.gz   # Test doc coverage
├── windows-doxygen-lib-documentation.tar.gz  # Library API docs
├── windows-doxygen-test-documentation.tar.gz # Test API docs
└── windows-test-results-report.tar.gz        # Test results
```

---

## Features

| Feature | Description | Data Structure |
|---------|-------------|----------------|
| **Service History** | Maintain detailed records of all vehicle services | B+ Tree |
| **Maintenance Reminders** | Proactive notifications for upcoming tasks | Min Heap |
| **Expense Logging** | Track all vehicle-related expenses | Linked List + Hash |
| **Fuel Efficiency** | Monitor fuel consumption trends | Stack and Queue |
| **Diagnostic Tools** | Identify vehicle performance issues | KMP + BFS/DFS |
| **Component Status** | Real-time monitoring of component health | SCC + XOR List |

---

## Testing

| Test Suite | Count | Status |
|------------|-------|--------|
| Utility Tests | 100+ | Passing |
| CarMaintenance Tests | 268 | Passing |
| RASP Security Tests | 40+ | Passing |

> **Note:** 4 RSA tests are temporarily disabled due to long execution time (2048-bit key generation).

---

## Dependencies

| Tool | Purpose | Link |
|------|---------|------|
| CMake | Build system | [cmake.org](https://cmake.org/) |
| Doxygen | Documentation generation | [doxygen.nl](https://www.doxygen.nl/) |
| Chocolatey | Windows package manager | [chocolatey.org](https://chocolatey.org/) |
| Scoop | Windows package manager | [scoop.sh](https://scoop.sh/) |
| ReportGenerator | Coverage reports | [reportgenerator.io](https://reportgenerator.io/) |
| OpenCppCoverage | Code coverage | [OpenCppCoverage](https://github.com/OpenCppCoverage/OpenCppCoverage) |
| Google Test | Unit testing framework | [googletest](https://github.com/google/googletest) |
| SQLite | Database engine | [sqlite.org](https://www.sqlite.org/) |
| AStyle | Code formatter | [astyle.sourceforge.net](https://astyle.sourceforge.net/) |

---

## Contributing

### Team Members

| Name | Email | Role |
|------|-------|------|
| **Mehmet Ali GUMUSLER** | mehmetali_gumusler21@erdogan.edu.tr | Team Lead |
| **Gokay DERVISOGLU** | gokay_dervisoglu21@erdogan.edu.tr | Developer |
| **Suleyman Mert ALMALI** | suleymanmert_almali21@erdogan.edu.tr | Developer |
| **Ali EMRE** | ali_emre21@erdogan.edu.tr | Developer |
| **Eray Burak CAKIR** | erayburak_cakir21@erdogan.edu.tr | Developer |

### Instructor

| Name | Role |
|------|------|
| **Dr. Ugur CORUH** | Project Supervisor |

---

## License

This project is licensed under the **MIT License**. See the [LICENSE](LICENSE) file for more information.

---

## Acknowledgments

| Organization | Contribution |
|--------------|-------------|
| [Microsoft](https://visualstudio.microsoft.com/) | Visual Studio and Development Tools |
| [GitHub](https://github.com/) | Version Control and CI/CD |
| [Doxygen](https://www.doxygen.nl/) | Documentation System |
| [Recep Tayyip Erdogan University](https://www.erdogan.edu.tr/) | Academic Support |

---

## About

**Car Maintenance Services** is a comprehensive C/C++ application for vehicle maintenance management.

### Key Highlights

| Aspect | Details |
|--------|---------|
| **Architecture** | Modular design with CMake build system |
| **Storage** | SQLite database with encrypted fields |
| **Security** | RASP + Code Obfuscation protection |
| **Data Structures** | B+ Trees, Min Heaps, Linked Lists, Hash Tables |
| **Testing** | 400+ unit tests with Google Test |
| **Documentation** | Full Doxygen coverage |

