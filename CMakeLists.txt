cmake_minimum_required( VERSION 2.8 )
project( CrowdSimulator )

set(EXECUTABLE_OUTPUT_PATH bin/${CMAKE_BUILD_TYPE})

include_directories( ./include )

link_directories( ./lib/${CMAKE_BUILD_TYPE} )

if (WIN32)
	include_directories( C:/local )
endif (WIN32)

file( GLOB_RECURSE source_files src/* include/* )

add_executable( my_app ${source_files} include/obstacle/Obstacle.cpp include/obstacle/Obstacle.h include/crowdSimulator/CrowdSimulator.cpp include/crowdSimulator/CrowdSimulator.h include/policy/Policy.cpp include/policy/Policy.h)
