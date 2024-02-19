#include <edit/scene.hpp>
#include <algo/raycast.hpp>
#include <gfx/material.hpp>
#include <gfx/shapes.hpp>
// #include <gfx/render.hpp> // for grid vertices

#include <iostream>

Scene::Scene()
{
    createScene();
    findCameras(scene);
    findLights(scene);
}

void Scene::createScene()
{
    using namespace shapes;

    /* ADD DEFAULT CUBE */
    // Mesh cube(lit_cube_vertices, lit_cube_indices, lit_cube_normals);

    // addNode(Frame{});
    // addMesh(scene.back(), cube);
    // scene.back()->getFrame()->setScale(glm::vec3(0.5f, 0.5f, 0.5f));

    

    // addNode(glm::vec3(5, 1, -4));
    // addMesh(scene.back(), cube);

    // addNode(glm::vec3(1, 0, 1));
    // addMesh(scene.back(), cube);
    // scene.back()->getFrame()->setScale(glm::vec3(0.5f, 0.5f, 0.5f));
    // addNode(glm::vec3(1, 1, 1));
    // addMesh(scene.back(), cube);
    // scene.back()->getFrame()->setScale(glm::vec3(0.5f, 0.5f, 0.5f));
    // addNode(glm::vec3(1, 1, 2));
    // addMesh(scene.back(), cube);
    // scene.back()->getFrame()->setScale(glm::vec3(0.5f, 0.5f, 0.5f));

    /* ADD AXIS OBJECT */
    // Mesh axis(axis_obj_vertices, axis_obj_indices, axis_obj_normals);
    // axis.setShaderType("basic");
    // addNode(Frame{});
    // addMesh(scene.back(), axis);

    /* ADD TRIANGLE */
    // Mesh triangle(triangle_vertices, triangle_indices);
    // triangle.setShaderType("basic");
    // addNode(glm::vec3(0, -0.5f, 0));
    // addMesh(scene.back(), triangle);

    /* ADD LIGHT CUBE AND ITS LIGHT */
    Mesh light_cube(lit_cube_vertices, 
                    std::vector<float>{},
                    lit_cube_indices, 
                    glm::vec3(1.0f, 1.0f, 1.0f), 
                    "basic");
    addNode(glm::vec3(-3.0f, 5.0f, -5.0f));
    scene.back()->getFrame()->setScale(glm::vec3(0.1f, 0.1f, 0.1f));
    addMesh(scene.back(), light_cube);
    addLight(scene.back(), glm::vec3(1.0f, 1.0f, 1.0f), false);

    Mesh light_cube_green(lit_cube_vertices, 
                    std::vector<float>{},
                    lit_cube_indices, 
                    glm::vec3(0.0f, 1.0f, 0.0f), 
                    "basic");
    addNode(glm::vec3(3.0f, 1.5f, 0.0f));
    scene.back()->getFrame()->setScale(glm::vec3(0.1f, 0.1f, 0.1f));
    addMesh(scene.back(), light_cube_green);
    addLight(scene.back(), glm::vec3(0.0f, 2.0f, 0.0f), true);

    /* ADD SKYBOX */
    const std::vector<std::filesystem::path> skybox_paths = {
        "./data/images/skybox/right.jpg",        
        "./data/images/skybox/left.jpg",
        "./data/images/skybox/top.jpg",
        "./data/images/skybox/bottom.jpg",
        "./data/images/skybox/front.jpg",
        "./data/images/skybox/back.jpg"
        };

    // const std::vector<std::filesystem::path> skybox_paths = {
    // "./data/images/nevada/nevada_ft.tga",
    // "./data/images/nevada/nevada_bk.tga",
    // "./data/images/nevada/nevada_up.tga",
    // "./data/images/nevada/nevada_dn.tga",
    // "./data/images/nevada/nevada_rt.tga",        
    // "./data/images/nevada/nevada_lf.tga",
    // };

    addSkyboxNode("./data/models/cubemap_cube.obj", skybox_paths);

    /* ADD GRID */
    mesh_ptr grid_mesh = std::make_shared<Mesh>(shapes::generate_grid_vertices(100), 
                                               std::vector<float>{},
                                               shapes::generate_grid_indices(100), 
                                               glm::vec3(0.5f, 0.5f, 0.5f), 
                                               "basic");
    grid_mesh->setDrawMode(GL_LINES);     
    grid_mesh->setSelectability(false);   

    addNode(Frame{});
    addMesh(scene.back(), std::move(grid_mesh));
    grid = scene.back();

    /* ADD DEER */
    // addMeshNode("./data/models/misc/deer.obj", glm::vec3(0, 2, 0));
    // scene.back()->getFrame()->setScale(glm::vec3(0.01f, 0.01f, 0.01f));

    // /* ADD .OBJ CUBE */
    // addMeshNode("./data/models/misc/cube.obj", glm::vec3(-3, 2, 0));

    // /* ADD .OBJ VASE */
    // addMeshNode("./data/models/misc/smooth_vase.obj", glm::vec3(2, 1, -1));

    // /* ADD .OBJ GIRAFFE */
    // addMeshNode("./data/models/misc/final_giraffe.obj", glm::vec3(-5, 1, 3));

    addMeshNode("./data/models/connector.obj", glm::vec3(-5, 1, 3));

    auto node = addNode(glm::vec3(6.0f, 2.0f, 0.0f));
    auto bucket_mesh = addMesh(node, "./data/models/SM_Bucket1.obj", "./data/images/SM_Buckets_and_Tray_Base.png");
    bucket_mesh->setMaterial(mat::gold);

    auto child_frame_test = std::make_shared<Frame>(glm::vec3(-0.5f, 0.0f, 0.0f));
    child_frame_test->setParent(node->getFrame());
    node->getFrame()->addChild(child_frame_test);
    
    auto child_frame_node = addNode(child_frame_test);
    addMesh(child_frame_node, bucket_mesh);

    // auto node2 = addNode(glm::vec3(4.0f, 1.0f, 0.0f));
    // addMesh(node2, "./data/models/bunny.obj", "./data/images/bunny.jpg");

    /* ADD CAMERA */
    addCameraNode(60.0f, glm::vec3(0.0f, 0.0f, -5.0f), glm::vec3(0.0f, 180.0f, 0.0f));
}

void Scene::removeActiveCamera(camera_ptr camera) // TO DO: fix
{
    // if (!camera)
    //     return;
    // auto it = std::find(active_cameras.begin(), active_cameras.end(),camera);
    // if (it != active_cameras.end())
    //     active_cameras.erase(it);
}

node_ptr Scene::addNode(glm::vec3 position) 
{
    scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(position)));
    return scene.back();
}

node_ptr Scene::addNode(Frame frame)
{
    scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(frame)));
    return scene.back();
}

node_ptr Scene::addNode(frame_ptr frame)
{
    scene.emplace_back(std::make_shared<Node>(frame));
    return scene.back();
}

node_ptr Scene::addNode(Node node)
{
    scene.emplace_back(std::make_shared<Node>(std::move(node)));
    return scene.back();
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
node_ptr Scene::addMeshNode(const std::string &file_name, frame_ptr frame)
{
    scene.emplace_back(std::make_shared<Node>(frame));
    scene.back()->addObject(Mesh::loadMesh(file_name));
    return scene.back();
}

node_ptr Scene::addMeshNode(const std::string &file_name, Frame frame)
{
    scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(frame)));
    scene.back()->addObject(Mesh::loadMesh(file_name));
    return scene.back();
}

node_ptr Scene::addMeshNode(const std::string &file_name, glm::vec3 position)
{
    scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(position)));
    scene.back()->addObject(Mesh::loadMesh(file_name));
    return scene.back();
}

node_ptr Scene::addLightNode(glm::vec3 color, frame_ptr frame)
{
    scene.emplace_back(std::make_shared<Node>(frame));
    scene.back()->addObject(std::make_shared<Light>(color, scene.back()->getFrame()));
    return scene.back();
}

node_ptr Scene::addLightNode(glm::vec3 color, Frame frame)
{
    scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(frame)));
    scene.back()->addObject(std::make_shared<Light>(color, scene.back()->getFrame()));
    return scene.back();
}

node_ptr Scene::addLightNode(glm::vec3 color, glm::vec3 position)
{
    scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(position)));
    scene.back()->addObject(std::make_shared<Light>(color, scene.back()->getFrame()));
    return scene.back();
}

node_ptr Scene::addCameraNode(float FOV, frame_ptr frame)
{
    scene.emplace_back(std::make_shared<Node>(frame));
    scene.back()->addObject(std::make_shared<Camera>(FOV, scene.back()->getFrame()));
    return scene.back();
}

node_ptr Scene::addCameraNode(float FOV, Frame frame)
{
    scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(frame)));
    scene.back()->addObject(std::make_shared<Camera>(FOV, scene.back()->getFrame()));
    return scene.back();
}

node_ptr Scene::addCameraNode(float FOV, glm::vec3 position, glm::vec3 rotation)
{
    scene.emplace_back(std::make_shared<Node>(std::make_shared<Frame>(position, rotation)));
    scene.back()->addObject(std::make_shared<Camera>(FOV, scene.back()->getFrame()));
    return scene.back();
}

mesh_ptr Scene::addMesh(node_ptr node, const std::string &file_name, const std::string &texture_name)
{
    auto mesh = Mesh::loadMesh(file_name, texture_name);
    node->addObject(mesh);
    return mesh;
}

void Scene::addMesh(node_ptr node, mesh_ptr mesh)
{
    node->addObject(std::move(mesh));
}

void Scene::addMesh(node_ptr node, Mesh mesh)
{
    node->addObject(std::make_shared<Mesh>(mesh));
}

void Scene::addMesh(node_ptr node, std::vector<float> vertices, std::vector<float> normals, std::vector<unsigned int> indices)
{
    node->addObject(std::make_shared<Mesh>(Mesh{vertices, normals, indices}));
}

void Scene::addSkyboxNode(const std::string &file_name, const std::vector<std::filesystem::path> &texture_names)
{
    skybox = addNode(glm::vec3(0.0f));
    auto skybox_mesh = Mesh::loadMesh(file_name, texture_names);
    skybox_mesh->setShaderType("skybox");
    skybox_mesh->setSelectability(false);
    skybox->addObject(std::move(skybox_mesh));
}

void Scene::addLight(node_ptr node, light_ptr light)
{
    node->addObject(std::move(light));
}

void Scene::addLight(node_ptr node, Light light)
{
    node->addObject(std::make_shared<Light>(light));
}

void Scene::addLight(node_ptr node, glm::vec3 color, bool is_point)
{
    node->addObject(std::make_shared<Light>(Light{color, node->getFrame(), is_point}));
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
                                                     {}, 
                                                     {0, 1}, 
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
        
        Mesh obj_bbox(obj->getAABB().getVertices(), std::vector<float>{}, obj->getAABB().getIndices(), 
                      glm::vec3(0.5f, 1, 0.31f), "basic");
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
            
        Mesh obj_bbox(obj->getAABB().getVertices(), std::vector<float>{}, obj->getAABB().getIndices(), 
                      glm::vec3(0.5f, 1, 0.31f), "basic");
        obj_bbox.setSelectability(false);
        obj_bbox.setDrawMode(GL_LINES);

        addMesh(scene.back(), std::move(obj_bbox));
    }
}
void Scene::addSideHighlight(node_ptr node, glm::vec3 side_direction, std::array<glm::vec3, 4> &side_vertices)
{
    addNode(node->getFrame());
    side_higlight = scene.back();
    std::vector<float> vertices;
    for (auto v : side_vertices)
    {
        v += 0.01f * side_direction; // moves higlight little bit infront
        vertices.emplace_back(v.x);
        vertices.emplace_back(v.y);
        vertices.emplace_back(v.z);
    }

    std::vector<float> normals;
    std::vector<unsigned int> indices = { 0, 1, 2, 1, 2, 3 };

    Mesh m(vertices, std::vector<float>{}, indices, glm::vec3(0.0f, 1.0f, 0.0f), "basic");
    m.setSelectability(false);
    m.setMaterial(mat::green_highlight);

    addMesh(side_higlight, std::move(m));
}

void Scene::addRotationAxis(glm::vec3 axis_direction, node_ptr selected_node)
{
    auto rotation_axis = addNode(selected_node->getFrame());
    auto fst = axis_direction;
    auto snd = -axis_direction;
    std::vector<float> vertices = {fst.x, fst.y, fst.z, snd.x, snd.y, snd.z};
    std::vector<unsigned int> indices = { 0, 1 };
    Mesh m(vertices, std::vector<float>{}, indices, glm::vec3(0.0f, 0.0f, 1.0f), "basic");
    m.setSelectability(false);
    m.setDrawMode(GL_LINES);

    addMesh(rotation_axis, std::move(m));
}

mesh_ptr Scene::getMesh(node_ptr node)
{
    for (auto object : node->getObjects())
        if (auto mesh = std::dynamic_pointer_cast<Mesh>(object); mesh)
            return mesh;

    ASSUMPTION(false);
    return nullptr;
}

void Scene::findLights(const std::vector<node_ptr> &nodes)
{
    lights.clear();
    findLightsRec(nodes);
}

void Scene::findLightsRec(const std::vector<node_ptr> &nodes)
{
    for (auto &node : nodes)
    {
        for (auto &object : node->getObjects())
        {
            auto light = dynamic_pointer_cast<Light>(object);
            if (light)
                lights.emplace_back(light);
        } 
        findLightsRec(node->getChildren());
    }
}

void Scene::findCameras(const std::vector<node_ptr> &nodes)
{
    for (auto &node : nodes)
    {
        for (auto &object : node->getObjects())
        {
            auto camera = dynamic_pointer_cast<Camera>(object);
            if (camera)
                cameras.emplace_back(camera);
        } 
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

void Scene::manageHighlight(glm::vec3 hit_coord, node_ptr selection_AABB)
{
    removeNode(side_higlight);
    if (!selection_AABB)
    {
        side_higlight = nullptr;
        return;
    }

    auto [side_direction, side_vertices] = find_cube_side(selection_AABB, hit_coord);    

    highlight_direction = side_direction;
    addSideHighlight(selection_AABB, side_direction, side_vertices);
}

void Scene::manageAxis(glm::vec3 axis_direction, node_ptr selected_node)
{
    removeNode(rotation_axis);
    rotation_axis = nullptr;

    if (!selected_node)
        return;

    addRotationAxis(axis_direction, selected_node);

}
