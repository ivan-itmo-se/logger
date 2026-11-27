add_executable(logger_basic example.cpp)
target_link_libraries(logger_basic PRIVATE logger::logger)