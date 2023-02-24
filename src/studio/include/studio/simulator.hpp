#ifndef STUDIO_SIMULATOR_HPP_INCLUDED
#   define STUDIO_SIMULATOR_HPP_INCLUDED

#   include <osi/simulator.hpp>
#   include <utils/math.hpp>

namespace studio {

struct Simulator : public osi::Simulator
{
    Simulator();

    void update() override;
    void present() override;
};

}

#endif
