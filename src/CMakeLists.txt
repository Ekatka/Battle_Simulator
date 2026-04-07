cmake_minimum_required(VERSION 3.10)
project(StrategyBattle)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

include(FetchContent)

FetchContent_Declare(
  spdlog
  GIT_REPOSITORY https://github.com/gabime/spdlog
  GIT_TAG v1.15.1
)
FetchContent_MakeAvailable(spdlog)

add_executable(StrategyBattle 
    GameManager.cpp 
    StrategyParser.cpp
    Calculator.cpp
    Evaluator.cpp
    main.cpp
    Unit.cpp
    Terrain.cpp
)

target_link_libraries(StrategyBattle PRIVATE spdlog::spdlog)

