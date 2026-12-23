#include <pch.h>
#include "L_BallSpawn.h"
#include "Projects/ProjectOne.h"

L_BallSpawn::L_BallSpawn()
{

}

void L_BallSpawn::on_enter()
{
	BehaviorNode::on_leaf_enter(); // just do for all init
}

void L_BallSpawn::on_update(float dt)
{
	auto &bb = agent->get_blackboard();
	Vec3 clickPos = bb.get_value<Vec3>("Click Position");

	auto ball = agents->create_behavior_agent("ball ball", BehaviorTreeTypes::BallGravity, Agent::AgentModel::Ball);
	ball->set_position(Vec3(105, 0, clickPos.z)); // x is top left, z is bottom right
	ball->set_scaling(0.125);

	on_success();

#ifdef DEBUG
	display_leaf_text();
#endif // DEBUG
}

