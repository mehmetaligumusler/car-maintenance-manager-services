## Project Design and Architecture

### Overview

The Car Maintenance Manager is built using a modular C/C++ architecture with CMake build system. The application follows a layered design pattern separating concerns into distinct modules.

### System Architecture

```
┌─────────────────────────────────────────────────────────────┐
│                    Application Layer                        │
│                  (carmaintenanceapp)                        │
├─────────────────────────────────────────────────────────────┤
│                    Business Logic Layer                     │
│                    (carmaintenance)                         │
│  ┌──────────┐ ┌──────────┐ ┌──────────┐ ┌──────────┐        │
│  │ Service  │ │Reminders │ │ Expense  │ │Diagnostic│        │
│  │ History  │ │          │ │ Logging  │ │  Tools   │        │
│  └──────────┘ └──────────┘ └──────────┘ └──────────┘        │
│  ┌──────────┐ ┌──────────┐ ┌──────────┐                     │
│  │Component │ │  Fuel    │ │   User   │                     │
│  │ Status   │ │Efficiency│ │   Auth   │                     │
│  └──────────┘ └──────────┘ └──────────┘                     │
├─────────────────────────────────────────────────────────────┤
│                     Utility Layer                           │
│  ┌──────────┐ ┌──────────┐ ┌──────────┐ ┌──────────┐        │
│  │  Crypto  │ │   RASP   │ │  Secure  │ │  Code    │        │
│  │          │ │          │ │  Memory  │ │Obfuscate │        │
│  └──────────┘ └──────────┘ └──────────┘ └──────────┘        │
│  ┌──────────┐ ┌──────────┐ ┌──────────┐ ┌──────────┐        │
│  │ Hardware │ │  Device  │ │ Storage  │ │  Secure  │        │
│  │ Security │ │ Security │ │Encryption│ │  Comm    │        │
│  └──────────┘ └──────────┘ └──────────┘ └──────────┘        │
├─────────────────────────────────────────────────────────────┤
│                     Data Layer                              │
│           ┌──────────────────────────┐                      │
│           │   SQLite Database        │                      │
│           │  (Encrypted Storage)     │                      │
│           └──────────────────────────┘                      │
└─────────────────────────────────────────────────────────────┘
```

### Module Description

| Module | Description |
|--------|-------------|
| **carmaintenanceapp** | Main application entry point and UI |
| **carmaintenance** | Core business logic for vehicle maintenance |
| **utility** | Security, cryptography, and helper functions |

### Data Structures Used

- **B+ Tree**: Service history management for efficient retrieval
- **Min Heap**: Maintenance reminders prioritized by date
- **Linked List**: Dynamic expense tracking
- **Hash Table**: Fast lookup operations
- **XOR Linked List**: Memory-efficient component history

### Security Architecture

See [Security Documentation](security.md) for detailed security implementation.

### Build System

- **CMake**: Cross-platform build configuration
- **Visual Studio 2022**: Windows development
- **GCC/G++**: Linux/WSL development
- **Google Test**: Unit testing framework
