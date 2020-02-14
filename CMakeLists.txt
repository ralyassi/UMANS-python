# Crowd Simulator Engine
# Copyright (C) 2018 - Inria Rennes - Rainbow - Julien Pettre
#
# This program is free software; you can redistribute it and/or
# modify it under the terms of the GNU General Public License
# as published by the Free Software Foundation; either version 3
# of the License, or (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program. If not, see <https://www.gnu.org/licenses/>.
#
# Authors: Axel Lopez Gandia, Javad Amirian, Florian Berton,
# Julien Legros, Lucas Pelerin, Beatriz Cabrero Daniel, Fabien Grzeskowiak, 
# Alicia Nicás Miquel, Alexandre Bonneau, Wouter Van toll, Benjamin Niay.
#
# Contact: crowd_group@inria.fr

cmake_minimum_required( VERSION 2.8 )
project( CrowdSimulator )
set (CMAKE_CXX_STANDARD 14)

#set(EXECUTABLE_OUTPUT_PATH bin/${CMAKE_BUILD_TYPE})

# === Include 3rd-party code

include_directories( ./include )
include_directories(./3rd-party/tinyxml/ ./3rd-party/nanoflann/)

#link_directories( ./lib/${CMAKE_BUILD_TYPE} )

file( GLOB_RECURSE source_files src/* include/*)
file( GLOB_RECURSE 3rd_party 3rd-party/tinyxml/* 3rd-party/nanoflann/*)

# === Use multithreading?

option(OCSR_USE_MULTITHREADING "Allow the program to use multiple parallel threads" ON)
if (OCSR_USE_MULTITHREADING)
	if (MSVC)
	  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /MP /openmp")
	else()
	  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fopenmp")
    endif (MSVC)
endif(OCSR_USE_MULTITHREADING)

# === Linux compatibility compiler option

if (NOT MSVC)
	add_definitions(-fPIC)
endif()                     #

# === Engine project: a static library that performs the simulation

add_library(Engine STATIC ${source_files} ${3rd_party})

# === Console application

if (WIN32)
	add_executable(OCSR_ConsoleApplication_Windows main.cpp)
	target_link_libraries(OCSR_ConsoleApplication_Windows Engine)
else()
	add_executable(OCSR_ConsoleApplication_Linux main.cpp)
	target_link_libraries(OCSR_ConsoleApplication_Linux Engine)
endif()

# === Dynamic library (e.g. a DLL on Windows) to include into other programs

add_library(OCSR_Library SHARED "APIFunctions.h" "APIFunctions.cpp")
target_link_libraries(OCSR_Library Engine)

# === Clean up the project's directory structure

foreach(_source IN ITEMS ${source_files})
    get_filename_component(_source_path "${_source}" PATH)
    file(RELATIVE_PATH _source_path_rel "${CMAKE_CURRENT_SOURCE_DIR}" "${_source_path}")
	string(REPLACE "include/" "" _source_path_rel ${_source_path_rel})
	string(REPLACE "src/" "" _source_path_rel ${_source_path_rel})
    string(REPLACE "/" "\\" _group_path "${_source_path_rel}")
    source_group("${_group_path}" FILES "${_source}")
endforeach()
source_group("3rd-party" FILES ${3rd_party})
