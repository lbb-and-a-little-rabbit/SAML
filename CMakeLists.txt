cmake_minimum_required(VERSION 3.26)
project(SAML)
set(CMAKE_CXX_STANDARD 20)

set(INCLUDE_PATH ${PROJECT_SOURCE_DIR}/include)
set(STATIC_LIB_PATH ${PROJECT_SOURCE_DIR}/lib)
set(SHARED_LIB_PATH ${PROJECT_SOURCE_DIR}/bin)

add_subdirectory(src/Super_Calculator)

# ---------- install headers ----------
install(
    DIRECTORY include/
    DESTINATION include
)

# ---------- install libraries ----------
install(
    TARGETS calc_static calc_shared
    EXPORT SAMLTargets
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

# ---------- export targets ----------
install(
    EXPORT SAMLTargets
    FILE SAMLTargets.cmake
    NAMESPACE SAML::
    DESTINATION lib/cmake/SAML
)

# ---------- package config ----------
include(CMakePackageConfigHelpers)

write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/SAMLConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(
    FILES
        ${CMAKE_CURRENT_SOURCE_DIR}/cmake/SAMLConfig.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/SAMLConfigVersion.cmake
    DESTINATION lib/cmake/SAML
)