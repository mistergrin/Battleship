cmake_minimum_required(VERSION 3.20)
project(sem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(sem
        main.cpp
        Board.cpp
        Ship.cpp
        Player.cpp
        ConsoleUI.cpp
        ComputerAI.cpp
        Game.cpp
        FleetPlacement.cpp
        FleetPlacement.h
        Coordinate.h
)

include(CTest)

if(BUILD_TESTING)
    add_executable(sem_tests
            tests/catch.cpp
            tests/test_ship.cpp
            tests/test_board.cpp
            tests/test_console_ui.cpp
            tests/test_game_rules.cpp
            Ship.cpp
            Board.cpp
            ConsoleUI.cpp
            ComputerAI.cpp
            FleetPlacement.cpp
    )

    target_include_directories(sem_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    add_test(NAME BattleshipTests COMMAND sem_tests)
    add_executable(sem_turn_tests
            tests/catch.cpp
            tests/test_game_turns.cpp
            Game.cpp
            Board.cpp
            Ship.cpp
            Player.cpp
    )
    target_include_directories(sem_turn_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    add_test(NAME BattleshipTurnTests COMMAND sem_turn_tests)
endif()
