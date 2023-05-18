#ifndef NODE_INCLUDED
#define NODE_INCLUDED

#include <gfx/frame.hpp>
#include <gfx/objectbase.hpp>
#include <vector>
#include <memory>

using objectbase_ptr = std::shared_ptr<ObjectBase>;
using frame_ptr = std::shared_ptr<Frame>;

class Node;

using parent_weak_ptr = std::weak_ptr<Node>;

class Node
{
    using node_ptr = std::shared_ptr<Node>;
    frame_ptr frame;
    std::vector<node_ptr> children;
    parent_weak_ptr parent;

    std::vector<objectbase_ptr> objects;

public:
    Node(frame_ptr _frame, parent_weak_ptr _parent = std::weak_ptr<Node>(), std::vector<node_ptr> _children = {})
    : frame{_frame}, parent{_parent}, children{_children} {}

    frame_ptr getFrame() const { return frame; }
    parent_weak_ptr getParent() const { return parent; }
    const std::vector<node_ptr> &getChildren() const { return children; }
    const std::vector<objectbase_ptr> &getObjects() const { return objects; }
    

    void setFrame(frame_ptr _frame) { frame = _frame; }
    void addChild(Node child) { children.emplace_back(std::make_shared<Node>(child)); }
    void addChild(node_ptr child) { children.emplace_back(child); }
    // void setChildren(std::vector<node_ptr> _children) { children = _children; }
    void setParent(parent_weak_ptr _parent) { parent = _parent; }

    void addObject(ObjectBase _obj) { objects.emplace_back(std::make_shared<ObjectBase>(_obj)); }
    void addObject(objectbase_ptr _obj) { objects.emplace_back(_obj); }

};

#endif