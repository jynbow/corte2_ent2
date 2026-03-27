cmake_minimum_required(VERSION 3.20)
project(corte2_ent2)

set(CMAKE_CXX_STANDARD 20)

add_executable(problema1_auth
        problema1_auth/main.cpp
)

add_executable(problema2_exam
        problema2_exam/main.cpp
)

add_executable(problema3_squarecode
        problema3_squarecode/main.cpp
)

add_executable(problema4_bank
        problema4_bank/main.cpp
)
target_link_libraries(problema4_bank PRIVATE -lpthread)
