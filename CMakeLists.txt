cmake_minimum_required(VERSION 3.10)
project(velodyne_preprocessing)

set(CMAKE_CXX_STANDARD 14)

# Find required packages
find_package(PCL REQUIRED)
find_package(Eigen3 REQUIRED)
find_package(Boost REQUIRED COMPONENTS filesystem system)

# Find libpcap
find_package(PkgConfig REQUIRED)
pkg_check_modules(PCAP REQUIRED libpcap)

# Include directories
include_directories(
    ${PCL_INCLUDE_DIRS}
    ${EIGEN3_INCLUDE_DIR}
    ${Boost_INCLUDE_DIRS}
    ${PCAP_INCLUDE_DIRS}
    .
)

# Link directories
link_directories(${PCL_LIBRARY_DIRS})

# Add definitions
add_definitions(${PCL_DEFINITIONS})

# Add executable
add_executable(velodyne_preprocessing main.cpp PcapData.cpp)

# Link libraries
target_link_libraries(velodyne_preprocessing
    ${PCL_LIBRARIES}
    ${Boost_LIBRARIES}
    ${PCAP_LIBRARIES}
)
