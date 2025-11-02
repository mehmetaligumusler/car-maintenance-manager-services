# tests/carmaintenanceapp/CMakeLists.txt

set(ROOT src/tests)
set(TESTNAME carmaintenanceapp)
set(EXENAME ${TESTNAME}_tests)

message(STATUS "[${ROOT}/${TESTNAME}] Module Tests...")

# Collect headers and sources
file(GLOB LIB_HEADERS "${CMAKE_CURRENT_SOURCE_DIR}/*.h" "${CMAKE_CURRENT_SOURCE_DIR}/*.hpp")
file(GLOB LIB_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp" "${CMAKE_CURRENT_SOURCE_DIR}/*.cc")

# Group files
source_group("header" FILES ${LIB_HEADERS})
source_group("src" FILES ${LIB_SOURCES})

# Enable testing
enable_testing()

# Create test executable
add_executable(${EXENAME} ${LIB_HEADERS} ${LIB_SOURCES})

# Include directories
target_include_directories(${EXENAME} PUBLIC
                            ${CMAKE_CURRENT_SOURCE_DIR}/../../utility/header
                            ${CMAKE_CURRENT_SOURCE_DIR}/../../carmaintenance/header
                            ${CMAKE_CURRENT_SOURCE_DIR})

# Link libraries
target_link_libraries(${EXENAME} PRIVATE carmaintenance_simple utility gtest gtest_main)

# Install target
install(TARGETS ${EXENAME}
        LIBRARY DESTINATION lib
        ARCHIVE DESTINATION lib
        RUNTIME DESTINATION bin)

# Google Test integration
include(GoogleTest)
gtest_discover_tests(${EXENAME})

message(STATUS "[${ROOT}/${TESTNAME}] Added target: ${EXENAME}")
