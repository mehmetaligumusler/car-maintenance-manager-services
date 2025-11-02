# Set the minimum required CMake version
cmake_minimum_required(VERSION 3.12)
project(carmaintenanceapp_simple)

set(ROOT src)

# Print useful information
message(STATUS "[${ROOT}] CMake version ${CMAKE_VERSION}")
message(STATUS "[${ROOT}] System ${CMAKE_SYSTEM_NAME}")
message(STATUS "[${ROOT}] Processor ${CMAKE_SYSTEM_PROCESSOR}")

# C++11 required
if(NOT "${CMAKE_CXX_STANDARD}")
  set(CMAKE_CXX_STANDARD 11)
  message(STATUS "[${ROOT}] Default C++ Standard Selected: ${CMAKE_CXX_STANDARD}")
endif()

message(STATUS "[${ROOT}] C++ standard version: ${CMAKE_CXX_STANDARD}")

# Set the default installation directory
if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    set(CMAKE_INSTALL_PREFIX "${PROJECT_BINARY_DIR}/install" CACHE PATH "Default installation directory" FORCE)
endif()

message(STATUS "[${ROOT}] Folder is set to : ${CMAKE_INSTALL_PREFIX}")

set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set build configurations
set(CMAKE_CONFIGURATION_TYPES "Debug;Release" CACHE STRING "" FORCE)

# Options
option(ENABLE_CARMAINTENANCE_SIMPLE "Enable Simple Car Maintenance Module" ON)
option(ENABLE_CARMAINTENANCE_APP_SIMPLE "Enable Simple Car Maintenance Application" ON)

# Set the output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR}/build/Debug)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR}/build/Release)

# Custom definitions based on environment
if(MSVC)
  add_definitions(-DMSVC_ENV)
endif()

if(CMAKE_COMPILER_IS_GNUCXX)
  add_definitions(-DGCC_ENV)
endif()

if(${CMAKE_SYSTEM_NAME} MATCHES "Darwin")
  add_definitions(-DMAC_ENV)
endif()

# Set Debug and Release configuration flags
if("${CMAKE_CXX_COMPILER_ID}" STREQUAL "GNU" OR "${CMAKE_CXX_COMPILER_ID}" MATCHES "Clang")
  message(STATUS "[${ROOT}] Setting Ubuntu/MacOS C/C++ Flags")
  set(COMP_WARNINGS "-Wall -Wextra -Wunused-function -Wno-unknown-pragmas")
  
  # Kişi-4: Security Hardening Flags
  set(SECURITY_FLAGS "")
  set(SECURITY_FLAGS "${SECURITY_FLAGS} -fstack-protector-strong")   # Stack canary protection
  set(SECURITY_FLAGS "${SECURITY_FLAGS} -D_FORTIFY_SOURCE=2")         # Buffer overflow detection
  set(SECURITY_FLAGS "${SECURITY_FLAGS} -fPIE")                       # Position Independent Executable
  set(SECURITY_FLAGS "${SECURITY_FLAGS} -Wformat -Wformat-security")  # Format string vulnerability detection
  set(SECURITY_FLAGS "${SECURITY_FLAGS} -fno-strict-overflow")        # Prevent integer overflow optimizations
  
  # Additional hardening for Release
  set(RELEASE_HARDENING "")
  set(RELEASE_HARDENING "${RELEASE_HARDENING} -fvisibility=hidden")   # Hide symbols by default
  set(RELEASE_HARDENING "${RELEASE_HARDENING} -ffunction-sections")   # Separate function sections
  set(RELEASE_HARDENING "${RELEASE_HARDENING} -fdata-sections")       # Separate data sections
  
  set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g -O0 ${COMP_WARNINGS} ${SECURITY_FLAGS}")
  set(CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG} -g -O0 ${COMP_WARNINGS} ${SECURITY_FLAGS}")
  set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O2 ${COMP_WARNINGS} ${SECURITY_FLAGS} ${RELEASE_HARDENING} -DNDEBUG")
  set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE} -O2 ${COMP_WARNINGS} ${SECURITY_FLAGS} ${RELEASE_HARDENING} -DNDEBUG")
  
  # Linker security flags
  if(APPLE)
    # macOS specific linker flags
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -Wl,-pie")                    # PIE for executables
    # Note: macOS linker doesn't support -z flags (those are GNU ld specific)
    message(STATUS "[${ROOT}] macOS linker flags: PIE enabled")
  else()
    # Linux specific linker flags
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -pie")                    # PIE for executables
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -Wl,-z,relro")            # RELRO (Relocation Read-Only)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -Wl,-z,now")              # Full RELRO (immediate binding)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -Wl,-z,noexecstack")      # Non-executable stack
    set(CMAKE_EXE_LINKER_FLAGS_RELEASE "${CMAKE_EXE_LINKER_FLAGS_RELEASE} -Wl,--gc-sections")  # Remove unused sections
    message(STATUS "[${ROOT}] Linux linker flags: PIE, RELRO, NX enabled")
  endif()
  
  message(STATUS "[${ROOT}] Security flags enabled: Stack protection, PIE, RELRO, NX")

elseif("${CMAKE_CXX_COMPILER_ID}" STREQUAL "MSVC")
  message(STATUS "[${ROOT}] Setting Windows C/C++ Flags")
  # Use /MD for dynamic runtime library to match SQLite
  set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /MDd")
  set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /MD")
  set(CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG} /MDd")
  set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE} /MD")
  
  # Disable security warnings for legacy C functions
  add_definitions(-D_CRT_SECURE_NO_WARNINGS)
  
  # Kişi-4: Security Hardening Flags for Windows
  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /GS")              # Buffer Security Check (Stack Canary)
  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /guard:cf")        # Control Flow Guard (CFG)
  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /sdl")             # SDL checks (Security Development Lifecycle)
  
  # Release-specific hardening
  set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /Oi")     # Intrinsic functions
  set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /Gy")     # Function-level linking
  set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /DNDEBUG")
  
  # Linker security flags for Windows
  set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /NXCOMPAT")              # DEP (Data Execution Prevention)
  set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /DYNAMICBASE")           # ASLR (Address Space Layout Randomization)
  set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /HIGHENTROPYVA")         # 64-bit ASLR
  set(CMAKE_EXE_LINKER_FLAGS_RELEASE "${CMAKE_EXE_LINKER_FLAGS_RELEASE} /OPT:REF /OPT:ICF")  # Remove unused code
  
  message(STATUS "[${ROOT}] Security flags enabled: /GS, CFG, DEP, ASLR")
else()
  message(WARNING "[${ROOT}] Not supported with the current compiler.")
endif()

# Find OpenSSL (for non-Windows platforms)
if(NOT WIN32)
    # macOS Homebrew OpenSSL path
    if(APPLE)
        set(OPENSSL_ROOT_DIR /opt/homebrew/opt/openssl@3)
    endif()
    find_package(OpenSSL REQUIRED)
    if(OpenSSL_FOUND)
        message(STATUS "OpenSSL found: ${OPENSSL_VERSION}")
        message(STATUS "OpenSSL include: ${OPENSSL_INCLUDE_DIR}")
        message(STATUS "OpenSSL libraries: ${OPENSSL_LIBRARIES}")
    endif()
endif()

# Find or Download SQLite3
find_package(SQLite3)

if(NOT SQLite3_FOUND)
    message(STATUS "SQLite3 not found via find_package, trying pkg-config...")
    find_package(PkgConfig)
    if(PkgConfig_FOUND)
        pkg_check_modules(SQLITE3 sqlite3)
    endif()
endif()

if(SQLite3_FOUND OR SQLITE3_FOUND)
    message(STATUS "SQLite3 found!")
    if(SQLite3_FOUND)
        set(SQLITE3_INCLUDE_DIRS ${SQLite3_INCLUDE_DIRS})
        set(SQLITE3_LIBRARIES ${SQLite3_LIBRARIES})
    endif()
else()
    message(STATUS "SQLite3 not found, using FetchContent to download...")
    include(FetchContent)
    
    FetchContent_Declare(
        sqlite3
        URL https://www.sqlite.org/2024/sqlite-amalgamation-3460100.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    
    FetchContent_MakeAvailable(sqlite3)
    
    # Create SQLite3 library
    add_library(sqlite3_lib STATIC ${sqlite3_SOURCE_DIR}/sqlite3.c)
    target_include_directories(sqlite3_lib PUBLIC ${sqlite3_SOURCE_DIR})
    set_target_properties(sqlite3_lib PROPERTIES 
        POSITION_INDEPENDENT_CODE ON
    )
    
    # Set runtime library to match main project
    if(MSVC)
        target_compile_options(sqlite3_lib PRIVATE /MD$<$<CONFIG:Debug>:d>)
    endif()
    
    set(SQLITE3_INCLUDE_DIRS ${sqlite3_SOURCE_DIR})
    set(SQLITE3_LIBRARIES sqlite3_lib)
    
    message(STATUS "SQLite3 downloaded and configured successfully!")
endif()

# Simple Car Maintenance Library
if(ENABLE_CARMAINTENANCE_SIMPLE)
    add_library(carmaintenance_simple STATIC
        ${ROOT}/carmaintenance/src/database.cpp
        ${ROOT}/carmaintenance/src/user_authentication_simple.cpp
        ${ROOT}/carmaintenance/src/service_history_simple.cpp
        ${ROOT}/carmaintenance/src/maintenance_reminders_simple.cpp
        ${ROOT}/carmaintenance/src/expense_logging_simple.cpp
        ${ROOT}/carmaintenance/src/fuel_efficiency_simple.cpp
        ${ROOT}/carmaintenance/src/diagnostic_tool_simple.cpp
        ${ROOT}/carmaintenance/src/component_status_simple.cpp
        ${ROOT}/carmaintenance/src/carmaintenancemenu_simple.cpp
        ${ROOT}/carmaintenance/src/runtime_data_security.cpp     # Kişi-2: Runtime Data Security
        ${ROOT}/carmaintenance/src/transport_security.cpp        # Kişi-3: Transport Security
        ${ROOT}/carmaintenance/src/storage_encryption.cpp        # Kişi-3: Storage Encryption
        ${ROOT}/carmaintenance/src/hardening.cpp                 # Kişi-4: Code Hardening
        ${ROOT}/carmaintenance/src/rasp.cpp                      # Kişi-5: RASP
    )
    
    target_include_directories(carmaintenance_simple PUBLIC 
        ${ROOT}/carmaintenance/header
        ${SQLITE3_INCLUDE_DIRS}
    )
    
    # Platform-specific crypto libraries
    if(WIN32)
        target_link_libraries(carmaintenance_simple PUBLIC 
            ${SQLITE3_LIBRARIES}
            advapi32  # CryptoAPI
            crypt32   # Certificate/Key storage
        )
    else()
        target_include_directories(carmaintenance_simple PUBLIC ${OPENSSL_INCLUDE_DIR})
        target_link_libraries(carmaintenance_simple PUBLIC 
            ${SQLITE3_LIBRARIES}
            OpenSSL::Crypto    # OpenSSL libcrypto
        )
    endif()
endif()

# Simple Car Maintenance Application
if(ENABLE_CARMAINTENANCE_APP_SIMPLE)
    add_executable(carmaintenanceapp_simple
        ${ROOT}/carmaintenanceapp/src/carmaintenanceapp_simple.cpp
    )
    
    target_include_directories(carmaintenanceapp_simple PRIVATE 
        ${ROOT}/carmaintenance/header
        ${SQLITE3_INCLUDE_DIRS}
    )
    
    target_link_libraries(carmaintenanceapp_simple PRIVATE 
        carmaintenance_simple
        ${SQLITE3_LIBRARIES}
    )
    
    # Install the executable
    install(TARGETS carmaintenanceapp_simple 
        RUNTIME DESTINATION bin
    )
endif()

message(STATUS "========================================")
message(STATUS "Simplified Car Maintenance App Configuration Complete")
message(STATUS "SQLite3 will be linked")
message(STATUS "========================================")

# ==============================================================================
# TEST EXECUTABLES (Code Coverage & Validation)
# ==============================================================================

option(BUILD_TESTS "Build test executables for code coverage" ON)

if(BUILD_TESTS)
    message(STATUS "========================================")
    message(STATUS "Building Test Executables")
    message(STATUS "========================================")
    
    # Test: Runtime Data Security
    add_executable(test_runtime_security
        ${ROOT}/test_runtime_security.cpp
        ${ROOT}/carmaintenance/src/runtime_data_security.cpp
    )
    
    target_include_directories(test_runtime_security PRIVATE 
        ${ROOT}/carmaintenance/header
    )
    
    # Test: Code Hardening
    add_executable(test_hardening
        ${ROOT}/test_hardening.cpp
        ${ROOT}/carmaintenance/src/hardening.cpp
        ${ROOT}/carmaintenance/src/runtime_data_security.cpp
    )
    
    target_include_directories(test_hardening PRIVATE 
        ${ROOT}/carmaintenance/header
    )
    
    # Test: Transport Security
    add_executable(test_transport_security
        ${ROOT}/test_transport_security.cpp
        ${ROOT}/carmaintenance/src/transport_security.cpp
        ${ROOT}/carmaintenance/src/runtime_data_security.cpp
    )
    
    target_include_directories(test_transport_security PRIVATE 
        ${ROOT}/carmaintenance/header
    )
    
    # Platform-specific crypto libraries for transport test
    if(WIN32)
        target_link_libraries(test_transport_security PRIVATE advapi32 crypt32)
    else()
        target_include_directories(test_transport_security PRIVATE ${OPENSSL_INCLUDE_DIR})
        target_link_libraries(test_transport_security PRIVATE OpenSSL::Crypto)
    endif()
    
    # Test: Storage Encryption
    add_executable(test_storage_encryption
        ${ROOT}/test_storage_encryption.cpp
        ${ROOT}/carmaintenance/src/storage_encryption.cpp
        ${ROOT}/carmaintenance/src/transport_security.cpp
        ${ROOT}/carmaintenance/src/runtime_data_security.cpp
    )
    
    target_include_directories(test_storage_encryption PRIVATE 
        ${ROOT}/carmaintenance/header
    )
    
    # Platform-specific crypto libraries for storage test
    if(WIN32)
        target_link_libraries(test_storage_encryption PRIVATE advapi32 crypt32)
    else()
        target_include_directories(test_storage_encryption PRIVATE ${OPENSSL_INCLUDE_DIR})
        target_link_libraries(test_storage_encryption PRIVATE OpenSSL::Crypto)
    endif()
    
    # Test: RASP (Runtime Application Self-Protection)
    add_executable(test_rasp
        ${ROOT}/test_rasp.cpp
        ${ROOT}/carmaintenance/src/rasp.cpp
        ${ROOT}/carmaintenance/src/hardening.cpp
        ${ROOT}/carmaintenance/src/runtime_data_security.cpp
    )
    
    target_include_directories(test_rasp PRIVATE 
        ${ROOT}/carmaintenance/header
    )
    
    # Platform-specific libraries for RASP test
    if(WIN32)
        target_link_libraries(test_rasp PRIVATE advapi32 crypt32)
    else()
        target_include_directories(test_rasp PRIVATE ${OPENSSL_INCLUDE_DIR})
        target_link_libraries(test_rasp PRIVATE OpenSSL::Crypto)
    endif()
    
    # Install test executables
    install(TARGETS 
        test_runtime_security
        test_hardening
        test_transport_security
        test_storage_encryption
        test_rasp
        RUNTIME DESTINATION tests
    )
    
    # Enable CTest
    enable_testing()
    
    # Add tests to CTest
    add_test(NAME RuntimeSecurityTest COMMAND test_runtime_security)
    add_test(NAME HardeningTest COMMAND test_hardening)
    add_test(NAME TransportSecurityTest COMMAND test_transport_security)
    add_test(NAME StorageEncryptionTest COMMAND test_storage_encryption)
    add_test(NAME RASPTest COMMAND test_rasp)
    
    message(STATUS "Test executables configured:")
    message(STATUS "  - test_runtime_security (Kişi-2)")
    message(STATUS "  - test_hardening (Kişi-4)")
    message(STATUS "  - test_transport_security (Kişi-3)")
    message(STATUS "  - test_storage_encryption (Kişi-3)")
    message(STATUS "  - test_rasp (Kişi-5)")
    message(STATUS "CTest tests registered successfully")
    message(STATUS "========================================")
endif()
