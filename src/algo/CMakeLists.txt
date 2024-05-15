set(THIS_TARGET_NAME algo)

add_library(${THIS_TARGET_NAME}
    ./include/algo/raycast.hpp
    ./src/raycast.cpp

    ./include/algo/misc.hpp
    ./src/misc.cpp

    ./include/algo/matrix.hpp
    ./src/matrix.cpp
    )

set_target_properties(${THIS_TARGET_NAME} PROPERTIES
    DEBUG_OUTPUT_NAME "${THIS_TARGET_NAME}_${CMAKE_SYSTEM_NAME}_Debug"
    RELEASE_OUTPUT_NAME "${THIS_TARGET_NAME}_${CMAKE_SYSTEM_NAME}_Release"
    RELWITHDEBINFO_OUTPUT_NAME "${THIS_TARGET_NAME}_${CMAKE_SYSTEM_NAME}_RelWithDebInfo"
    )

#install(TARGETS ${THIS_TARGET_NAME} DESTINATION "lib")
