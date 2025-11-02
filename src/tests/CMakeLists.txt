# tests/CMakeLists.txt

# Download and include GoogleTest (ONLINE MODE)
include(FetchContent)

FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/release-1.12.1.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Include the Google Test framework
include_directories(${gtest_SOURCE_DIR}/include ${gtest_SOURCE_DIR})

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

# Calculator tests
if(ENABLE_CARMAINTENANCE)
	add_subdirectory(carmaintenance)
endif()

