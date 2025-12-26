cmake_minimum_required(VERSION 3.10)
project(TitleChanger)

# !!! CHANGE THIS TO YOUR ACTUAL BAKKESMOD FOLDER PATH !!!
set(BAKKESMOD_PATH "C:/Users/USERNAME/AppData/Roaming/bakkesmod/bakkesmod")

include_directories("${BAKKESMOD_PATH}/bakkesmodsdk/include")
link_directories("${BAKKESMOD_PATH}/bakkesmodsdk/lib")

add_library(${PROJECT_NAME} SHARED TitleChanger.cpp)

target_link_libraries(${PROJECT_NAME} BakkesModSDK)

# Automate: This copies the DLL to your plugins folder every time you build
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:${PROJECT_NAME}> "${BAKKESMOD_PATH}/plugins/${PROJECT_NAME}.dll"
)