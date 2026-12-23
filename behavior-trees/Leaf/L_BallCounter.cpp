#include <pch.h>
#include "L_BallCounter.h"
#include "Agent/BehaviorAgent.h"

L_BallCounter::L_BallCounter() : max_balls(10)
{

}

void L_BallCounter::on_enter()
{
    BehaviorNode::on_leaf_enter();
}

void L_BallCounter::on_update(float dt)
{
    const auto& balls = agents->get_all_agents_by_type("ball ball");

    // if its less then 10, yeah go to spawn node
    (balls.size() < max_balls) ? on_success(): on_failure();
}