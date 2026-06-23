# UMANS: Unified Microscopic Agent Navigation Simulator
# MIT License
# Copyright (C) 2018-2020  Centre Inria de l'Université de Rennes - Rainbow - Julien Pettré
# 
# Permission is hereby granted, free of charge, to any person obtaining
# a copy of this software and associated documentation files (the
# "Software"), to deal in the Software without restriction, including
# without limitation the rights to use, copy, modify, merge, publish,
# distribute, sublicense, and/or sell copies of the Software, and to
# permit persons to whom the Software is furnished to do so, subject
# to the following conditions:
# 
# The above copyright notice and this permission notice shall be
# included in all copies or substantial portions of the Software.
# 
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
# EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES
# OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
# NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE
# LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN
# ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
# CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
# 
# Contact: crowd_group@inria.fr
# Website: https://project.inria.fr/crowdscience/
# See the file AUTHORS.md for a list of all contributors.

cmake_minimum_required( VERSION 3.16 )
project( UMANS )
set (CMAKE_CXX_STANDARD 17)

# Suppress OpenGL deprecation warnings on macOS
add_compile_definitions(GL_SILENCE_DEPRECATION)

# === Enable testing
option(UMANS_BUILD_TESTS "Build unit tests with Google Test" ON)
if(UMANS_BUILD_TESTS)
	enable_testing()
	include(FetchContent)
	FetchContent_Declare(
		googletest
		GIT_REPOSITORY https://github.com/google/googletest.git
		GIT_TAG v1.14.0
	)
	# For Windows: Prevent overriding the parent project's compiler/linker settings
	set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
	FetchContent_MakeAvailable(googletest)
endif()

# Coverage support
option(COVERAGE "Enable code coverage reporting" OFF)
if(COVERAGE)
	if(CMAKE_COMPILER_IS_GNUCXX)
		add_compile_options(--coverage)
		set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} --coverage")
		set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} --coverage")
	elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
		add_compile_options(-fprofile-instr-generate -fcoverage-mapping)
		set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -fprofile-instr-generate")
		set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} -fprofile-instr-generate")
	endif()
endif()

# Output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

file( GLOB_RECURSE src_All src/*)
file( GLOB_RECURSE src_Engine src/Engine/* src/3rd-party/* )
file( GLOB_RECURSE src_Library src/Library/* )
file( GLOB_RECURSE src_ConsoleApplication src/ConsoleApplication/* )
file( GLOB_RECURSE src_GUI src/GUI/* )

# --- ensure that certain directories are recognized in "#include <...>" lines
include_directories( ./src/ ./src/Engine/)

# === Include the GUI application (which requires Qt)?

option(UMANS_USE_GUI_APPLICATION "Include a GUI demo application (which relies on Qt)" ON)

# === Get Git information
## Extra info here : http://xit0.org/2013/04/cmake-use-git-branch-and-commit-details-in-project/

# Add Include/CMakeList.txt whom generate the git version label
add_subdirectory(${CMAKE_SOURCE_DIR}/src/include/)

# Add header
include_directories(${CMAKE_BINARY_DIR}/generated)
include_directories(${CMAKE_SOURCE_DIR}/Include)

# === Use multithreading?

option(UMANS_USE_MULTITHREADING "Allow the program to use multiple parallel threads" ON)
if (UMANS_USE_MULTITHREADING)
	if (MSVC)
	  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /MP /openmp")
	elseif (APPLE)
	  # macOS with Homebrew libomp
	  if(EXISTS /opt/homebrew/opt/libomp)
		include_directories(/opt/homebrew/opt/libomp/include)
		link_directories(/opt/homebrew/opt/libomp/lib)
		set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Xpreprocessor -fopenmp")
		set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -lomp")
		set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} -lomp")
	  elseif(EXISTS /usr/local/opt/libomp)
		include_directories(/usr/local/opt/libomp/include)
		link_directories(/usr/local/opt/libomp/lib)
		set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Xpreprocessor -fopenmp")
		set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -lomp")
		set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} -lomp")
	  else()
		message(WARNING "libomp not found. Install it with: brew install libomp. Multithreading will be disabled.")
	  endif()
	else()
	  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fopenmp")
    endif ()
endif (UMANS_USE_MULTITHREADING)

# === Linux compatibility compiler option

if (NOT MSVC)
	if (APPLE)
		add_definitions(-O3 -fPIC)
	else()
		add_definitions(-O3 -lstdc++fs -fPIC)
	endif()
endif() 

# === Engine project: a static library that performs the simulation

add_library(Engine STATIC ${src_Engine})

# === pybind11 Python module (umans) — added for the SocialNav reference planner (boost-free) ===

option(WITH_PYBIND11_API "Build the pybind11 Python module (umans), no Boost needed" OFF)
if (WITH_PYBIND11_API)
	find_package(pybind11 CONFIG REQUIRED)
	pybind11_add_module(umans src/PyBind/pybind_umans.cpp ${src_Engine})
	target_include_directories(umans PRIVATE ./src ./src/Engine)
	if (UMANS_USE_MULTITHREADING)
		find_package(OpenMP)
		if (OpenMP_CXX_FOUND)
			target_link_libraries(umans PRIVATE OpenMP::OpenMP_CXX)
		endif()
	endif()
	install(TARGETS umans LIBRARY DESTINATION .)  # for pip / scikit-build-core wheels
endif(WITH_PYBIND11_API)

# === Console application

if (WIN32)
	add_executable(UMANS-ConsoleApplication-Windows ${src_ConsoleApplication})
	target_link_libraries(UMANS-ConsoleApplication-Windows Engine)
else()
	add_executable(UMANS-ConsoleApplication-Linux  ${src_ConsoleApplication})
	target_link_libraries(UMANS-ConsoleApplication-Linux Engine)
endif()

# === Dynamic library (e.g. a DLL on Windows) to include into other programs

add_library(UMANS-Library SHARED ${src_Library})
target_link_libraries(UMANS-Library Engine)

# === Qt demo project (if enabled)

if (UMANS_USE_GUI_APPLICATION)

	# necessary: gives the path to GUI src files to qt autogen files
	include_directories( ./src/GUI/ )

	# set autogen variables for qt
	set(CMAKE_INCLUDE_CURRENT_DIR ON)
	set(CMAKE_AUTOUIC ON)
	set(CMAKE_AUTOMOC ON)
	set(CMAKE_AUTORCC ON)
	
	# find relevant packages
	find_package(Qt6Core REQUIRED)
	find_package(Qt6Widgets REQUIRED)
	find_package(Qt6OpenGLWidgets REQUIRED)
	find_package(OpenGL REQUIRED)

	# --- include the Qt resources, so that the application icon gets shown
	set(UI_RESOURCES src/GUI/UMANSQtGuiApplication.qrc)
	qt_add_resources(UI_RESOURCES_RCC ${UI_RESOURCES})
	
	# --- define the project itself
	add_executable(UMANS-GUI src/GUI/main.cpp ${src_GUI} ${UI_RESOURCES_RCC} ${UI_HEADERS})

	# --- the project depends on some libraries
	target_link_libraries(UMANS-GUI Engine Qt6::Core Qt6::Widgets Qt6::OpenGLWidgets ${OPENGL_LIBRARIES})

	# --- post-build command: copy the required Qt DLLs, to prevent runtime errors
	add_custom_command(TARGET UMANS-GUI POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:Qt6::Core> $<TARGET_FILE_DIR:UMANS-GUI>
		COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:Qt6::Gui> $<TARGET_FILE_DIR:UMANS-GUI>
		COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:Qt6::Widgets> $<TARGET_FILE_DIR:UMANS-GUI>
		)

endif (UMANS_USE_GUI_APPLICATION)

# === Test executable

add_executable(UMANS-TestLocalSearch test/TestLocalSearch.cpp)
target_link_libraries(UMANS-TestLocalSearch Engine)

# === Benchmark executable

add_executable(UMANS-Benchmark benchmark_runner.cpp)
target_link_libraries(UMANS-Benchmark Engine)

# === Google Test Suite

if(UMANS_BUILD_TESTS)
	# Unit tests
	add_executable(UMANS-Tests
		test/unit/tools/test_Vector2D.cpp
		test/unit/tools/test_HelperFunctions.cpp
		test/unit/tools/test_LocalSearch.cpp
		test/unit/tools/test_Polygon2D.cpp
		test/unit/tools/test_TrajectoryCSVWriter.cpp
		test/unit/tools/test_Matrix.cpp
		test/unit/core/test_AgentKDTree.cpp
		test/unit/core/test_Agent.cpp
		test/unit/core/test_Policy.cpp
		test/unit/core/test_PolicyFactoryXml.cpp
		test/unit/core/test_CostFunction.cpp
		test/unit/core/test_CostFunctionParameters.cpp
		test/unit/core/test_WorldToric.cpp
		test/unit/core/test_WorldBase.cpp
		test/unit/core/test_WorldInfinite.cpp
		test/unit/costfunctions/test_ORCA.cpp
		test/unit/costfunctions/test_RVO.cpp
		test/unit/costfunctions/test_SocialForcesAvoidance.cpp
		test/unit/costfunctions/test_Moussaid.cpp
		test/unit/costfunctions/test_Karamouzas.cpp
		test/unit/costfunctions/test_PowerLaw.cpp
		test/unit/costfunctions/test_FOEAvoidance.cpp
		test/unit/costfunctions/test_GenericCost.cpp
		test/unit/costfunctions/test_GoalReachingForce.cpp
		test/unit/costfunctions/test_PLEdestrians.cpp
		test/unit/costfunctions/test_Paris.cpp
		test/unit/costfunctions/test_RandomFunction.cpp
		test/unit/costfunctions/test_TtcaDca.cpp
		test/unit/costfunctions/test_VanToll.cpp
	)
	
	target_link_libraries(UMANS-Tests
		Engine
		GTest::gtest_main
	)
	
	include(GoogleTest)
	gtest_discover_tests(UMANS-Tests)
endif()

# === Clean up the project's directory structure

foreach(_source IN ITEMS ${src_All})
    get_filename_component(_source_path "${_source}" PATH)
    file(RELATIVE_PATH _source_path_rel "${CMAKE_CURRENT_SOURCE_DIR}/src/" "${_source_path}")
    string(REPLACE "/" "\\" _group_path "${_source_path_rel}")
    source_group("${_group_path}" FILES "${_source}")
endforeach()

