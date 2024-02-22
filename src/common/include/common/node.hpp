#ifndef NODE_INCLUDED
#define NODE_INCLUDED

#include <common/frame.hpp>
#include <common/objectbase.hpp>

#include <memory>
#include <vector>

using objectbase_ptr = std::shared_ptr<ObjectBase>;

class Node;

using node_ptr = std::shared_ptr<Node>;
using node_weak_ptr = std::weak_ptr<Node>;

class Node : public Frame
{
    // frame_ptr frame;
    // std::vector<node_ptr> children;
    // node_weak_ptr parent;

    std::vector<objectbase_ptr> objects;

public:
    using Frame::Frame;
    // Node(frame_ptr _frame, node_weak_ptr _parent = std::weak_ptr<Node>(), std::vector<node_ptr> _children = {})
    // : parent{_parent}, children{_children} { setFrame(_frame); }

    Node(frame_ptr _frame)
    : Frame() { setFrame(_frame); }

    static node_ptr create(frame_ptr _frame = Frame::create(), node_weak_ptr _parent = std::weak_ptr<Node>(), std::vector<node_ptr> _children = {})
    { 
        return std::make_shared<Node>(_frame, _parent, _children); 
    }

    frame_ptr getFrame() { return shared_from_this(); }
    // node_weak_ptr getParent() const { return parent; }
    // const std::vector<node_ptr> &getChildren() const override { return children; }
    const std::vector<objectbase_ptr> &getObjects() const { return objects; }
    
    // void setFrame(frame_ptr _frame) { frame = _frame; }
    void setFrame(frame_ptr _frame) 
    { 
        position_vec = _frame->getPositionLocal();
        rotation_quat = _frame->getRotationLocal();
        scale_vec = _frame->getScaleLocal();
        setModelMatWorld(_frame->getModelMatWorld());
    }

    // void addChild(Node child) { children.emplace_back(std::make_shared<Node>(child)); }
    // void addChild(node_ptr child) { children.emplace_back(child); }
    // void setChildren(std::vector<node_ptr> _children) { children = _children; }
    // void setParent(node_weak_ptr _parent) { parent = _parent; }

    void addObject(ObjectBase obj) { objects.emplace_back(std::make_shared<ObjectBase>(obj)); }
    void addObject(objectbase_ptr obj) { objects.emplace_back(obj); }

};

#endif