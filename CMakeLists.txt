cmake_minimum_required(VERSION 3.15)
project(fps_camera)

set(ROOT_DIR ${CMAKE_SOURCE_DIR})

add_executable(fps_camera src/main.cpp src/Shader.h src/Shader.cpp)

target_sources(fps_camera PRIVATE ${ROOT_DIR}/lib/glad/src/glad.c ${ROOT_DIR}/lib/stb_image/stb_image.cpp)

target_include_directories(fps_camera PRIVATE
    ${ROOT_DIR}/lib/glad/include
    ${ROOT_DIR}/lib/glfw/include
    ${ROOT_DIR}/lib/stb_image
	${ROOT_DIR}/lib/glm
)

target_link_libraries(fps_camera PRIVATE
    ${ROOT_DIR}/lib/glfw/lib/glfw3.lib
)

# Копирование папки shaders
add_custom_command(TARGET fps_camera POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/shaders
        $<TARGET_FILE_DIR:fps_camera>/shaders
    COMMENT "Copying shaders..."
)

# Копирование папки additional из корня проекта
if(EXISTS ${CMAKE_SOURCE_DIR}/additional)
    add_custom_command(TARGET fps_camera POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/additional
            $<TARGET_FILE_DIR:fps_camera>/additional
        COMMENT "Copying additional files..."
    )
else()
    message(WARNING "Directory ${CMAKE_SOURCE_DIR}/additional does not exist")
endif()

set_target_properties(fps_camera PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY $<TARGET_FILE_DIR:fps_camera>
)