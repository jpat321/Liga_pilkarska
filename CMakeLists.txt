cmake_minimum_required(VERSION 3.10)
project(liga_pilkarska CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(liga src/main.cpp)

# program wczytuje "dane/superlig_dane.csv" wzgledem folderu, z ktorego jest uruchamiany,
# wiec kopiujemy folder dane do folderu budowania
file(COPY ${CMAKE_SOURCE_DIR}/dane DESTINATION ${CMAKE_BINARY_DIR})
