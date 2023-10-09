set(THIS_TARGET_NAME controls)

add_library(${THIS_TARGET_NAME}
    ./include/controls/control.hpp
    ./src/control.cpp

    ./include/controls/cam_control.hpp
    ./src/cam_control.cpp

    ./include/controls/obj_control.hpp
    ./src/obj_control.cpp

    ./include/controls/control_hub.hpp
    ./src/control_hub.cpp
    )

set_target_properties(${THIS_TARGET_NAME} PROPERTIES
    DEBUG_OUTPUT_NAME "${THIS_TARGET_NAME}_${CMAKE_SYSTEM_NAME}_Debug"
    RELEASE_OUTPUT_NAME "${THIS_TARGET_NAME}_${CMAKE_SYSTEM_NAME}_Release"
    RELWITHDEBINFO_OUTPUT_NAME "${THIS_TARGET_NAME}_${CMAKE_SYSTEM_NAME}_RelWithDebInfo"
    )

#install(TARGETS ${THIS_TARGET_NAME} DESTINATION "lib")
