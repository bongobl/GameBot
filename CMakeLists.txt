cmake_minimum_required(VERSION 3.22)

# enable project folders
set_property(GLOBAL PROPERTY USE_FOLDERS ON)
set_property(GLOBAL PROPERTY PREDEFINED_TARGETS_FOLDER "CMake")


##################################   SFML   ##################################

set(BUILD_SHARED_LIBS       ON CACHE BOOL "")
set(SFML_BUILD_AUDIO        OFF CACHE BOOL "")
set(SFML_BUILD_DOC          OFF CACHE BOOL "")
set(SFML_BUILD_EXAMPLES     OFF CACHE BOOL "")
set(SFML_BUILD_GRAPHICS     ON CACHE BOOL "")
set(SFML_BUILD_NETWORK      OFF CACHE BOOL "")
set(SFML_BUILD_TEST_SUITE   OFF CACHE BOOL "")
set(SFML_BUILD_TEST_WINDOW  OFF CACHE BOOL "")

add_subdirectory(external/SFML)

set(SFML_INCLUDE_DIR "${CMAKE_SOURCE_DIR}/external/SFML/include")

##################################   All   ##################################

set(FRAMEWORK_DIR "${CMAKE_SOURCE_DIR}/framework")
set(FRAMEWORK_INCLUDE_DIR "${FRAMEWORK_DIR}/include")
set(FRAMEWORK_SRC_DIR "${FRAMEWORK_DIR}/src")

set(APP_DIR "${CMAKE_SOURCE_DIR}/app")

##################################   Core   ##################################
project(GameBotCore)

set(ALL_INCLUDE_DIRS
	"${FRAMEWORK_INCLUDE_DIR}"
    "${SFML_INCLUDE_DIR}"
)

set(CORE_HEADER_FILES
	"${FRAMEWORK_INCLUDE_DIR}/GameBot/CoreEntry.h"
    "${FRAMEWORK_INCLUDE_DIR}/GameBot/CoreCommon.h"
    "${FRAMEWORK_INCLUDE_DIR}/GameBot/Common.h"
    "${FRAMEWORK_INCLUDE_DIR}/GameBot/CoreAndAPIShared.h"
    "${FRAMEWORK_INCLUDE_DIR}/GameBot/Entity.h"
    "${FRAMEWORK_INCLUDE_DIR}/GameBot/Camera.h"
    "${FRAMEWORK_INCLUDE_DIR}/GameBot/Event.h"
    "${FRAMEWORK_INCLUDE_DIR}/GameBot/Scene.h"
)

set(CORE_SRC_FILES
	"${FRAMEWORK_SRC_DIR}/CoreCommon.cpp"
	"${FRAMEWORK_SRC_DIR}/CoreEntry.cpp"
    "${FRAMEWORK_SRC_DIR}/Entity.cpp"
    "${FRAMEWORK_SRC_DIR}/Camera.cpp"
    "${FRAMEWORK_SRC_DIR}/Event.cpp"
    "${FRAMEWORK_SRC_DIR}/Scene.cpp"
)

add_library(GameBotCore SHARED ${CORE_SRC_FILES} ${CORE_HEADER_FILES})

set_target_properties(GameBotCore PROPERTIES FOLDER "GameBot")
set_target_properties(GameBotCore PROPERTIES PREFIX  "")
target_compile_features(GameBotCore PRIVATE cxx_std_20)
target_include_directories(GameBotCore PRIVATE ${ALL_INCLUDE_DIRS})

target_link_libraries(GameBotCore sfml-graphics)

##################################   API   ##################################
project(GameBotAPI)

set(API_HEADER_FILES
    "${FRAMEWORK_INCLUDE_DIR}/GameBot/Common.h"
	"${FRAMEWORK_INCLUDE_DIR}/GameBot/API.h"
    "${FRAMEWORK_INCLUDE_DIR}/GameBot/CoreAndAPIShared.h"
)

set(API_SRC_FILES
	"${FRAMEWORK_SRC_DIR}/API.cpp"
)

add_library(GameBotAPI SHARED ${API_SRC_FILES} ${API_HEADER_FILES})

set_target_properties(GameBotAPI PROPERTIES FOLDER "GameBot")
set_target_properties(GameBotAPI PROPERTIES PREFIX  "")
target_compile_features(GameBotAPI PRIVATE cxx_std_20)
target_include_directories(GameBotAPI PRIVATE ${ALL_INCLUDE_DIRS})


##################################  Framework Test App   ##################################
project(FrameworkTestApp)

set(TEST_APP_SRC_FILES
	"${FRAMEWORK_SRC_DIR}/FrameworkTestApp.cpp"
)

add_executable(FrameworkTestApp ${TEST_APP_SRC_FILES})


target_compile_features(FrameworkTestApp PRIVATE cxx_std_20)
set_target_properties(FrameworkTestApp PROPERTIES FOLDER "GameBot/TestApp")
target_include_directories(FrameworkTestApp PRIVATE ${ALL_INCLUDE_DIRS})

target_link_libraries(FrameworkTestApp GameBotAPI)


##############################   Copy python files specifically to target directory  ###########################

set(PYTHON_APP_FILES
    "${APP_DIR}/FrameworkTestApp.py"
    "${APP_DIR}/GameBotApp.py"
)

# Python app files
foreach(file ${PYTHON_APP_FILES})

    get_filename_component(filename ${file} NAME)

    add_custom_command(
        TARGET GameBotAPI POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${file}"
            "$<TARGET_FILE_DIR:GameBotAPI>/${filename}"
            COMMENT "Copying ${filename} to $<TARGET_FILE_DIR:GameBotAPI>"
    )
endforeach()

# Python package files
add_custom_command(TARGET GameBotAPI POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/pythonPackage"
        "$<TARGET_FILE_DIR:GameBotAPI>/GameBotPackage"
        COMMENT "Copying files from pythonPackage to $<TARGET_FILE_DIR:GameBotAPI> under name GameBotPackage"
)

##############################   Runtime Files  ###############################

# these get copied to the IDE's running directory AND the target directory
set(RUNTIME_FILES
    "${APP_DIR}/gridShader.vert"
    "${APP_DIR}/entityShader.vert"
    "${APP_DIR}/transformsShader.vert"
)

foreach(file ${RUNTIME_FILES})

    get_filename_component(filename ${file} NAME)

    # IDE running directory
    add_custom_command(
        TARGET GameBotCore POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${file}"
            "${CMAKE_CURRENT_BINARY_DIR}/${filename}"
            COMMENT "Copying ${filename} to ${CMAKE_CURRENT_BINARY_DIR}"
    )

    # target directory
    add_custom_command(
        TARGET GameBotCore POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${file}"
            "$<TARGET_FILE_DIR:GameBotAPI>/${filename}"
            COMMENT "Copying ${filename} to $<TARGET_FILE_DIR:GameBotAPI>"
    )
endforeach()

# these go straight to the target directory
if(WIN32) # This command is specific to Windows
    add_custom_command(
        TARGET GameBotCore POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
            $<TARGET_RUNTIME_DLLS:GameBotCore> # Generator expression to get all runtime DLLs linked by GameBotCore
            $<TARGET_FILE_DIR:GameBotCore>     # Generator expression for the output directory of GameBotCore
        COMMAND_EXPAND_LISTS # Expands the list of DLLs
        COMMENT "Copying GameBotCore's dependency DLLs to $<TARGET_FILE_DIR:GameBotCore>"
    )
endif()

# this will name the VS solution
project(TopLevel)
