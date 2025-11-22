cmake_minimum_required(VERSION 3.10)

project(BMPfilter C)

# Ustawienie standardu C
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Włączenie debugowania i optymalizacji zerowej
set(CMAKE_C_FLAGS_DEBUG "-ggdb3 -gdwarf-4 -O0")

# Flagi kompilatora dodatkowe (warningi, itd.)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Werror -Wextra -Wno-gnu-folding-constant -Wno-sign-compare -Wno-unused-parameter -Wno-unused-variable -Wshadow")

# Tworzymy plik wykonywalny z filter.c i helpers.c
add_executable(filter filter.c helpers.c)

# Linkowanie biblioteki matematycznej
target_link_libraries(filter m)
