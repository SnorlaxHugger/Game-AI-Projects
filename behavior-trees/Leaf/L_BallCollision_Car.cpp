#include <pch.h>
#include "L_BallCollision_Car.h"
#include "Agent/BehaviorAgent.h"

L_BallCollision_Car::L_BallCollision_Car() : hit_radius(5)
{

}

void L_BallCollision_Car::on_enter()
{
    BehaviorNode::on_leaf_enter(); // just do for all init
}

void L_BallCollision_Car::on_update(float dt)
{
    // check all da ballss
    const auto& balls = agents->get_all_agents_by_type("ball ball");

    const Vec3& myPos = agent->get_position();

    // check all the ball with all the object we have
    for (const auto& ball : balls)
    {
        float distance = Vec3::Distance(myPos, ball->get_position());

        if (distance < hit_radius)
        {
            agents->destroy_agent(ball); // despawn the ball too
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

