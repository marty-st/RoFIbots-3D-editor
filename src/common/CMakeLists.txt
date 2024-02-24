set(THIS_TARGET_NAME common)

add_library(${THIS_TARGET_NAME}
    ./include/common/aabb.hpp
    ./src/aabb.cpp

    # ./include/common/frame.hpp
    # ./src/frame.cpp

    ./include/common/node.hpp
    ./src/node.cpp

    ./include/common/objectbase.hpp
    # ./src/objectbase.cpp
    )

set_target_properties(${THIS_TARGET_NAME} PROPERTIES
    DEBUG_OUTPUT_NAME "${THIS_TARGET_NAME}_${CMAKE_SYSTEM_NAME}_Debug"
    RELEASE_OUTPUT_NAME "${THIS_TARGET_NAME}_${CMAKE_SYSTEM_NAME}_Release"
    RELWITHDEBINFO_OUTPUT_NAME "${THIS_TARGET_NAME}_${CMAKE_SYSTEM_NAME}_RelWithDebInfo"
    )

#install(TARGETS ${THIS_TARGET_NAME} DESTINATION "lib")
