#ifndef NODE_INCLUDED
#define NODE_INCLUDED

#include <gfx/frame.hpp>
#include <gfx/objectbase.hpp>
#include <vector>
#include <memory>

using objectbase_ptr = std::shared_ptr<ObjectBase>;
using frame_ptr = std::shared_ptr<Frame>;

class Node
{
    using node_ptr = std::shared_ptr<Node>;
    frame_ptr frame;
    std::vector<node_ptr> children;
    Node* parent;

    std::vector<objectbase_ptr> objects;

public:
    Node(frame_ptr _frame, Node* _parent = nullptr, std::vector<node_ptr> _children = {})
    : frame{_frame}, parent{_parent}, children{_children} {}

    frame_ptr getFrame() { return frame; }
    std::vector<node_ptr> &getChildren() { return children; }
    Node* getParent() { return parent; }
    std::vector<objectbase_ptr> &getObjects() { return objects; };

    void setFrame(frame_ptr _frame) { frame = _frame; }
    void addChild(Node child) { children.emplace_back(std::make_shared<Node>(child)); }
    void addChild(node_ptr child) { children.emplace_back(child); }
    // void setChildren(std::vector<node_ptr> _children) { children = _children; }
    void setParent(Node* _parent) { parent = _parent; }

    void addObject(ObjectBase _obj) { objects.emplace_back(std::make_shared<ObjectBase>(_obj)); }
    void addObject(objectbase_ptr _obj) { objects.emplace_back(_obj); }

};

#endif