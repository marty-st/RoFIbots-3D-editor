include_directories(
    "${PROJECT_SOURCE_DIR}/src/osi/include"
    "${PROJECT_SOURCE_DIR}/src/utils/include"
    "${PROJECT_SOURCE_DIR}/src/studio/include"
    "${PROJECT_SOURCE_DIR}/src/gfx/include"
    )

set(ROFIBOTS_LIBRARIES_TO_LINK_WITH
    osi
    utils
    gfx
    )

message("Including the following libraries to the build:")
add_subdirectory(./osi)
    message("-- osi")
add_subdirectory(./utils)
    message("-- utils")    
add_subdirectory(./gfx)
message("-- gfx")   

message("Including the following executables to the build:")
add_subdirectory(./studio)
    message("-- RoFIbotStudio")
