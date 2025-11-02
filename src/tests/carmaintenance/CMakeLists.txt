# tests/aka5g/CMakeLists.txt

# Test modülünün kök dizinlerini ayarlayın
set(ROOT src/tests)
set(TESTNAME carmaintenance)
set(EXENAME ${TESTNAME}_tests)

message(STATUS "[${ROOT}/${TESTNAME}] Module Tests...")

# Başlık ve kaynak dosyaları otomatik olarak topla
file(GLOB LIB_HEADERS
  "${CMAKE_CURRENT_SOURCE_DIR}/*.h"
  "${CMAKE_CURRENT_SOURCE_DIR}/*.hpp")

file(GLOB LIB_SOURCES
  "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/*.cc")

# Dosyaları proje içinde gruplandır
source_group("header" FILES ${LIB_HEADERS})
source_group("src" FILES ${LIB_SOURCES})

# Test özelliğini etkinleştir
enable_testing()

# Security module source files to link
set(SECURITY_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/../../carmaintenance/src/runtime_data_security.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../../carmaintenance/src/transport_security.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../../carmaintenance/src/storage_encryption.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../../carmaintenance/src/hardening.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../../carmaintenance/src/rasp.cpp
)

# aka5g test hedefini tanımla (with security modules)
add_executable(${EXENAME} ${LIB_HEADERS} ${LIB_SOURCES} ${SECURITY_SOURCES})

# Gerekli başlık dosyalarını dahil et
target_include_directories(${EXENAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../../utility/header
    ${CMAKE_CURRENT_SOURCE_DIR}/../../carmaintenance/header
    ${CMAKE_CURRENT_SOURCE_DIR})

# Platform-specific crypto libraries
if(WIN32)
    target_link_libraries(${EXENAME} PRIVATE 
        carmaintenance 
        utility 
        gtest 
        gtest_main
        advapi32
        crypt32
    )
else()
    target_link_libraries(${EXENAME} PRIVATE 
        carmaintenance 
        utility 
        gtest 
        gtest_main
        OpenSSL::Crypto
    )
endif()

# Test hedefini CTest ile kaydet
add_test(NAME ${EXENAME} COMMAND ${EXENAME})

# Google Test entegrasyonunu ekle ve testleri keşfet
include(GoogleTest)
gtest_discover_tests(${EXENAME})

# Test dosyasını yüklenebilir hale getir
install(TARGETS ${EXENAME}
        LIBRARY DESTINATION lib
        ARCHIVE DESTINATION lib
        RUNTIME DESTINATION bin)

message(STATUS "[${ROOT}/${TESTNAME}] Added target: ${EXENAME}")
