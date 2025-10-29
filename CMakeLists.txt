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
  set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g -O0 ${COMP_WARNINGS}")
  set(CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG} -g -O0 ${COMP_WARNINGS}")
  set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} ${COMP_WARNINGS}")

elseif("${CMAKE_CXX_COMPILER_ID}" STREQUAL "MSVC")
  message(STATUS "[${ROOT}] Setting Windows C/C++ Flags")
  # Use /MD for dynamic runtime library to match SQLite
  set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /MDd")
  set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /MD")
  set(CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG} /MDd")
  set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE} /MD")
else()
  message(WARNING "[${ROOT}] Not supported with the current compiler.")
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
        target_link_libraries(carmaintenance_simple PUBLIC 
            ${SQLITE3_LIBRARIES}
            crypto    # OpenSSL libcrypto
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
