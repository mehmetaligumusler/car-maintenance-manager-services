# tests/aka5g/CMakeLists.txt

# Test modülünün kök dizinlerini ayarlayın
set(ROOT src/tests)
set(TESTNAME carmaintenance)
set(EXENAME ${TESTNAME}_tests)

message(STATUS "[${ROOT}/${TESTNAME}] Module Tests...")

# Header dosyaları
file(GLOB LIB_HEADERS
  "${CMAKE_CURRENT_SOURCE_DIR}/*.h"
  "${CMAKE_CURRENT_SOURCE_DIR}/*.hpp")

# Sadece ana test dosyasını derle (diğerleri include edilir)
set(LIB_SOURCES
  "${CMAKE_CURRENT_SOURCE_DIR}/carmaintenance_test.cpp")

# Dosyaları proje içinde gruplandır
source_group("header" FILES ${LIB_HEADERS})
source_group("src" FILES ${LIB_SOURCES})

# Test özelliğini etkinleştir
enable_testing()

# aka5g test hedefini tanımla
add_executable(${EXENAME} ${LIB_HEADERS} ${LIB_SOURCES})

# Gerekli başlık dosyalarını dahil et
target_include_directories(${EXENAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../../utility/header
    ${CMAKE_CURRENT_SOURCE_DIR}/../../carmaintenance/header
    ${CMAKE_CURRENT_SOURCE_DIR}/../../carmaintenance/src
    ${CMAKE_CURRENT_SOURCE_DIR})

# Testlerde kullanılan kütüphaneleri ekle
target_link_libraries(${EXENAME} PRIVATE carmaintenance utility gtest gtest_main)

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
