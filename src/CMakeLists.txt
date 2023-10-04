include_directories(
    "${PROJECT_SOURCE_DIR}/src/osi/include"
    "${PROJECT_SOURCE_DIR}/src/utils/include"
    "${PROJECT_SOURCE_DIR}/src/studio/include"
    "${PROJECT_SOURCE_DIR}/src/gfx/include"
    "${PROJECT_SOURCE_DIR}/src/gui/include"
    "${PROJECT_SOURCE_DIR}/src/filein/include"
    )

set(ROFIBOTS_LIBRARIES_TO_LINK_WITH
    osi
    utils
    gfx
    gui
    filein
    )

message("Including the following libraries to the build:")
add_subdirectory(./osi)
    message("-- osi")
add_subdirectory(./utils)
    message("-- utils")    
add_subdirectory(./gfx)
message("-- gfx")   
add_subdirectory(./gui)
message("-- gui")  
add_subdirectory(./filein)
message("-- filein")  

message("Including the following executables to the build:")
add_subdirectory(./studio)
    message("-- RoFIbotStudio")
