# 🚗 Car Maintenance Manager — Software Engineering Project

## 📌 Overview

This project is developed as a **term project** for the **CEN429 - Software Engineering** course. The aim is to build a comprehensive **Car Maintenance Manager** application using **C++** and **SQLite** for managing vehicle maintenance records, expenses, fuel efficiency, diagnostics, and component status tracking.

The project follows the official [CMake + CTest + Doxygen template](https://github.com/Mertalmali4/cpp-cmake-ctest-template) and is hosted under the repository:

> **Repository**: [`cen429-2025-2026-12-mehmetali-gumusler-cpp`](https://github.com/mehmetaligumusler/cen429-2025-2026-12-mehmetali-gumusler-cpp)

## 🖥️ Platforms

- ![Ubuntu badge](assets/badge-ubuntu.svg)
- ![macOS badge](assets/badge-macos.svg)
- ![Windows badge](assets/badge-windows.svg)

## ✅ Test & Documentation Coverage

| Coverage Type     | Windows OS                                                         | Linux OS (WSL-Ubuntu 20.04)                                          |
| ----------------- | ------------------------------------------------------------------ | -------------------------------------------------------------------- |
| **Line Coverage** | ![Line Coverage](assets/codecoveragelibwin/badge_linecoverage.svg) | ![Line Coverage](assets/codecoverageliblinux/badge_linecoverage.svg) |
| **Doc Coverage**  | ![Doc Coverage](assets/doccoveragelibwin/badge_linecoverage.svg)   | ![Doc Coverage](assets/doccoverageliblinux/badge_linecoverage.svg)   |

## 📦 Features

1. **User Authentication**

   - Login, Register, and Guest Mode support
   - User-based data separation
   - Password management

2. **Service History Tracking**

   - Add, update, delete, and list service records
   - Date and mileage tracking
   - Cost management and categorization

3. **Maintenance Reminders**

   - Periodic maintenance alerts
   - Date and mileage-based notifications
   - Overdue maintenance tracking

4. **Expense Logging**

   - Categorical expense tracking
   - Monthly and yearly expense reports
   - Cost analysis and summaries

5. **Fuel Efficiency Reports**

   - Fuel consumption recording
   - Efficiency calculations (L/100km)
   - Cost per kilometer analysis

6. **Diagnostic Tools**

   - Error code management
   - Performance scanning
   - Diagnostic log management

7. **Component Status Tracking**

   - Vehicle component health monitoring
   - Maintenance history for parts
   - Status notes and descriptions

8. **Security Modules**

   - Runtime data security (`runtime_data_security.cpp`)
   - Storage encryption (`storage_encryption.cpp`)
   - Transport security (`transport_security.cpp`)
   - System hardening (`hardening.cpp`)
   - Runtime Application Self-Protection (`rasp.cpp`)

## 🛠️ Technologies

- **C++11** - Main programming language
- **CMake 3.12+** - Build system
- **SQLite3** - Database management
- **Google Test** - Unit testing framework
- **OpenCppCoverage** - Code coverage (Windows)
- **Doxygen** - Code documentation
- **ReportGenerator** - Coverage reports (Windows)

## 🚀 Setup Instructions

```bash
git clone https://github.com/mehmetaligumusler/cen429-2025-2026-12-mehmetali-gumusler-cpp.git
cd cen429-2025-2026-12-mehmetali-gumusler-cpp
```

### Windows Setup

```bash
0-init-submodules.bat
1-configure-git-hooks.bat
2-create-git-ignore.bat
3-install-package-manager.bat
4-install-windows-enviroment.bat
```

### WSL (Linux) Setup

```bash
cd project-folder
chmod +x 4-install-wsl-environment.sh
./4-install-wsl-environment.sh
```

## 🧪 Build, Test & Documentation

| Task            | Windows Command            | Linux (WSL) Command           |
| --------------- | -------------------------- | ----------------------------- |
| Build & Package | `7-build-app-windows.bat`  | `7-build-app-linux.sh`        |
| Run Tests       | `8-build-test-windows.bat` | via `ctest` or test script    |
| Generate Docs   | `7-build-doc-windows.bat`  | Doxygen auto script           |
| Clean Project   | `9-clean-project.bat`      | Manual delete or `make clean` |

## 💾 Database Structure

SQLite database (`carmaintenance.db`) contains the following tables:

- `users` - User credentials and information
- `services` - Service history records
- `reminders` - Maintenance reminders
- `expenses` - Expense records by category
- `fuel_records` - Fuel consumption data
- `diagnostics` - Diagnostic codes and errors
- `components` - Component status tracking

## 📊 Project Structure

```
cen429-2025-2026-12-mehmetali-gumusler-cpp/
├── src/
│   ├── carmaintenance/          # Main library
│   │   ├── header/              # Header files
│   │   └── src/                 # Source files
│   │       ├── *_simple.cpp     # SQLite-based modules
│   │       ├── database.cpp     # Database initialization
│   │       └── runtime_data_security.cpp  # Security modules
│   ├── carmaintenanceapp/       # Main application
│   │   └── src/
│   │       └── carmaintenanceapp_simple.cpp
│   ├── tests/                   # Unit tests
│   │   ├── utility/
│   │   └── carmaintenance/
│   └── utility/                 # Utility functions
├── build_simple/                # Build outputs
├── docs/                        # Documentation
├── assets/                      # Images and badges
└── 7-build-app-windows.bat      # Windows build script
```

## ⚠️ Important Notes

### Folder Names

⚠️ **WARNING:** The following folder names are hardcoded in build scripts, do not change:

- `build_simple/` - Build outputs
- `src/carmaintenance/` - Main library
- `src/carmaintenanceapp/` - Main application
- `docs/` - Documentation

### Security

- Passwords are currently stored in plain text (to be improved)
- Prepared statements are used for SQL injection protection
- Password hashing should be added for production use

## 👨‍💻 Contributors

- **Mehmet Ali GÜMÜŞLER** – [mehmetali_gumusler21@erdogan.edu.tr](mailto:mehmetali_gumusler21@erdogan.edu.tr)
- **Gökay DERVİŞOĞLU** – [gokay_dervisoglu21@erdogan.edu.tr](mailto:gokay_dervisoglu21@erdogan.edu.tr)
- **Süleyman Mert ALMALI** – [suleymanmert_almali21@erdogan.edu.tr](mailto:suleymanmert_almali21@erdogan.edu.tr)
- **Ali EMRE** – [ali_emre21@erdogan.edu.tr](mailto:ali_emre21@erdogan.edu.tr)
- **Eray Burak ÇAKIR** – [erayburak_cakir21@erdogan.edu.tr](mailto:erayburak_cakir21@erdogan.edu.tr)

## 📚 Instructor

- **Asst. Prof. Dr. Uğur ÇORUH**  
  📧 [ugur.coruh@erdogan.edu.tr](mailto:ugur.coruh@erdogan.edu.tr)

## 📜 License

This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for full details.

## 🙏 Acknowledgments

- [Visual Studio Community](https://visualstudio.microsoft.com/)
- [GitHub](https://github.com/)
- [Doxygen](https://www.doxygen.nl/)
- [SQLite](https://www.sqlite.org/)
- [CMake](https://cmake.org/)
- [Google Test](https://github.com/google/googletest)
- [OpenCppCoverage](https://github.com/OpenCppCoverage/OpenCppCoverage)

## 📚 Additional Documentation

- **Architecture:** `docs/architecture.md`
- **Developer Guide:** `docs/developers.md`
- **Security:** `docs/security.md`
- **Project Plan:** `docs/project_plan.md`

Doxygen documentation: `docs/doxygenlibwin/index.html`

---

<p align="center">
  <strong>⭐ If you liked this project, please consider giving it a star on GitHub! ⭐</strong>
</p>

<p align="center">
  <sub>Made with ❤️ by RTEÜ Computer Engineering Students</sub>
</p>

---

**Last Update:** November 2025  
**Course:** CEN429 - Software Engineering Project  
**Academic Year:** 2025-2026
