#include <pch.h>
#include "L_OtherCollision.h"
#include "Agent/BehaviorAgent.h"

L_OtherCollision::L_OtherCollision() : hit_radius(2)
{

}

void L_OtherCollision::on_enter()
{
    BehaviorNode::on_leaf_enter();
}

void L_OtherCollision::on_update(float dt)
{
    const auto& allAgents = agents->get_all_agents();
    const Vec3& myPos = agent->get_position();

    // check with all other object in scene
    for (const auto& x : allAgents)
    {
        // APPART FORM BALLS OFC
        if (x == agent)
        {
            continue;                   
        }

        std::string type = x->get_type();

        // and other balls and the hut(ball spawner)
        if (type == "ball ball" || type == "spawner")
        {
            continue;
        }

        float distance = Vec3::Distance(myPos, x->get_position());
        if (distance < hit_radius)
        {
            on_success();
            return;
        }
    }

    on_failure();
}