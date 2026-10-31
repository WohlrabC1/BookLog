cmake_minimum_required(VERSION 4.1)
project(M2OEP_cwohlrab)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(M2OEP_cwohlrab
        Audio_Book.cpp
        Audio_Book.h
        Book.cpp
        Book.h
        main.cpp
        Shelf.cpp
        Library.cpp
        Library.h
        Shelf.h
)
add_executable(LibraryServer
        Audio_Book.cpp
        Audio_Book.h
        Book.cpp
        Book.h
        main.cpp
        Shelf.cpp
        Shelf.h
        Library.cpp
        Library.h
        server.cpp
)