cmake_minimum_required(VERSION 4.1)
project(BookLog)

set(CMAKE_CXX_STANDARD 17)

include_directories(.)

add_executable(BookLog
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
)