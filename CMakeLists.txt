cmake_minimum_required(VERSION 3.21)

project(RoguelikeLevelUps VERSION 1.0.0 LANGUAGES CXX)

if(DEFINED ENV{SKYRIM_MODS_FOLDER_SE} AND IS_DIRECTORY "$ENV{SKYRIM_MODS_FOLDER_SE}")
    set(OUTPUT_FOLDER_SE "$ENV{SKYRIM_MODS_FOLDER_SE}/${PROJECT_NAME}")
endif()

if(DEFINED ENV{SKYRIM_MODS_FOLDER_AE} AND IS_DIRECTORY "$ENV{SKYRIM_MODS_FOLDER_AE}")
    set(OUTPUT_FOLDER_AE "$ENV{SKYRIM_MODS_FOLDER_AE}/${PROJECT_NAME}")
endif()

# ---------- CommonLibSSE ----------
find_package(CommonLibSSE CONFIG REQUIRED)

file(GLOB_RECURSE SOURCES src/*)

add_commonlibsse_plugin(${PROJECT_NAME} SOURCES ${SOURCES})
target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_23)
target_precompile_headers(${PROJECT_NAME} PRIVATE PCH.h)

# ---------- Creatig copies ----------
function(add_skse_copy TARGET_NAME OUTPUT_FOLDER)

    set(DLL_FOLDER "${OUTPUT_FOLDER}/SKSE/Plugins")

    message(STATUS "SKSE plugin output folder: ${DLL_FOLDER}")

    add_custom_command(
        TARGET "${TARGET_NAME}"
        POST_BUILD

        COMMAND "${CMAKE_COMMAND}" -E make_directory "${DLL_FOLDER}"

        # dll
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "$<TARGET_FILE:${TARGET_NAME}>"
            "${DLL_FOLDER}/$<TARGET_FILE_NAME:${TARGET_NAME}>"

        # ini
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${CMAKE_SOURCE_DIR}/config/${PROJECT_NAME}.ini"
            "${DLL_FOLDER}/${PROJECT_NAME}.ini"

        # UI
        COMMAND "${CMAKE_COMMAND}" -E copy_directory
            "${CMAKE_SOURCE_DIR}/PrismaUI"
            "${OUTPUT_FOLDER}/PrismaUI"

        COMMAND "${CMAKE_COMMAND}" -E copy_directory
            "${CMAKE_SOURCE_DIR}/Translations"
            "${DLL_FOLDER}/${PROJECT_NAME}/Translations"

        VERBATIM
    )

    # Debug pdb
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        add_custom_command(
            TARGET "${TARGET_NAME}"
            POST_BUILD
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                "$<TARGET_PDB_FILE:${TARGET_NAME}>"
                "${DLL_FOLDER}/$<TARGET_PDB_FILE_NAME:${TARGET_NAME}>"
            VERBATIM
        )
    endif()

endfunction()

# ---------- Skyrim SE ----------
if(DEFINED OUTPUT_FOLDER_SE)
    add_skse_copy(${PROJECT_NAME} "${OUTPUT_FOLDER_SE}")
endif()

# ---------- Skyrim AE ----------
if(DEFINED OUTPUT_FOLDER_AE)
    add_skse_copy(${PROJECT_NAME} "${OUTPUT_FOLDER_AE}")
endif()