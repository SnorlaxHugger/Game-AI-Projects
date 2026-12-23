#include <pch.h>
#include "L_BallCollision.h"
#include "Agent/BehaviorAgent.h"

L_BallCollision::L_BallCollision() : hit_radius(2)
{

}

void L_BallCollision::on_enter()
{
	BehaviorNode::on_leaf_enter(); // just do for all init
}

void L_BallCollision::on_update(float dt)
{
	// check all da ballsss
	const auto& balls = agents->get_all_agents_by_type("ball ball");

	const Vec3& myPos = agent->get_position();

    // check all da balls with all the object we have
    for (const auto& ball : balls)
    {
        float distance = Vec3::Distance(myPos, ball->get_position());

        if (distance < hit_radius)
        {
            on_success();
            return;
        }
    }

    // no ball nearby
    on_failure();

#ifdef DEBUG
	display_leaf_text();
#endif // DEBUG
}

