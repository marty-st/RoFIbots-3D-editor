set(THIS_TARGET_NAME gfx)

add_library(${THIS_TARGET_NAME}
    #./include/gfx/file.hpp
    ./include/gfx/shader.h

    ./include/gfx/render.hpp
    ./src/render.cpp
    ./src/shader.cpp

    # ./include/osi/opengl.hpp
    # ./include/osi/gui.hpp
    )

set_target_properties(${THIS_TARGET_NAME} PROPERTIES
    DEBUG_OUTPUT_NAME "${THIS_TARGET_NAME}_${CMAKE_SYSTEM_NAME}_Debug"
    RELEASE_OUTPUT_NAME "${THIS_TARGET_NAME}_${CMAKE_SYSTEM_NAME}_Release"
    RELWITHDEBINFO_OUTPUT_NAME "${THIS_TARGET_NAME}_${CMAKE_SYSTEM_NAME}_RelWithDebInfo"
    )

#install(TARGETS ${THIS_TARGET_NAME} DESTINATION "lib")
