#include <pch.h>
#include  "L_CarMovement.h"
#include "Projects/ProjectOne.h"

L_CarMovement::L_CarMovement() : speed(10)
{

}

void L_CarMovement::on_enter()
{
    BehaviorNode::on_leaf_enter(); // just do for all init
}

void L_CarMovement::on_update(float dt)
{
    Vec3 pos = agent->get_position();
    pos.z -= speed * dt;
    agent->set_position(pos);
    agent->set_yaw(0);

    // despawn when out of screen(next node) :>
    if (pos.z < -20.f) 
    {
        on_success();
    }
}
