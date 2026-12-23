#include <pch.h>
#include "L_FakeRespawn.h"
#include "Agent/BehaviorAgent.h"

L_FakeRespawn::L_FakeRespawn() :teleport(50)
{

}

void L_FakeRespawn::on_enter()
{
    BehaviorNode::on_leaf_enter(); // just do for all init
}

void L_FakeRespawn::on_update(float dt)
{
    Vec3 pos = agent->get_position();
    pos.y += 50.f;
    agent->set_position(pos);

    on_failure();

#ifdef DEBUG
    display_leaf_text();
#endif // DEBUG
}

