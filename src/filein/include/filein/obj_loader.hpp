#ifndef OBJ_LOADER_INCLUDED
#define OBJ_LOADER_INCLUDED

#include <vector>
#include <string>
#include <stdexcept>
#include <memory>
#include <tiny_obj_loader.h>

#include <gfx/mesh.hpp>

using mesh_ptr = std::shared_ptr<Mesh>;

mesh_ptr load_object(std::string const& model_path);

#endif