#ifndef NODE_INCLUDED
#define NODE_INCLUDED

#include <gfx/frame.hpp>
#include <gfx/objectbase.hpp>
#include <vector>
#include <memory>

using objectbase_ptr = std::shared_ptr<ObjectBase>;

class Node
{
    using node_ptr = std::shared_ptr<Node>;
    Frame frame;
    std::vector<node_ptr> children;
    Node* parent;

    std::vector<objectbase_ptr> objects;

public:
    Node(Frame _frame, Node* _parent = nullptr, std::vector<node_ptr> _children = {})
    : frame{_frame}, parent{_parent}, children{_children} {}

    Frame &getFrame() { return frame; }
    std::vector<node_ptr> &getChildren() { return children; }
    Node* getParent() { return parent; }

    void setFrame(Frame _frame) { frame = _frame; }
    void addChild(Node child) { children.emplace_back(std::make_shared<Node>(child)); }
    void addChild(node_ptr child) { children.emplace_back(child); }
    // void setChildren(std::vector<node_ptr> _children) { children = _children; }
    void setParent(Node* _parent) { parent = _parent; }

    void addObject(ObjectBase _obj) { objects.emplace_back(std::make_shared<ObjectBase>(_obj)); }
    void addObject(objectbase_ptr _obj) { objects.emplace_back(_obj); }

};

#endif