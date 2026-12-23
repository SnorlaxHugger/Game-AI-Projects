#include <pch.h>
#include "C_BetterSelectorXD.h"

C_BetterSelectorXD::C_BetterSelectorXD()
{

}

void C_BetterSelectorXD::on_enter()
{
    BehaviorNode::on_enter();
}

void C_BetterSelectorXD::on_update(float dt)
{
    for (size_t i = 0; i < children.size(); ++i)
    {
        BehaviorNode* child = children[i];

        // if it no running, reset it to check again
        if (child->succeeded() || child->failed())
        {
            child->set_status(NodeStatus::READY);
        }

        child->tick(dt);

        // found a child that has on_success(); go back parent
        if (child->succeeded()) 
        { 
            on_success(); 
            return; 
        }

        else if (!child->failed()) 
        {
            return;
        }
    }

    on_failure();
}
