cmake_minimum_required(VERSION 3.16)
project(NetworkConfigGenerator VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Options de compilation
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -pedantic")
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")

# Trouver les packages requis
find_package(nlohmann_json QUIET)
if(NOT nlohmann_json_FOUND)
    # Fallback pour inclure nlohmann/json via FetchContent si pas trouvé
    include(FetchContent)
    FetchContent_Declare(
        nlohmann_json
        GIT_REPOSITORY https://github.com/nlohmann/json.git
        GIT_TAG v3.11.2
    )
    FetchContent_MakeAvailable(nlohmann_json)
endif()

# Répertoires d'inclusion
include_directories(include)

# Sources
set(SOURCES
    src/main.cpp
    src/ConfigGenerator.cpp
    src/VendorTemplate.cpp
    src/ConfigValidator.cpp
    src/VersionManager.cpp
    src/NetworkDevice.cpp
    src/vendors/CiscoTemplate.cpp
    src/vendors/JuniperTemplate.cpp
    src/vendors/HuaweiTemplate.cpp
)

# Headers
set(HEADERS
    include/ConfigGenerator.h
    include/VendorTemplate.h
    include/ConfigValidator.h
    include/VersionManager.h
    include/NetworkDevice.h
    include/vendors/CiscoTemplate.h
    include/vendors/JuniperTemplate.h
    include/vendors/HuaweiTemplate.h
)

# Exécutable principal
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Lier les bibliothèques
target_link_libraries(${PROJECT_NAME} PRIVATE nlohmann_json::nlohmann_json)

# Tests (optionnel)
option(BUILD_TESTS "Build tests" ON)
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# Installation
install(TARGETS ${PROJECT_NAME} DESTINATION bin)
install(DIRECTORY templates/ DESTINATION share/${PROJECT_NAME}/templates)