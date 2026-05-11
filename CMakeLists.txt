cmake_minimum_required(VERSION 4.2)
project(crypt VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(SDL3 REQUIRED CONFIG)
find_package(SDL3_image REQUIRED CONFIG)
find_package(SDL3_ttf REQUIRED CONFIG)
find_package(OpenGL REQUIRED)

add_library(glad STATIC vendor/glad/src/glad.c)

target_include_directories(glad PUBLIC vendor/glad/include)

add_subdirectory(vendor/glm)

file(GLOB SOURCES CONFIGURE_DEPENDS src/*.cpp src/engine/*.cpp src/engine/scene/*.cpp)

add_executable(crypt ${SOURCES})

target_include_directories(crypt PRIVATE vendor/tinygltf)

target_include_directories(crypt PRIVATE
    vendor/glad/include
)


target_link_libraries(crypt PRIVATE SDL3::SDL3 SDL3_image::SDL3_image SDL3_ttf::SDL3_ttf glad OpenGL::GL glm::glm)

add_custom_command(TARGET crypt POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
		${CMAKE_SOURCE_DIR}/assets
		$<TARGET_FILE_DIR:crypt>/assets
	COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/shaders
        $<TARGET_FILE_DIR:crypt>/shaders
)
