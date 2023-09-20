set(THIS_TARGET_NAME gfx)

add_library(${THIS_TARGET_NAME}
    ./include/gfx/shader.hpp
    ./src/shader.cpp

    ./include/gfx/render.hpp
    ./src/render.cpp

    ./include/gfx/vao.hpp
    ./src/vao.cpp

    ./include/gfx/vbo.hpp
    ./src/vbo.cpp

    ./include/gfx/ebo.hpp
    ./src/ebo.cpp

    ./include/gfx/camera.hpp
    ./src/camera.cpp

    ./include/gfx/object.hpp
    ./src/object.cpp

    ./include/gfx/frame.hpp
    ./src/frame.cpp

    ./include/gfx/control.hpp
    ./src/control.cpp

    ./include/gfx/cam_control.hpp
    ./src/cam_control.cpp

    ./include/gfx/obj_control.hpp
    ./src/obj_control.cpp

    ./include/gfx/light.hpp
    #./src/light.cpp

    ./include/gfx/node.hpp
    #./src/node.cpp

    ./include/gfx/objectbase.hpp
    #./src/objectbase.cpp

    ./include/gfx/aabb.hpp
    ./src/aabb.cpp

    ./include/gfx/obj_loader.hpp
    ./src/obj_loader.cpp

    # ./include/osi/opengl.hpp
    # ./include/osi/gui.hpp
    )

set_target_properties(${THIS_TARGET_NAME} PROPERTIES
    DEBUG_OUTPUT_NAME "${THIS_TARGET_NAME}_${CMAKE_SYSTEM_NAME}_Debug"
    RELEASE_OUTPUT_NAME "${THIS_TARGET_NAME}_${CMAKE_SYSTEM_NAME}_Release"
    RELWITHDEBINFO_OUTPUT_NAME "${THIS_TARGET_NAME}_${CMAKE_SYSTEM_NAME}_RelWithDebInfo"
    )

#install(TARGETS ${THIS_TARGET_NAME} DESTINATION "lib")
