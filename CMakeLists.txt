cmake_minimum_required(VERSION 4.1)
project(Contact_Manager)

set(CMAKE_CXX_STANDARD 20)

add_executable(Contact_Manager main.cpp
        Contact_GX.cpp
        Contact_GX.h
        DoublyLinkedList_GX.cpp
        DoublyLinkedList_GX.h
        BST_GX.cpp
        BST_GX.h
        HashTable_GX.cpp
        HashTable_GX.h
        )
