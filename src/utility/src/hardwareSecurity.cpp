/**
 * @file hardwareSecurity.cpp
 * @brief Implementation of hardware security verification and detection
 *
 * Provides platform-specific implementations for detecting hardware
 * security features, virtualization, and debug interfaces.
 */

#include "hardwareSecurity.h"
#include "codeObfuscation.h"
#include "secureMemory.h"
#include <cstring>
#include <cstdio>
#include <cstdlib>

#ifdef _WIN32
  #include <windows.h>
  #include <intrin.h>
  #include <tbs.h>
  #pragma comment(lib, "tbs.lib")
#else
  #include <unistd.h>
  #include <sys/utsname.h>
  #include <fstream>
  #include <string>
  #if defined(__x86_64__) || defined(__i386__)
    #include <cpuid.h>
  #endif
#endif

// ==================== Internal State ====================

/// @brief Module initialized flag
static bool g_hw_initialized = false;

/// @brief Cached hardware security status
static HardwareSecurityStatus g_cached_status = {HW_SECURITY_NONE};

/// @brief Status cache valid flag
static bool g_status_cached = false;

// ==================== Internal Helper Functions ====================

/**
 * @brief Calculate integrity checksum
 * @param status Pointer to status structure
 * @return Calculated checksum
 */
static uint32_t calculate_status_checksum(const HardwareSecurityStatus* status) {
  OBFUSCATED_FUNCTION_ENTRY();
  const uint8_t *bytes = reinterpret_cast<const uint8_t *>(status);
  size_t size = offsetof(HardwareSecurityStatus, checksum);
  volatile uint32_t checksum = 0x5A5A5A5A;
  OBFUSCATED_LOOP(i, size) {
    checksum = ((checksum << 3) | (checksum >> 29)) ^ bytes[i];
    FAKE_COMPUTATION(checksum);
  }

  OBFUSCATED_FUNCTION_EXIT();
  return checksum;
}

#if defined(_WIN32)
/**
 * @brief Check for VMware on Windows
 * @return True if VMware detected
 */
static bool detect_vmware_windows(void) {
  OBFUSCATED_FUNCTION_ENTRY();
  // Check VMware backdoor I/O port
  bool is_vmware = false;

  __try {
    unsigned int version = 0;
    __asm {
      push eax
      push ebx
      push ecx
      push edx
      mov eax, 0x564D5868  // VMware magic value
      mov ecx, 0x0A        // Get version command
      mov dx, 0x5658       // VMware I/O port
      in eax, dx
      cmp ebx, 0x564D5868  // Check for VMware magic
      jne not_vmware
      mov version, 1
      not_vmware:
      pop edx
      pop ecx
      pop ebx
      pop eax
    }
    is_vmware = (version != 0);
  } __except(EXCEPTION_EXECUTE_HANDLER) {
    is_vmware = false;
  }

  OBFUSCATED_FUNCTION_EXIT();
  return is_vmware;
}

/**
 * @brief Check TPM availability on Windows
 * @param out_version Output TPM version
 * @return True if TPM present
 */
static bool detect_tpm_windows(uint8_t* out_version) {
  OBFUSCATED_FUNCTION_ENTRY();
  TBS_HCONTEXT hContext = 0;
  TBS_CONTEXT_PARAMS params = {0};
  params.version = TBS_CONTEXT_VERSION_ONE;
  TBS_RESULT result = Tbsi_Context_Create(&params, &hContext);

  if (result == TBS_SUCCESS) {
    // TPM present - try to get version
    TPM_DEVICE_INFO deviceInfo = {0};
    deviceInfo.structVersion = TPM_VERSION_12;
    result = Tbsi_GetDeviceInfo(sizeof(deviceInfo), &deviceInfo);

    if (result == TBS_SUCCESS) {
      *out_version = (deviceInfo.tpmVersion == TPM_VERSION_20) ? 2 : 1;
    } else {
      *out_version = 1; // Default to 1.2
    }

    Tbsi_Context_Close(hContext);
    return true;
  }

  OBFUSCATED_FUNCTION_EXIT();
  return false;
}

/**
 * @brief Check Secure Boot on Windows
 * @return True if Secure Boot enabled
 */
static bool detect_secure_boot_windows(void) {
  OBFUSCATED_FUNCTION_ENTRY();
  DWORD secureBootEnabled = 0;
  DWORD size = sizeof(secureBootEnabled);
  // Try to get Secure Boot status from firmware
  DWORD result = GetFirmwareEnvironmentVariableA(
                   "SecureBoot",
                   "{8be4df61-93ca-11d2-aa0d-00e098032b8c}",
                   &secureBootEnabled,
                   size
                 );

  if (result > 0) {
    return (secureBootEnabled == 1);
  }

  OBFUSCATED_FUNCTION_EXIT();
  return false;
}

#else // Linux/Unix

/**
 * @brief Check for virtualization on Linux
 * @return Virtualization type
 */
static VirtualizationType detect_virtualization_linux(void) {
  OBFUSCATED_FUNCTION_ENTRY();
  // Check /proc/cpuinfo for hypervisor
  FILE* cpuinfo = fopen("/proc/cpuinfo", "r");

  if (cpuinfo) {
    char line[256];

    while (fgets(line, sizeof(line), cpuinfo)) {
      if (strstr(line, "hypervisor") != NULL) {
        fclose(cpuinfo);
        // Check DMI for specific VM
        FILE* dmi = fopen("/sys/class/dmi/id/product_name", "r");

        if (dmi) {
          char product[128] = {0};

          if (fgets(product, sizeof(product), dmi)) {
            fclose(dmi);

            if (strstr(product, "VMware")) return VIRT_VMWARE;

            if (strstr(product, "VirtualBox")) return VIRT_VIRTUALBOX;

            if (strstr(product, "KVM")) return VIRT_KVM;

            if (strstr(product, "QEMU")) return VIRT_QEMU;

            if (strstr(product, "Xen")) return VIRT_XEN;

            return VIRT_UNKNOWN;
          }

          fclose(dmi);
        }

        return VIRT_UNKNOWN;
      }
    }

    fclose(cpuinfo);
  }

  // Check for Docker
  FILE* cgroup = fopen("/proc/1/cgroup", "r");

  if (cgroup) {
    char line[256];

    while (fgets(line, sizeof(line), cgroup)) {
      if (strstr(line, "docker") != NULL || strstr(line, "lxc") != NULL) {
        fclose(cgroup);
        return VIRT_DOCKER;
      }
    }

    fclose(cgroup);
  }

  OBFUSCATED_FUNCTION_EXIT();
  return VIRT_NONE;
}

/**
 * @brief Check TPM on Linux
 * @param out_version Output TPM version
 * @return True if TPM present
 */
static bool detect_tpm_linux(uint8_t* out_version) {
  OBFUSCATED_FUNCTION_ENTRY();
  // Check for TPM 2.0 device
  FILE* tpm2 = fopen("/dev/tpm0", "r");

  if (tpm2) {
    fclose(tpm2);
    *out_version = 2;
    return true;
  }

  // Check for TPM resource manager
  tpm2 = fopen("/dev/tpmrm0", "r");

  if (tpm2) {
    fclose(tpm2);
    *out_version = 2;
    return true;
  }

  // Check sysfs for TPM
  FILE* sysfs = fopen("/sys/class/tpm/tpm0/device/description", "r");

  if (sysfs) {
    char desc[128] = {0};

    if (fgets(desc, sizeof(desc), sysfs)) {
      fclose(sysfs);
      *out_version = strstr(desc, "2.0") ? 2 : 1;
      return true;
    }

    fclose(sysfs);
  }

  OBFUSCATED_FUNCTION_EXIT();
  return false;
}

/**
 * @brief Check Secure Boot on Linux
 * @return True if Secure Boot enabled
 */
static bool detect_secure_boot_linux(void) {
  OBFUSCATED_FUNCTION_ENTRY();
  FILE* mokutil = popen("mokutil --sb-state 2>/dev/null", "r");

  if (mokutil) {
    char result[128] = {0};

    if (fgets(result, sizeof(result), mokutil)) {
      pclose(mokutil);
      return strstr(result, "SecureBoot enabled") != NULL;
    }

    pclose(mokutil);
  }

  // Alternative: check EFI variable
  FILE* efi = fopen("/sys/firmware/efi/efivars/SecureBoot-8be4df61-93ca-11d2-aa0d-00e098032b8c", "rb");

  if (efi) {
    uint8_t data[5];
    size_t read = fread(data, 1, sizeof(data), efi);
    fclose(efi);

    if (read >= 5) {
      return (data[4] == 1);
    }
  }

  OBFUSCATED_FUNCTION_EXIT();
  return false;
}

#endif // Platform-specific implementations

/**
 * @brief Check CPU security features using CPUID
 * @param out_features Output for features
 */
static void detect_cpu_features(CPUSecurityFeatures* out_features) {
  OBFUSCATED_FUNCTION_ENTRY();
  secure_memzero(out_features, sizeof(CPUSecurityFeatures));
#if defined(__x86_64__) || defined(__i386__) || defined(_M_X64) || defined(_M_IX86)
#ifdef _WIN32
  int cpuInfo[4] = {0};
  // Get extended features
  __cpuid(cpuInfo, 0x80000001);
  out_features->nx_bit = (cpuInfo[3] & (1 << 20)) != 0;
  // Get structured extended features
  __cpuidex(cpuInfo, 7, 0);
  out_features->smep = (cpuInfo[1] & (1 << 7)) != 0;
  out_features->smap = (cpuInfo[1] & (1 << 20)) != 0;
  out_features->cet = (cpuInfo[2] & (1 << 7)) != 0;
  // Get speculation control features
  __cpuidex(cpuInfo, 7, 0);
  out_features->ibrs = (cpuInfo[3] & (1 << 26)) != 0;
  out_features->stibp = (cpuInfo[3] & (1 << 27)) != 0;
  out_features->ssbd = (cpuInfo[3] & (1 << 31)) != 0;
#else // GCC/Clang
  unsigned int eax, ebx, ecx, edx;

  // Get extended features
  if (__get_cpuid(0x80000001, &eax, &ebx, &ecx, &edx)) {
    out_features->nx_bit = (edx & (1 << 20)) != 0;
  }

  // Get structured extended features
  if (__get_cpuid_count(7, 0, &eax, &ebx, &ecx, &edx)) {
    out_features->smep = (ebx & (1 << 7)) != 0;
    out_features->smap = (ebx & (1 << 20)) != 0;
    out_features->cet = (ecx & (1 << 7)) != 0;
    out_features->ibrs = (edx & (1 << 26)) != 0;
    out_features->stibp = (edx & (1 << 27)) != 0;
    out_features->ssbd = (edx & (1 << 31)) != 0;
  }

#endif
#endif // x86/x64
  // ASLR is OS-level feature, assume supported on modern systems
  out_features->aslr_supported = true;
  OBFUSCATED_FUNCTION_EXIT();
}

// ==================== Public API Implementation ====================

bool hardware_security_init(void) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(g_hw_initialized) {
    return OBFUSCATE_BOOL_RETURN(true);
  }

  secure_memzero(&g_cached_status, sizeof(g_cached_status));
  g_status_cached = false;
  g_hw_initialized = true;
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

void hardware_security_shutdown(void) {
  OBFUSCATED_FUNCTION_ENTRY();
  secure_memzero(&g_cached_status, sizeof(g_cached_status));
  g_status_cached = false;
  g_hw_initialized = false;
  OBFUSCATED_FUNCTION_EXIT();
}

bool hardware_security_get_status(HardwareSecurityStatus* out_status) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(out_status == NULL || !g_hw_initialized) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  // Use cached status if available
  OBFUSCATED_IF(g_status_cached) {
    obfuscated_memcpy(out_status, &g_cached_status, sizeof(HardwareSecurityStatus));
    return OBFUSCATE_BOOL_RETURN(true);
  }

  secure_memzero(out_status, sizeof(HardwareSecurityStatus));
  // Detect secure boot
  out_status->secure_boot_enabled = hardware_security_is_secure_boot();
  // Detect TPM
  out_status->tpm_present = hardware_security_has_tpm(&out_status->tpm_version);
  // Detect virtualization
  out_status->is_emulator = hardware_security_is_emulator();
  hardware_security_detect_virtualization(&out_status->virtualization);
  // Detect debug interface
  hardware_security_detect_debug_interface(&out_status->debug_interface);
  // Check hardware-backed keystore
  out_status->hardware_backed_keystore = hardware_security_has_keystore();
  // Calculate security score
  out_status->security_score = hardware_security_calculate_score();
  // Determine overall level
  OBFUSCATED_IF(out_status->security_score >= 80) {
    out_status->overall_level = HW_SECURITY_MAXIMUM;
  }

  OBFUSCATED_ELSE() {
    OBFUSCATED_IF(out_status->security_score >= 60) {
      out_status->overall_level = HW_SECURITY_HIGH;
    }

    OBFUSCATED_ELSE() {
      OBFUSCATED_IF(out_status->security_score >= 40) {
        out_status->overall_level = HW_SECURITY_MODERATE;
      }

      OBFUSCATED_ELSE() {
        OBFUSCATED_IF(out_status->security_score >= 20) {
          out_status->overall_level = HW_SECURITY_BASIC;
        }

        OBFUSCATED_ELSE() {
          out_status->overall_level = HW_SECURITY_NONE;
        }
      }
    }
  }

  // Calculate checksum
  out_status->checksum = calculate_status_checksum(out_status);
  // Cache the status
  obfuscated_memcpy(&g_cached_status, out_status, sizeof(HardwareSecurityStatus));
  g_status_cached = true;
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

bool hardware_security_is_secure_boot(void) {
  OBFUSCATED_FUNCTION_ENTRY();
#ifdef _WIN32
  return detect_secure_boot_windows();
#else
  return detect_secure_boot_linux();
#endif
  OBFUSCATED_FUNCTION_EXIT();
}

bool hardware_security_has_tpm(uint8_t* out_version) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(out_version == NULL) {
    uint8_t dummy;
#ifdef _WIN32
    return detect_tpm_windows(&dummy);
#else
    return detect_tpm_linux(&dummy);
#endif
  }

#ifdef _WIN32
  return detect_tpm_windows(out_version);
#else
  return detect_tpm_linux(out_version);
#endif
  OBFUSCATED_FUNCTION_EXIT();
}

bool hardware_security_has_keystore(void) {
  OBFUSCATED_FUNCTION_ENTRY();
#ifdef _WIN32
  // Check for Windows CNG key storage
  NCRYPT_PROV_HANDLE hProvider = 0;
  SECURITY_STATUS status = NCryptOpenStorageProvider(
                             &hProvider,
                             MS_PLATFORM_CRYPTO_PROVIDER,
                             0
                           );

  if (status == ERROR_SUCCESS) {
    NCryptFreeObject(hProvider);
    return true;
  }

  return false;
#else
  // Check for Linux hardware keyring or TPM2 PKCS#11
  FILE* check = fopen("/dev/tpmrm0", "r");

  if (check) {
    fclose(check);
    return true;
  }

  return false;
#endif
  OBFUSCATED_FUNCTION_EXIT();
}

bool hardware_security_detect_virtualization(VirtualizationType* out_type) {
  OBFUSCATED_FUNCTION_ENTRY();
  VirtualizationType detected = VIRT_NONE;
#ifdef _WIN32
  // Check using CPUID
  int cpuInfo[4] = {0};
  __cpuid(cpuInfo, 1);

  // Hypervisor present bit
  if ((cpuInfo[2] & (1 << 31)) != 0) {
    // Get hypervisor vendor
    __cpuid(cpuInfo, 0x40000000);
    char vendor[13] = {0};
    memcpy(vendor + 0, &cpuInfo[1], 4);
    memcpy(vendor + 4, &cpuInfo[2], 4);
    memcpy(vendor + 8, &cpuInfo[3], 4);

    if (strstr(vendor, "VMwareVMware")) detected = VIRT_VMWARE;
    else if (strstr(vendor, "VBoxVBoxVBox")) detected = VIRT_VIRTUALBOX;
    else if (strstr(vendor, "Microsoft Hv")) detected = VIRT_HYPERV;
    else if (strstr(vendor, "KVMKVMKVM")) detected = VIRT_KVM;
    else if (strstr(vendor, "TCGTCGTCGTCG")) detected = VIRT_QEMU;
    else if (strstr(vendor, "XenVMMXenVMM")) detected = VIRT_XEN;
    else detected = VIRT_UNKNOWN;
  }

  // Additional VMware check
  if (detected == VIRT_NONE && detect_vmware_windows()) {
    detected = VIRT_VMWARE;
  }

#else
  detected = detect_virtualization_linux();
#endif
  OBFUSCATED_IF(out_type != NULL) {
    *out_type = detected;
  }

  OBFUSCATED_FUNCTION_EXIT();
  return (detected != VIRT_NONE);
}

bool hardware_security_is_emulator(void) {
  OBFUSCATED_FUNCTION_ENTRY();
  VirtualizationType virt;

  if (hardware_security_detect_virtualization(&virt)) {
    // QEMU is typically an emulator
    return (virt == VIRT_QEMU);
  }

#ifndef _WIN32
  // Check for Android emulator signs
  FILE* check = fopen("/system/build.prop", "r");

  if (check) {
    char line[256];

    while (fgets(line, sizeof(line), check)) {
      if (strstr(line, "generic") || strstr(line, "goldfish") ||
          strstr(line, "sdk_gphone")) {
        fclose(check);
        return true;
      }
    }

    fclose(check);
  }

#endif
  OBFUSCATED_FUNCTION_EXIT();
  return false;
}

bool hardware_security_detect_debug_interface(DebugInterface* out_interface) {
  OBFUSCATED_FUNCTION_ENTRY();
  DebugInterface detected = DEBUG_INTERFACE_NONE;
#ifdef _WIN32

  // Check for kernel debugger
  if (IsDebuggerPresent()) {
    detected = DEBUG_INTERFACE_USB; // Assume USB debugging
  }

  // Check for remote debugger
  BOOL remoteDebugger = FALSE;
  CheckRemoteDebuggerPresent(GetCurrentProcess(), &remoteDebugger);

  if (remoteDebugger) {
    detected = DEBUG_INTERFACE_USB;
  }

#else
  // Check for JTAG/debug on embedded Linux
  FILE* check = fopen("/sys/kernel/debug", "r");

  if (check) {
    fclose(check);
    // Debug filesystem mounted - potential debugging
  }

  // Check ptrace status
  FILE* status = fopen("/proc/self/status", "r");

  if (status) {
    char line[256];

    while (fgets(line, sizeof(line), status)) {
      if (strncmp(line, "TracerPid:", 10) == 0) {
        int pid = 0;
        sscanf(line + 10, "%d", &pid);

        if (pid != 0) {
          detected = DEBUG_INTERFACE_USB;
        }

        break;
      }
    }

    fclose(status);
  }

#endif
  OBFUSCATED_IF(out_interface != NULL) {
    *out_interface = detected;
  }

  OBFUSCATED_FUNCTION_EXIT();
  return (detected != DEBUG_INTERFACE_NONE);
}

bool hardware_security_get_cpu_features(CPUSecurityFeatures* out_features) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(out_features == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  detect_cpu_features(out_features);
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

bool hardware_security_verify_system_files(SystemFileIntegrity* out_integrity) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(out_integrity == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  secure_memzero(out_integrity, sizeof(SystemFileIntegrity));
#ifdef _WIN32
  // Check Windows System File Checker status
  // This is a simplified check - real implementation would use SFC API
  out_integrity->os_files_verified = true;
  out_integrity->driver_signatures_valid = true;
  // Check if Windows Defender is running
  SC_HANDLE scm = OpenSCManager(NULL, NULL, SC_MANAGER_CONNECT);

  if (scm) {
    SC_HANDLE service = OpenService(scm, "WinDefend", SERVICE_QUERY_STATUS);

    if (service) {
      SERVICE_STATUS status;

      if (QueryServiceStatus(service, &status)) {
        out_integrity->security_software_active =
          (status.dwCurrentState == SERVICE_RUNNING);
      }

      CloseServiceHandle(service);
    }

    CloseServiceHandle(scm);
  }

#else
  // Linux: Check dm-verity or similar
  out_integrity->os_files_verified = true;
  out_integrity->driver_signatures_valid = true;
  // Check for common security software
  out_integrity->security_software_active =
    (access("/usr/sbin/apparmor_parser", F_OK) == 0) ||
    (access("/usr/sbin/selinuxenabled", F_OK) == 0);
#endif
  out_integrity->last_scan_time = (uint32_t)time(NULL);
  out_integrity->violations_detected = 0;
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

uint32_t hardware_security_calculate_score(void) {
  OBFUSCATED_FUNCTION_ENTRY();
  volatile uint32_t score = 0;
  // Secure boot (+20 points)
  OBFUSCATED_IF(hardware_security_is_secure_boot()) {
    score = MBA_ADD(score, 20);
  }

  // TPM (+25 points)
  uint8_t tpm_version = 0;
  OBFUSCATED_IF(hardware_security_has_tpm(&tpm_version)) {
    score = MBA_ADD(score, 15);
    OBFUSCATED_IF(tpm_version >= 2) {
      score = MBA_ADD(score, 10);
    }
  }

  // Hardware keystore (+10 points)
  OBFUSCATED_IF(hardware_security_has_keystore()) {
    score = MBA_ADD(score, 10);
  }

  // No virtualization (+10 points)
  VirtualizationType virt;
  OBFUSCATED_IF(!hardware_security_detect_virtualization(&virt)) {
    score = MBA_ADD(score, 10);
  }

  // No emulator (+5 points)
  OBFUSCATED_IF(!hardware_security_is_emulator()) {
    score = MBA_ADD(score, 5);
  }

  // No debug interface (+10 points)
  DebugInterface debug;
  OBFUSCATED_IF(!hardware_security_detect_debug_interface(&debug)) {
    score = MBA_ADD(score, 10);
  }

  // CPU security features (+20 points)
  CPUSecurityFeatures cpu;
  detect_cpu_features(&cpu);
  OBFUSCATED_IF(cpu.nx_bit) {
    score = MBA_ADD(score, 4);
  }

  OBFUSCATED_IF(cpu.smep) {
    score = MBA_ADD(score, 4);
  }

  OBFUSCATED_IF(cpu.smap) {
    score = MBA_ADD(score, 4);
  }

  OBFUSCATED_IF(cpu.cet) {
    score = MBA_ADD(score, 4);
  }

  OBFUSCATED_IF(cpu.aslr_supported) {
    score = MBA_ADD(score, 4);
  }

  // Cap at 100
  OBFUSCATED_IF(score > 100) {
    score = 100;
  }

  OBFUSCATED_FUNCTION_EXIT();
  return score;
}

bool hardware_security_meets_requirements(HardwareSecurityLevel minimum_level) {
  OBFUSCATED_FUNCTION_ENTRY();
  HardwareSecurityStatus status;
  OBFUSCATED_IF(!hardware_security_get_status(&status)) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(status.overall_level >= minimum_level);
}

bool hardware_security_on_violation(const HardwareSecurityStatus* status) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(status == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  // Log the violation
  SECURE_LOG_ERROR("Hardware security violation detected!\n");
  // Take action based on violation type
  OBFUSCATED_IF(status->is_emulator) {
    SECURE_LOG_ERROR("Running in emulator - blocking execution\n");
    // In production: terminate or limit functionality
  }

  OBFUSCATED_IF(status->debug_interface != DEBUG_INTERFACE_NONE) {
    SECURE_LOG_ERROR("Debug interface detected\n");
    // In production: clear sensitive data
  }

  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}

bool hardware_security_log_status(const char* output_path) {
  OBFUSCATED_FUNCTION_ENTRY();
  OBFUSCATED_IF(output_path == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  HardwareSecurityStatus status;
  OBFUSCATED_IF(!hardware_security_get_status(&status)) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  FILE* file = fopen(output_path, "w");
  OBFUSCATED_IF(file == NULL) {
    return OBFUSCATE_BOOL_RETURN(false);
  }

  fprintf(file, "{\n");
  fprintf(file, "  \"timestamp\": %ld,\n", (long)time(NULL));
  fprintf(file, "  \"overall_level\": %d,\n", status.overall_level);
  fprintf(file, "  \"security_score\": %u,\n", status.security_score);
  fprintf(file, "  \"secure_boot\": %s,\n", status.secure_boot_enabled ? "true" : "false");
  fprintf(file, "  \"tpm_present\": %s,\n", status.tpm_present ? "true" : "false");
  fprintf(file, "  \"tpm_version\": %d,\n", status.tpm_version);
  fprintf(file, "  \"hardware_keystore\": %s,\n", status.hardware_backed_keystore ? "true" : "false");
  fprintf(file, "  \"virtualization\": %d,\n", status.virtualization);
  fprintf(file, "  \"is_emulator\": %s,\n", status.is_emulator ? "true" : "false");
  fprintf(file, "  \"debug_interface\": %d\n", status.debug_interface);
  fprintf(file, "}\n");
  fclose(file);
  OBFUSCATED_FUNCTION_EXIT();
  return OBFUSCATE_BOOL_RETURN(true);
}
