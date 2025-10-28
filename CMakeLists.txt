cmake_minimum_required(VERSION 3.10)
project(ParallelMatrixMultiplication)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add compile flags
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -O3")

# Try to find OpenMP
find_package(OpenMP)
if(OpenMP_CXX_FOUND)
    message(STATUS "OpenMP found!")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fopenmp")
else()
    message(WARNING "OpenMP not found. OpenMP parallel version will use sequential fallback.")
endif()

# Source files
set(SOURCES
    main.cpp
    matrix_multiply.cpp
)

set(HEADERS
    matrix_multiply.h
)

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Link OpenMP if available
if(OpenMP_CXX_FOUND)
    target_link_libraries(${PROJECT_NAME} OpenMP::OpenMP_CXX)
endif()

# Optional: Add thread library explicitly (though it's usually linked automatically)
target_link_libraries(${PROJECT_NAME} pthread)

# Install target (optional)
install(TARGETS ${PROJECT_NAME} DESTINATION bin)
