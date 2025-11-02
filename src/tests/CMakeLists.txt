# tests/CMakeLists.txt

# Download and include GoogleTest
include(FetchContent)

# OFFLINE 
# ----------------------------------------------------------------------------------
# Include GoogleTest
set(GTEST_DIR ${CMAKE_CURRENT_SOURCE_DIR}/googletest)

# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

# Add GoogleTest as a subdirectory
add_subdirectory(${GTEST_DIR} ${CMAKE_CURRENT_BINARY_DIR}/googletest-build EXCLUDE_FROM_ALL)

# Include the Google Test framework
include_directories(${GTEST_DIR}/googletest/include)
# ----------------------------------------------------------------------------------
 
# ONLINE 
# ----------------------------------------------------------------------------------
# FetchContent_Declare(
#   googletest
#   URL https://github.com/google/googletest/archive/release-1.12.1.zip
#   DOWNLOAD_EXTRACT_TIMESTAMP TRUE
# )
# 
# # For Windows: Prevent overriding the parent project's compiler/linker settings
# set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
# FetchContent_MakeAvailable(googletest)
# ----------------------------------------------------------------------------------

# Include the Google Test framework
# include_directories(${gtest_SOURCE_DIR}/include ${gtest_SOURCE_DIR})

# Find OpenSSL for security tests (non-Windows)
if(NOT WIN32)
    if(APPLE)
        set(OPENSSL_ROOT_DIR /opt/homebrew/opt/openssl@3)
    endif()
    find_package(OpenSSL REQUIRED)
endif()

# Utility tests
if(ENABLE_UTILITY)
	add_subdirectory(utility)
endif()

# Car Maintenance tests
if(ENABLE_CARMAINTENANCE_SIMPLE)
	add_subdirectory(carmaintenance)
	add_subdirectory(carmaintenanceapp)
endif()

