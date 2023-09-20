#ifndef OBJ_LOADER_INCLUDED
#define OBJ_LOADER_INCLUDED

#include <vector>
#include <string>
#include <stdexcept>
#include <memory>
#include <tiny_obj_loader.h>

#include <gfx/object.hpp>

using object_ptr = std::shared_ptr<Object>;

object_ptr load_object(std::string const& model_path);

#endif