cmake_minimum_required(VERSION 3.16)

# Trouver les packages de test
find_package(GTest QUIET)
if(NOT GTest_FOUND)
    # Fallback pour inclure GoogleTest via FetchContent
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG release-1.12.1
    )
    FetchContent_MakeAvailable(googletest)
endif()

# Sources des tests
set(TEST_SOURCES
    test_main.cpp
    test_NetworkDevice.cpp
    test_VendorTemplate.cpp
    test_ConfigValidator.cpp
    test_VersionManager.cpp
    test_ConfigGenerator.cpp
)

# Créer l'exécutable de test
add_executable(NetworkConfigGenerator_tests ${TEST_SOURCES})

# Lier les bibliothèques
target_link_libraries(NetworkConfigGenerator_tests
    PRIVATE
    gtest
    gtest_main
    nlohmann_json::nlohmann_json
)

# Inclure les répertoires source pour les tests
target_include_directories(NetworkConfigGenerator_tests PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)

# Ajouter les sources du projet principal (sans main.cpp)
target_sources(NetworkConfigGenerator_tests PRIVATE
    ${CMAKE_SOURCE_DIR}/src/NetworkDevice.cpp
    ${CMAKE_SOURCE_DIR}/src/VendorTemplate.cpp
    ${CMAKE_SOURCE_DIR}/src/ConfigValidator.cpp
    ${CMAKE_SOURCE_DIR}/src/VersionManager.cpp
    ${CMAKE_SOURCE_DIR}/src/ConfigGenerator.cpp
    ${CMAKE_SOURCE_DIR}/src/vendors/CiscoTemplate.cpp
    ${CMAKE_SOURCE_DIR}/src/vendors/JuniperTemplate.cpp
    ${CMAKE_SOURCE_DIR}/src/vendors/HuaweiTemplate.cpp
)

# Découverte automatique des tests
include(GoogleTest)
gtest_discover_tests(NetworkConfigGenerator_tests)