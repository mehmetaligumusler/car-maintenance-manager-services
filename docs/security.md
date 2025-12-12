# Security Documentation - Car Maintenance Application

## Table of Contents

1. [Overview](#overview)
2. [Code Hardening](#code-hardening)
3. [RASP (Runtime Application Self-Protection)](#rasp)
4. [Security Features Summary](#security-features-summary)
5. [Implementation Guide](#implementation-guide)
6. [Testing Security Features](#testing-security-features)

---

## Overview

This document describes the comprehensive security measures implemented in the Car Maintenance Application. The security architecture includes:

- **Code Hardening (Code Obfuscation)** - Protection against reverse engineering
- **RASP (Runtime Application Self-Protection)** - Runtime security monitoring and protection
- **Secure Memory Management** - Prevention of memory leaks and data exposure
- **Cryptographic Protection** - Data encryption and secure storage
- **Device Security Validation** - Detection of compromised environments

**Implementation Date**: November 2025  
**Security Level**: High (Production-Ready)  
**Applicable Standards**: OWASP Mobile Security, CWE Top 25

---

## Code Hardening

Code hardening techniques make reverse engineering and static analysis significantly more difficult. All techniques are implemented in `src/utility/header/codeObfuscation.h` and `src/utility/src/codeObfuscation.cpp`.

### 1. Opaque Loops

**Purpose**: Make loop boundaries difficult to determine statically.

**Implementation**:
```cpp
#define OBFUSCATED_LOOP(var, count) \
    for (int var = 0, _obf_limit = (count) + (OPAQUE_TRUE(count) ? 0 : 100); \
         var < _obf_limit && OPAQUE_TRUE(var); \
         var++)
```

**Usage Example**:
```cpp
OBFUSCATED_LOOP(i, strlen(key)) {
    hash = MBA_ADD(hash * 31, key[i]) % TABLE_SIZE;
    FAKE_COMPUTATION(hash);
}
```

**Applied in**:
- `user_authentication.cpp` - Hash functions, authentication loops
- `secureMemory.cpp` - Memory clearing operations
- `carmaintenancemenu.cpp` - Menu control flow
- `transmission_security.cpp` - Security initialization loops
- `service_history.cpp` - Data iteration
- `maintenance_reminders.cpp` - Reminder processing
- `expense_logging.cpp` - Expense calculations
- `fuel_efficiency.cpp` - Efficiency computations
- `diagnostic_tool.cpp` - Diagnostic operations
- `component_status.cpp` - Component checks

### 2. Opaque Predicates

**Purpose**: Create conditions that always evaluate to true/false but are hard to detect.

**Techniques**:
- `OPAQUE_TRUE(x)` - Always evaluates to true
- `OPAQUE_FALSE(x)` - Always evaluates to false
- `OPAQUE_TRUE_SYSTEM()` - System property-based predicate

**Example**:
```cpp
OBFUSCATED_IF(condition && OPAQUE_TRUE_SYSTEM()) {
    // Protected code
}
```

### 3. Mixed Boolean-Arithmetic (MBA) Obfuscation

**Purpose**: Hide arithmetic operations using Boolean algebra.

**Techniques**:
- `MBA_ADD(x, y)` - Obfuscated addition: `(x ^ y) + 2 * (x & y)`
- `MBA_SUB(x, y)` - Obfuscated subtraction
- `MBA_EQUAL(x, y)` - Obfuscated equality check

**Applied in**:
- Hash calculations
- Index computations
- Control flow decisions
- All carmaintenance source files (menu, authentication, data modules)
- Transmission security operations

### 4. String Obfuscation

**Purpose**: Hide string constants from binary analysis.

**Implementation**:
- Compile-time XOR encoding
- Runtime deobfuscation
- Automatic memory clearing after use

**Example**:
```cpp
char obfuscated[] = OBFUSCATED_STRING_4("Test", 0x42);
deobfuscate_string_runtime(obfuscated, 0x42, 4);
// Use string
secure_memzero(obfuscated, 4);
```

### 5. Control Flow Flattening

**Purpose**: Transform structured control flow into state machine.

**Implementation**:
```cpp
CONTROL_FLOW_STATE(0) {
    FLOW_CASE(0): {
        // Code block 1
        FLOW_GOTO(1);
    }
    FLOW_CASE(1): {
        // Code block 2
        FLOW_EXIT();
    }
}
```

### 6. Dead Code Insertion

**Purpose**: Insert code that never executes but appears reachable.

**Techniques**:
- `FAKE_BRANCH(code)` - Unreachable branch
- `FAKE_COMPUTATION(var)` - Pointless computation
- `DUMMY_OPERATION(x)` - Confusing operation

### 7. Function Call Hiding

**Purpose**: Hide function calls through function pointers.

**Example**:
```cpp
HIDE_FUNCTION_CALL(result, my_function, arg1, arg2);
```

### 8. Return Value Obfuscation

**Purpose**: Obfuscate return values to hide function behavior.

**Techniques**:
- `OBFUSCATE_BOOL_RETURN(value)` - For boolean returns
- `OBFUSCATE_INT_RETURN(value)` - For integer returns

### 9. Logging Control

**Purpose**: Disable all logging in release builds.

**Implementation**:
```cpp
#ifdef NDEBUG
#define SECURE_LOG(...)
#else
#define SECURE_LOG(...) fprintf(stderr, __VA_ARGS__)
#endif
```

All sensitive logging is automatically disabled in production builds.

---

## RASP (Runtime Application Self-Protection)

RASP provides runtime protection against tampering, debugging, and execution in compromised environments. All RASP features are implemented in `src/utility/header/rasp.h` and `src/utility/src/rasp.cpp`.

### Architecture

```
Application Startup
    ↓
rasp_initialize() ← Mandatory first step
    ↓
Initial Security Checks
    ├─ Debugger Detection
    ├─ Hook Detection
    └─ Device Security Check
    ↓
Application Runtime
    ├─ Periodic: rasp_perform_security_check()
    ├─ Critical Points: rasp_monitor_debugger()
    └─ Authentication: RASP checks before user operations
    ↓
Threat Detection?
    ├─ Yes → rasp_respond_to_tamper() → Log/Clear/Terminate
    └─ No → Continue execution
    ↓
Application Shutdown
    └─ rasp_shutdown() ← Cleanup
```

### 1. Checksum Verification

**Purpose**: Detect code tampering by verifying memory integrity.

**Functions**:
```cpp
uint32_t rasp_calculate_checksum(const void *data, size_t size);
RaspStatus rasp_verify_checksum(const void *data, size_t size, uint32_t expected);
RaspStatus rasp_verify_code_integrity(void);
```

**Usage**:
```cpp
// Calculate checksum of critical function
uint32_t expected = rasp_calculate_checksum(critical_function, 256);

// Later verify it hasn't changed
if (rasp_verify_checksum(critical_function, 256, expected) != RASP_STATUS_OK) {
    // Code has been modified!
    rasp_respond_to_tamper(RASP_THREAT_CRITICAL);
}
```

**Implementation**: CRC32 algorithm with obfuscated loops.

### 2. Application Hash and Signature Validation

**Purpose**: Verify the application binary hasn't been modified.

**Functions**:
```cpp
RaspStatus rasp_calculate_app_hash(uint8_t *hash_out);
RaspStatus rasp_verify_app_hash(const uint8_t *expected_hash);
RaspStatus rasp_verify_signature(void);
```

**Platform Support**:
- **Windows**: Reads module path via `GetModuleFileName()`
- **Linux**: Reads executable path from `/proc/self/exe`

### 3. Debugger Detection

**Purpose**: Detect if application is being debugged.

**Functions**:
```cpp
bool rasp_detect_debugger(void);
RaspStatus rasp_prevent_debugging(void);
RaspStatus rasp_monitor_debugger(void);
```

**Techniques - Windows**:
1. `IsDebuggerPresent()` API
2. `CheckRemoteDebuggerPresent()` API
3. `NtQueryInformationProcess()` (ProcessDebugPort)
4. Exception-based detection (`DebugBreak()`)

**Techniques - Linux**:
1. Check `/proc/self/status` for `TracerPid`
2. `ptrace(PTRACE_TRACEME)` trick
3. Process parent check

**Anti-Debugging**:
- Windows: `NtSetInformationThread(ThreadHideFromDebugger)`
- Linux: `prctl(PR_SET_DUMPABLE, 0)`

**Usage in Code**:
```cpp
// In carmaintenanceapp.cpp - Application startup
if (rasp_detect_debugger()) {
    printf("Debugger detected! Terminating...\n");
    return 1;
}

// In user_authentication.cpp - Before sensitive operations
if (rasp_monitor_debugger() != RASP_STATUS_OK) {
    rasp_respond_to_tamper(RASP_THREAT_HIGH);
    return false;
}
```

### 4. Hook Detection

**Purpose**: Detect if functions have been hooked by malware or analysis tools.

**Functions**:
```cpp
bool rasp_detect_function_hook(void *func_ptr, const uint8_t *expected_bytes, size_t num_bytes);
RaspStatus rasp_detect_hooks(void);
bool rasp_detect_iat_hook(void);
```

**Detection Methods**:
1. **Inline Hook Detection**: Check for jump instructions (0xE9, 0xEB) at function entry
2. **Push/Ret Hook**: Detect 0x68 (PUSH) followed by 0xC3 (RET)
3. **MOV Hook**: Detect unexpected MOV instructions
4. **IAT Hook**: Verify Import Address Table integrity (Windows)

**Usage**:
```cpp
// Check if critical function is hooked
if (rasp_detect_function_hook((void*)rasp_detect_debugger, NULL, 0)) {
    // Function has been hooked!
    rasp_respond_to_tamper(RASP_THREAT_CRITICAL);
}
```

### 5. Tamper Detection and Response

**Purpose**: Comprehensive tampering detection and automated response.

**Functions**:
```cpp
RaspStatus rasp_detect_tampering(void);
void rasp_respond_to_tamper(RaspThreatLevel threat_level);
bool rasp_verify_memory(const void *addr, const void *expected_data, size_t size);
```

**Tamper Checks**:
- Code integrity verification
- Debugger presence
- Hook detection
- Memory protection verification

**Response Actions** (based on threat level):

| Threat Level | Actions |
|-------------|---------|
| `RASP_THREAT_LOW` | Log event |
| `RASP_THREAT_MEDIUM` | Log + Clear sensitive data |
| `RASP_THREAT_HIGH` | Log + Clear + Alert user |
| `RASP_THREAT_CRITICAL` | All above + **Terminate application** |

**Configuration**:
```cpp
#define RASP_TAMPER_RESPONSE_ENABLED 1  // Enable response actions
#define RASP_AUTO_TERMINATE 1            // Auto-terminate on critical threats
```

### 6. Control Flow Integrity (CFI)

**Purpose**: Ensure execution follows expected paths, detect control flow hijacking.

**Functions**:
```cpp
uint32_t rasp_init_flow_counter(uint32_t section_id);
void rasp_increment_flow_counter(uint32_t *counter, uint32_t section_id);
RaspStatus rasp_verify_flow_counter(uint32_t counter, uint32_t expected, uint32_t section_id);
```

**Usage Example**:
```cpp
void critical_function() {
    uint32_t flow = rasp_init_flow_counter(0x1001);
    
    // Checkpoint 1
    rasp_increment_flow_counter(&flow, 0x1001);
    do_step1();
    
    // Checkpoint 2
    rasp_increment_flow_counter(&flow, 0x1001);
    do_step2();
    
    // Verify expected flow
    uint32_t expected = /* calculated expected value */;
    if (rasp_verify_flow_counter(flow, expected, 0x1001) != RASP_STATUS_OK) {
        // Control flow violation!
        rasp_respond_to_tamper(RASP_THREAT_CRITICAL);
    }
}
```

### 7. Device Security Detection

**Purpose**: Detect if running on compromised or analysis device.

**Functions**:
```cpp
RaspStatus rasp_detect_insecure_device(void);
bool rasp_detect_emulator(void);
bool rasp_verify_system_files(void);
```

**Emulator/VM Detection - Windows**:
- Check for VMware DLLs (`vmGuestLib.dll`)
- Check for VirtualBox DLLs (`VBoxHook.dll`)
- CPUID hypervisor bit check

**Emulator/VM Detection - Linux**:
- Check `/proc/scsi/scsi` for VM signatures
- Look for VM-specific device names

### 8. Comprehensive Security Check

**Purpose**: One-stop function for all security checks.

**Function**:
```cpp
RaspStatus rasp_perform_security_check(void);
```

**Performs**:
1. Debugger monitoring
2. Hook detection
3. Tamper detection
4. Device security check

**Usage**:
```cpp
// At application startup
if (rasp_perform_security_check() != RASP_STATUS_OK) {
    printf("Security threat detected!\n");
    return 1;
}

// Periodically during runtime
void periodic_security_check() {
    static time_t last_check = 0;
    time_t now = time(NULL);
    
    if (now - last_check > 60) {  // Every 60 seconds
        rasp_perform_security_check();
        last_check = now;
    }
}
```

### 9. Obfuscated RASP Checks

**Purpose**: Make RASP checks harder to locate and bypass.

**Functions**:
```cpp
int rasp_obfuscated_check(void);
int rasp_hidden_checksum_verify(const void *data, size_t size, uint32_t expected);
```

These functions integrate code obfuscation techniques with RASP checks to make them harder to identify in binary analysis.

---

## Security Features Summary

### Defense Layers

```
┌─────────────────────────────────────────┐
│   Application Layer                     │
│   ├─ User Authentication (Secure)      │
│   ├─ Data Encryption (AES-256)         │
│   └─ Secure Memory Management          │
├─────────────────────────────────────────┤
│   Code Hardening Layer                  │
│   ├─ Obfuscated Loops & Predicates     │
│   ├─ Control Flow Flattening           │
│   ├─ String & Constant Obfuscation     │
│   ├─ MBA Arithmetic Obfuscation        │
│   └─ Dead Code & Fake Branches         │
├─────────────────────────────────────────┤
│   RASP Layer (Runtime Protection)       │
│   ├─ Debugger Detection & Prevention   │
│   ├─ Hook Detection (Inline & IAT)     │
│   ├─ Code Integrity Verification       │
│   ├─ Control Flow Integrity            │
│   ├─ Tamper Detection & Response       │
│   ├─ Device Security Validation        │
│   └─ Application Hash Verification     │
├─────────────────────────────────────────┤
│   Device Security Layer                 │
│   ├─ Emulator/VM Detection             │
│   ├─ System File Verification          │
│   └─ Environment Validation             │
└─────────────────────────────────────────┘
```

### Protection Matrix

| Threat | Protection Mechanism | Implementation |
|--------|---------------------|----------------|
| **Static Analysis** | Code Obfuscation | `codeObfuscation.h/cpp` |
| **Dynamic Analysis** | Debugger Detection | `rasp.cpp` - Multi-technique detection |
| **Code Injection** | Hook Detection | `rasp.cpp` - Inline & IAT hooks |
| **Tampering** | Checksum Verification | `rasp.cpp` - CRC32 integrity |
| **Memory Dump** | Secure Memory | `secureMemory.cpp` - Auto-clearing |
| **Reverse Engineering** | Control Flow Flattening | `codeObfuscation.h` - State machines |
| **String Extraction** | String Obfuscation | XOR encoding with runtime decode |
| **Malware Hooks** | Function Hook Detection | Entry point verification |
| **VM Analysis** | Emulator Detection | Platform-specific checks |
| **Flow Hijacking** | CFI Counters | Flow verification at checkpoints |

---

## Implementation Guide

### Step 1: Initialize RASP at Application Startup

```cpp
// In main() - carmaintenanceapp.cpp
int main() {
    // Initialize RASP first (before anything else)
    RaspStatus status = rasp_initialize();
    if (status != RASP_STATUS_OK) {
        printf("SECURITY CRITICAL: %s\n", rasp_status_to_string(status));
        return 1;
    }
    
    // Perform comprehensive check
    status = rasp_perform_security_check();
    if (status != RASP_STATUS_OK) {
        printf("Security threats detected!\n");
        rasp_shutdown();
        return 1;
    }
    
    // Continue with application initialization...
}
```

### Step 2: Add RASP Checks to Critical Functions

```cpp
// In user_authentication.cpp - authenticateUser()
bool authenticateUser(const char *username, const char *password) {
    // RASP check before authentication
    if (rasp_is_active()) {
        RaspStatus status = rasp_monitor_debugger();
        if (status != RASP_STATUS_OK) {
            rasp_respond_to_tamper(RASP_THREAT_HIGH);
            return false;
        }
    }
    
    // Continue with authentication...
}
```

### Step 3: Use Obfuscation Macros

```cpp
// Replace regular loops
for (int i = 0; i < count; i++) { }

// With obfuscated loops
OBFUSCATED_LOOP(i, count) { }

// Replace arithmetic
int result = a + b;

// With MBA obfuscation
int result = MBA_ADD(a, b);

// Replace if conditions
if (condition) { }

// With obfuscated if
OBFUSCATED_IF(condition) { }
```

### Step 4: Perform Periodic Security Checks

```cpp
// In main application loop or timer callback
void periodic_checks() {
    static time_t last_check = 0;
    time_t now = time(NULL);
    
    if (now - last_check >= 60) {  // Every 60 seconds
        if (rasp_perform_security_check() != RASP_STATUS_OK) {
            // Handle security threat
            printf("Security threat detected!\n");
            // Optionally terminate
        }
        last_check = now;
    }
}
```

### Step 5: Clean Up on Exit

```cpp
// Before application exit
int main() {
    // ... application code ...
    
    // Final security check
    RaspStatus status = rasp_perform_security_check();
    if (status != RASP_STATUS_OK) {
        printf("Security warnings detected during execution\n");
    }
    
    // Shutdown RASP
    rasp_shutdown();
    
    return 0;
}
```

---

## Testing Security Features

### Unit Tests

All security features have comprehensive unit tests in:
- `src/tests/utility/rasp_test.cpp` - RASP functionality tests
- `src/tests/carmaintenance/carmaintenance_test.cpp` - Integration tests

**Run tests**:
```bash
# Windows
8-build-test-windows.bat

# Linux
./8-build-test-linux.sh
```

### Test Coverage

| Component | Test File | Test Count | Coverage |
|-----------|-----------|------------|----------|
| RASP Core | `rasp_test.cpp` | 40+ tests | >90% |
| Checksum | `rasp_test.cpp` | 6 tests | 100% |
| Debugger Detection | `rasp_test.cpp` | 3 tests | Platform-dependent |
| Hook Detection | `rasp_test.cpp` | 3 tests | 100% |
| Control Flow | `rasp_test.cpp` | 4 tests | 100% |
| Device Security | `rasp_test.cpp` | 3 tests | Environment-dependent |

### Manual Testing Scenarios

#### 1. Debugger Detection Test

**Procedure**:
1. Build application in Release mode
2. Run normally → Should start successfully
3. Attach debugger → Should detect and terminate

**Expected Result**: Application terminates with "Debugger detected" message.

#### 2. Code Tampering Test

**Procedure**:
1. Build application
2. Calculate checksum of critical function
3. Modify binary with hex editor
4. Run application

**Expected Result**: Checksum verification fails, tamper response triggered.

#### 3. Obfuscation Effectiveness Test

**Procedure**:
1. Build Release version
2. Open in IDA Pro / Ghidra
3. Attempt to analyze control flow

**Expected Result**: 
- Complex control flow graphs
- Unresolved string constants
- Opaque predicates confuse decompiler

#### 4. Performance Impact Test

**Procedure**:
1. Build with `RASP_LEVEL=1` (minimal)
2. Build with `RASP_LEVEL=5` (maximum)
3. Measure startup time and runtime performance

**Expected Impact**: 
- Level 1: < 5% overhead
- Level 5: < 15% overhead

---

## Configuration Options

### Compile-Time Configuration

```cpp
// In rasp.h or build configuration

// Enable/Disable RASP (auto-enabled in Release)
#define RASP_ENABLED 1

// Security level (1-5, higher = more checks)
#define RASP_LEVEL 3

// Enable tamper response actions
#define RASP_TAMPER_RESPONSE_ENABLED 1

// Auto-terminate on critical threats
#define RASP_AUTO_TERMINATE 1

// Obfuscation level (1-5)
#define OBFUSCATION_LEVEL 3
```

### CMake Build Options

```cmake
# High security build
cmake -DCMAKE_BUILD_TYPE=Release -DRASP_LEVEL=5 ..

# Performance build (lower security)
cmake -DCMAKE_BUILD_TYPE=Release -DRASP_LEVEL=2 ..
```

---

## Security Best Practices

### Do's ✅

1. **Always initialize RASP at startup** before any sensitive operations
2. **Use obfuscation macros** in security-critical functions
3. **Clear sensitive data** from memory after use
4. **Perform periodic security checks** during runtime
5. **Test on target platforms** (security features are platform-specific)
6. **Use Release builds** for production (Debug has logging)
7. **Monitor threat levels** and respond appropriately

### Don'ts ❌

1. **Don't disable RASP** in production builds
2. **Don't skip initialization** checks
3. **Don't ignore security warnings** from RASP
4. **Don't rely on single protection** - defense in depth
5. **Don't expose RASP functions** to untrusted code
6. **Don't log sensitive data** even in debug builds
7. **Don't hardcode expected checksums** in easily found locations

---

## Compliance and Standards

### Standards Addressed

- **OWASP Mobile Top 10**:
  - M7: Code Tampering ✅
  - M8: Code Quality ✅
  - M9: Reverse Engineering ✅

- **CWE Coverage**:
  - CWE-506: Embedded Malicious Code Detection ✅
  - CWE-656: Reliance on Security Through Obscurity (Mitigated with Defense in Depth) ✅
  - CWE-215: Information Exposure Through Debug Information ✅

### Certification Readiness

This implementation provides foundation for:
- Security code reviews
- Penetration testing resistance
- Compliance audits
- Security certification processes

---

## Project Security Model
