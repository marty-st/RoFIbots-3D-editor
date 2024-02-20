#include <algo/misc.hpp>

bool check_grid_alignment(frame_ptr frame)
{
    auto pos = frame->getPositionWorld();
    return floorf(pos.x) == pos.x 
           && floorf(pos.y) == pos.y
           && floorf(pos.z) == pos.z;

    // if (fabsf(roundf(z) - z) <= 0.00001f) {
    // printf("integer\n");
    // } else {
    //     printf("fraction\n");
    // }
    // or rintf instead of roundf
}