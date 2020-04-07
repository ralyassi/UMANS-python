# UMANS: Unified Microscopic Agent Navigation Simulator
# Copyright (C) 2018-2020  Inria Rennes Bretagne Atlantique - Rainbow - Julien Pettré
# 
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program. If not, see <https://www.gnu.org/licenses/>.
#
# Contact: crowd_group@inria.fr
# Website: https://project.inria.fr/crowdscience/
# See the file AUTHORS.md for a list of all contributors.

cmake_minimum_required( VERSION 2.8 )
project( UMANS )
set (CMAKE_CXX_STANDARD 14)

#set(EXECUTABLE_OUTPUT_PATH bin/${CMAKE_BUILD_TYPE})

# === Include 3rd-party code

include_directories( ./include )
include_directories(./3rd-party/tinyxml/ ./3rd-party/nanoflann/ ./3rd-party/ORCA/)

#link_directories( ./lib/${CMAKE_BUILD_TYPE} )

file( GLOB_RECURSE source_files src/* include/*)
file( GLOB_RECURSE 3rd_party 3rd-party/*)

# === include the GUI application (which requires Qt)?

option(UMANS_USE_GUI_APPLICATION "Include a GUI demo application (which relies on Qt)" OFF)

# === Use multithreading?

option(UMANS_USE_MULTITHREADING "Allow the program to use multiple parallel threads" ON)
if (UMANS_USE_MULTITHREADING)
	if (MSVC)
	  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /MP /openmp")
	else()
	  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fopenmp")
    endif ()
endif (UMANS_USE_MULTITHREADING)

# === Linux compatibility compiler option

if (NOT MSVC)
	add_definitions(-fPIC)
endif() 

# === Engine project: a static library that performs the simulation

add_library(Engine STATIC ${source_files} ${3rd_party})

# === Console application

if (WIN32)
	add_executable(UMANS_ConsoleApplication_Windows ConsoleApplication/main.cpp)
	target_link_libraries(UMANS_ConsoleApplication_Windows Engine)
else()
	add_executable(UMANS_ConsoleApplication_Linux ConsoleApplication/main.cpp)
	target_link_libraries(UMANS_ConsoleApplication_Linux Engine)
endif()

# === Dynamic library (e.g. a DLL on Windows) to include into other programs

add_library(UMANS_Library SHARED Library/APIFunctions.h Library/APIFunctions.cpp)
target_link_libraries(UMANS_Library Engine)

# === Qt demo project (if enabled)

if (UMANS_USE_GUI_APPLICATION)

	set(CMAKE_AUTOMOC ON)
	set(CMAKE_AUTOUIC ON)
	set (CMAKE_INCLUDE_CURRENT_DIR ON)
	# --- NOTE: To let this line work, add the following environment variable:
	#	  CMAKE_PREFIX_PATH
	#     with a value such as C:\Qt\5.12.0\msvc2017_64 (depending on your Qt installation)
	find_package(Qt5 COMPONENTS Core Widgets REQUIRED)

	# --- include the Qt resources, so that the application icon gets shown
	set(UI_RESOURCES QtDemo/UMANSQtGuiApplication.qrc )
	qt5_add_resources(UI_RESOURCES_RCC ${UI_RESOURCES})

	# --- define the project itself
	file( GLOB_RECURSE src_QtDemo QtDemo/*)
	add_executable(UMANS_QtDemo QtDemo/main.cpp ${src_QtDemo} ${UI_RESOURCES_RCC})

	# --- the project depends on some libraries
	target_link_libraries(UMANS_QtDemo Engine Qt5::Widgets opengl32.lib glu32.lib)

	# --- post-build command: copy the required Qt DLLs, to prevent runtime errors
	add_custom_command(TARGET UMANS_QtDemo POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:Qt5::Core> $<TARGET_FILE_DIR:UMANS_QtDemo>
		COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:Qt5::Gui> $<TARGET_FILE_DIR:UMANS_QtDemo>
		COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:Qt5::Widgets> $<TARGET_FILE_DIR:UMANS_QtDemo>
		)

endif (UMANS_USE_GUI_APPLICATION)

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
