###########################################################################
# CMakeLists.txt generated for component sigbuff
# Product type: STATIC library
###########################################################################
cmake_minimum_required(VERSION 3.12)
project(sigbuff)

# Propagate the CMAKE_EXPORT_COMPILE_COMMANDS variable from the 
# environment if it is defined as an environment variable, but not as a 
# CMake variable. This is to work around a bug in CMake 3.19 when the 
# "NMake Makefiles" generator is selected.
if(DEFINED ENV{CMAKE_EXPORT_COMPILE_COMMANDS} AND NOT DEFINED CMAKE_EXPORT_COMPILE_COMMANDS)
    set(CMAKE_EXPORT_COMPILE_COMMANDS $ENV{CMAKE_EXPORT_COMPILE_COMMANDS})
endif()

# Define common variables that are used within the whole project.
set(SYSLIB_PREFIX $<IF:$<AND:$<BOOL:${WIN32}>,$<NOT:$<BOOL:${MINGW}>>>,lib,>)

###########################################################################
## Path variables
###########################################################################
# Derive an absolute path to the code generation anchor folder.
get_filename_component(START_DIR ../../.. ABSOLUTE)

# Special directories defined by using CACHE variables can be overridden 
# by setting the variable from the command line, e.g.,
# 
# 	cmake . -DMATLAB_ROOT=/path/to/another/matlab/root
set(MATLAB_ROOT C:/Program\ Files/MATLAB/R2023b CACHE PATH "")

# Additional variables that are defined conditionally.
if("${CMAKE_CURRENT_BINARY_DIR}" STREQUAL "${CMAKE_CURRENT_SOURCE_DIR}")
    set(BINARY_START_DIR "${START_DIR}")
else()
    set(BINARY_START_DIR "${CMAKE_BINARY_DIR}")
endif()

###########################################################################
## System Libraries
###########################################################################
find_library(FOUND_LIBM m NO_SYSTEM_ENVIRONMENT_PATH PATHS ${CMAKE_C_IMPLICIT_LINK_DIRECTORIES} ${CMAKE_CXX_IMPLICIT_LINK_DIRECTORIES})
find_library(FOUND_LIBSTDCXX stdc++ NO_SYSTEM_ENVIRONMENT_PATH PATHS ${CMAKE_C_IMPLICIT_LINK_DIRECTORIES} ${CMAKE_CXX_IMPLICIT_LINK_DIRECTORIES})

###########################################################################
## Target definition and commands
###########################################################################

# Definition of target "sigbuff".
add_library(sigbuff STATIC ${START_DIR}/codegen/lib/sigbuff/rt_nonfinite.cpp
    ${START_DIR}/codegen/lib/sigbuff/rtGetNaN.cpp
    ${START_DIR}/codegen/lib/sigbuff/rtGetInf.cpp
    ${START_DIR}/codegen/lib/sigbuff/sigbuff_initialize.cpp
    ${START_DIR}/codegen/lib/sigbuff/sigbuff_terminate.cpp
    ${START_DIR}/codegen/lib/sigbuff/sigbuff.cpp
    ${START_DIR}/codegen/lib/sigbuff/cat.cpp)

# Set properties for target "sigbuff".
set_target_properties(sigbuff PROPERTIES PREFIX ""
    POSITION_INDEPENDENT_CODE ON
    RUNTIME_OUTPUT_DIRECTORY "${BINARY_START_DIR}/codegen/lib/sigbuff/$<0:>"
    LIBRARY_OUTPUT_DIRECTORY "${BINARY_START_DIR}/codegen/lib/sigbuff/$<0:>"
    ARCHIVE_OUTPUT_DIRECTORY "${BINARY_START_DIR}/codegen/lib/sigbuff/$<0:>")

# Specify language features required for target "sigbuff".
target_compile_features(sigbuff PUBLIC cxx_std_11)

# Specify compiler preprocessor definitions for target "sigbuff".
target_compile_definitions(sigbuff PRIVATE -DMODEL=sigbuff)

# Specify include directories for target "sigbuff".
target_include_directories(sigbuff PUBLIC $<BUILD_INTERFACE:${START_DIR}/codegen/lib/sigbuff>
    $<INSTALL_INTERFACE:$<INSTALL_PREFIX>/codegen/lib/sigbuff>
    $<BUILD_INTERFACE:${START_DIR}>
    $<INSTALL_INTERFACE:$<INSTALL_PREFIX>>
    $<BUILD_INTERFACE:${MATLAB_ROOT}/extern/include>)

# Specify library link dependencies for target "sigbuff".  CMake generator 
# expressions are used to create a CMakeLists.txt file that supports 
# multiple platforms with differently named system library dependencies.
target_link_libraries(sigbuff INTERFACE $<$<BOOL:${FOUND_LIBM}>:m>
    $<$<BOOL:${FOUND_LIBSTDCXX}>:stdc++>)


###########################################################################
## Build success message
###########################################################################
add_custom_command(TARGET sigbuff POST_BUILD
     COMMAND ${CMAKE_COMMAND} -E cmake_echo_color --cyan "\\#\\#\\# Created STATIC library: $<TARGET_FILE:sigbuff>")

###########################################################################
## Call toolchain hook function if defined
###########################################################################
if(COMMAND toolchain_target_hook)
    toolchain_target_hook(sigbuff)
endif()
