cmake_minimum_required(VERSION 3.16)

project(mqtt_native_examples LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(PkgConfig REQUIRED)

pkg_check_modules(MOSQUITTO QUIET libmosquitto)

if(MOSQUITTO_FOUND)
	set(MOSQUITTO_INCLUDE_ARGS ${MOSQUITTO_INCLUDE_DIRS})
	set(MOSQUITTO_LIBRARY_ARGS ${MOSQUITTO_LIBRARIES})
	set(MOSQUITTO_LINK_DIR_ARGS ${MOSQUITTO_LIBRARY_DIRS})
	set(MOSQUITTO_COMPILE_ARGS ${MOSQUITTO_CFLAGS_OTHER})
else()
	find_path(MOSQUITTO_INCLUDE_DIR mosquitto.h)
	find_library(MOSQUITTO_LIBRARY mosquitto)

	if(NOT MOSQUITTO_INCLUDE_DIR OR NOT MOSQUITTO_LIBRARY)
		message(FATAL_ERROR
			"libmosquitto not found. Install the development package first, for example: sudo apt install libmosquitto-dev")
	endif()

	set(MOSQUITTO_INCLUDE_ARGS ${MOSQUITTO_INCLUDE_DIR})
	set(MOSQUITTO_LIBRARY_ARGS ${MOSQUITTO_LIBRARY})
	set(MOSQUITTO_LINK_DIR_ARGS)
	set(MOSQUITTO_COMPILE_ARGS)
endif()

add_executable(mqtt_sub src/mqtt_sub.cpp)
target_include_directories(mqtt_sub PRIVATE ${MOSQUITTO_INCLUDE_ARGS})
target_link_directories(mqtt_sub PRIVATE ${MOSQUITTO_LINK_DIR_ARGS})
target_link_libraries(mqtt_sub PRIVATE ${MOSQUITTO_LIBRARY_ARGS})
target_compile_options(mqtt_sub PRIVATE ${MOSQUITTO_COMPILE_ARGS})

add_executable(mqtt_pub src/mqtt_pub.cpp)
target_include_directories(mqtt_pub PRIVATE ${MOSQUITTO_INCLUDE_ARGS})
target_link_directories(mqtt_pub PRIVATE ${MOSQUITTO_LINK_DIR_ARGS})
target_link_libraries(mqtt_pub PRIVATE ${MOSQUITTO_LIBRARY_ARGS})
target_compile_options(mqtt_pub PRIVATE ${MOSQUITTO_COMPILE_ARGS})