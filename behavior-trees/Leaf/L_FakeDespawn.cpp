#include <pch.h>
#include "L_FakeDespawn.h"
#include "Agent/BehaviorAgent.h"

L_FakeDespawn::L_FakeDespawn() :teleport(50)
{

}

void L_FakeDespawn::on_enter()
{
    BehaviorNode::on_leaf_enter(); // just do for all init
}

void L_FakeDespawn::on_update(float dt)
{
    Vec3 pos = agent->get_position();

    // make it off screen
    pos.y -= 50.f;

    agent->set_position(pos);

    on_success();

#ifdef DEBUG
    display_leaf_text();
#endif // DEBUG
}

