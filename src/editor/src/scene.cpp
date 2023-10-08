#include <editor/scene.hpp>
#include <filein/obj_loader.hpp>

#include <iostream>

void Scene::removeActiveCamera(camera_ptr camera)
{
    // if (!camera)
    //     return;
    // auto it = std::find(active_cameras.begin(), active_cameras.end(), camera);
    // if (it != active_cameras.end())
    //     active_cameras.erase(it);
}

void Scene::addNode(glm::vec3 position) 
{
    scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(position)));
}

void Scene::addNode(Frame frame)
{
    scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(frame)));
}

void Scene::addNode(frame_ptr frame)
{
    scene.emplace_back(std::make_shared<Node>(frame));
}

void Scene::addNode(Node node)
{
    scene.emplace_back(std::make_shared<Node>(std::move(node)));
}

void Scene::removeNode(node_ptr node)
{
    if (!node)
        return;
    auto it = std::find(scene.begin(), scene.end(), node);
    if (it != scene.end())
        scene.erase(it);
    node = nullptr;
}
void Scene::addMeshNode(const std::string &file_name, frame_ptr frame)
{
    scene.emplace_back(std::make_shared<Node>(frame));
    scene.back()->addObject(load_object(file_name));
}

void Scene::addMeshNode(const std::string &file_name, Frame frame)
{
    scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(frame)));
    scene.back()->addObject(load_object(file_name));
}

void Scene::addMeshNode(const std::string &file_name, glm::vec3 position)
{
    scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(position)));
    scene.back()->addObject(load_object(file_name));
}

void Scene::addLightNode(glm::vec3 color, frame_ptr frame)
{
    scene.emplace_back(std::make_shared<Node>(frame));
    scene.back()->addObject(std::make_shared<Light>(color, scene.back()->getFrame()));
}

void Scene::addLightNode(glm::vec3 color, Frame frame)
{
    scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(frame)));
    scene.back()->addObject(std::make_shared<Light>(color, scene.back()->getFrame()));
}

void Scene::addLightNode(glm::vec3 color, glm::vec3 position)
{
    scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(position)));
    scene.back()->addObject(std::make_shared<Light>(color, scene.back()->getFrame()));
}

void Scene::addCameraNode(float FOV, frame_ptr frame)
{
    scene.emplace_back(std::make_shared<Node>(frame));
    scene.back()->addObject(std::make_shared<Camera>(FOV, scene.back()->getFrame()));
}

void Scene::addCameraNode(float FOV, Frame frame)
{
    scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(frame)));
    scene.back()->addObject(std::make_shared<Camera>(FOV, scene.back()->getFrame()));
}

void Scene::addCameraNode(float FOV, glm::vec3 position)
{
    scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(position)));
    scene.back()->addObject(std::make_shared<Camera>(FOV, scene.back()->getFrame()));
}

void Scene::addMesh(node_ptr node, const std::string &file_name)
{
    node->addObject(std::move(load_object(file_name)));
}

void Scene::addMesh(node_ptr node, mesh_ptr mesh)
{
    node->addObject(std::move(mesh));
}

void Scene::addMesh(node_ptr node, Mesh mesh)
{
    node->addObject(std::make_shared<Mesh>(mesh));
}

void Scene::addMesh(node_ptr node, std::vector<float> vertices, std::vector<unsigned int> indices, std::vector<float> normals)
{
    node->addObject(std::make_shared<Mesh>(Mesh{vertices, indices, normals}));
}

void Scene::addLight(node_ptr node, light_ptr light)
{
    node->addObject(std::move(light));
}

void Scene::addLight(node_ptr node, Light light)
{
    node->addObject(std::make_shared<Light>(light));
}

void Scene::addLight(node_ptr node, glm::vec3 color)
{
    node->addObject(std::make_shared<Light>(Light{color, node->getFrame()}));
}

void Scene::addCamera(node_ptr node, camera_ptr camera)
{
    node->addObject(std::move(camera));
}

void Scene::addCamera(node_ptr node, Camera camera)
{
    node->addObject(std::make_shared<Camera>(camera));
}

void Scene::addCamera(node_ptr node, float FOV)
{
    node->addObject(std::make_shared<Camera>(Camera{FOV, node->getFrame()}));
}
void Scene::addRay(glm::vec3 ray_position, glm::vec3 ray_direction)
{
    mesh_ptr ray = std::make_shared<Mesh>(Mesh{{0, 0, 0, ray_direction.x, ray_direction.y, ray_direction.z},
                                                     {0, 1}, 
                                                     {}, 
                                                     glm::vec3(0.5f, 1, 0.31f), "basic"});
    ray->setDrawMode(GL_LINES);
    ray->setSelectability(false);

    addNode(ray_position);
    addMesh(scene.back(), ray);
}

// TO DO: following two functions almost identical - fix

void Scene::addSelectionAABB(node_ptr node)
{
    addNode(node->getFrame());
    selection_AABB = scene.back();
    for (auto &object : node->getObjects())
    {
        auto obj = dynamic_pointer_cast<Mesh>(object);
        if (!obj)
            continue;
        
        Mesh obj_bbox(obj->getAABB().getVertices(), obj->getAABB().getIndices(), 
                        std::vector<float>{}, glm::vec3(0.5f, 1, 0.31f), "basic");
        obj_bbox.setSelectability(false);
        obj_bbox.setDrawMode(GL_LINES);
        
        addMesh(selection_AABB, std::move(obj_bbox));
    }
}

void Scene::addPreAddAABB(node_ptr node, Frame position)
{
    addNode(position);
    pre_add_AABB = scene.back();
    for (auto &object : node->getObjects())
    {
        auto obj = dynamic_pointer_cast<Mesh>(object);
        if (!obj)
            continue;
            
        Mesh obj_bbox(obj->getAABB().getVertices(), obj->getAABB().getIndices(), 
                        std::vector<float>{}, glm::vec3(0.5f, 1, 0.31f), "basic");
        obj_bbox.setSelectability(false);
        obj_bbox.setDrawMode(GL_LINES);

        scene.back()->addObject(std::make_shared<Mesh>(std::move(obj_bbox)));
        addMesh(scene.back(), std::move(obj_bbox));
    }
}
void Scene::findLights(const std::vector<node_ptr> &nodes)
{
    for (auto &node : nodes)
    {
        for (auto &object : node->getObjects())
        {
            auto light = dynamic_pointer_cast<Light>(object);
            if (light)
                lights.emplace_back(light);
        } 
        findLights(node->getChildren());
    }
}

void Scene::findCameras(const std::vector<node_ptr> &nodes)
{
    int node_num = 0;
    for (auto &node : nodes)
    {
        std::cout << node_num << std::endl;
        for (auto &object : node->getObjects())
        {
            auto camera = dynamic_pointer_cast<Camera>(object);
            if (camera)
                cameras.emplace_back(camera);
        } 
        ++node_num;
        findCameras(node->getChildren());
    }
}
void Scene::changeDrawMode(node_ptr node, unsigned int mode)
{
    for (auto &object : node->getObjects())
    {
        auto obj = dynamic_pointer_cast<Mesh>(object);
        if (!obj)
            continue;
        obj->setDrawMode(mode);
    }
}

void Scene::manageSelection(node_ptr nearest_node)
{
    removeNode(selection_AABB);

    if (!nearest_node)
    {
        selection = nullptr;
        return;
    }
    selection = nearest_node;
    addSelectionAABB(nearest_node);
}
