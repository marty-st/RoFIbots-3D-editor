#ifndef OBJ_LOADER_INCLUDED
#define OBJ_LOADER_INCLUDED

#include <gfx/mesh.hpp>

#include <tiny_obj_loader.h>

#include <memory>
#include <string>
#include <stdexcept>
#include <vector>

using mesh_ptr = std::shared_ptr<Mesh>;

mesh_ptr load_object(std::string const& model_path);

#endif