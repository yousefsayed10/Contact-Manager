cmake_minimum_required(VERSION 3.30)

project(Contact_Manager LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(Contact_Manager
        main.cpp

        Contact_GX.cpp
        Contact_GX.h

        DoublyLinkedList_GX.cpp
        DoublyLinkedList_GX.h

        BST_GX.cpp
        BST_GX.h

        HashTable_GX.cpp
        HashTable_GX.h

        RecentlyViewed_GX.cpp
        RecentlyViewed_GX.h

        Trie_GX.cpp
        Trie_GX.h
)