cmake_minimum_required(VERSION 4.3)
project(Snapshotv2)

set(CMAKE_CXX_STANDARD 17)

add_executable(Snapshotv2 main.cpp
        Entities.cpp
        Entities.h
        SaveSystem.cpp
        SaveSystem.h
        EntitiesClass/Entities_Chest.cpp
        EntitiesClass/Entities_Chest.h
        EntitiesClass/Entities_Key.cpp
        EntitiesClass/Entities_Key.h
        EntitiesClass/Entities_Door.cpp
        EntitiesClass/Entities_Door.h
)

target_link_directories(Snapshotv2 PRIVATE nlohmann)