add_subdirectory(test)

add_library(Manager Manager.cpp)
target_compile_options(Manager PRIVATE --coverage -O0 -g)
target_link_options(Manager  PRIVATE --coverage)