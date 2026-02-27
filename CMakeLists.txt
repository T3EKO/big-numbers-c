cmake_minimum_required(VERSION 3.16)

project(big-numbers LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(big-numbers main.cpp
    orderedpair.h
    pairless.cpp
    strings.h
    biguint.h
    tests.cpp
    biguint_math.h
    tests.h )

include(GNUInstallDirs)
install(TARGETS big-numbers
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
