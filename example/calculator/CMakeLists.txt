cmake_minimum_required(VERSION 3.26)
project(SAML_example)

find_package(SAML REQUIRED)

add_executable(example basic.cpp)
target_link_libraries(example PRIVATE SAML::calc)
