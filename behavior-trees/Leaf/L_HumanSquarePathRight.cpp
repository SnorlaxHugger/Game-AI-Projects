#include <pch.h>
#include "L_HumanSquarePathRight.h"

L_HumanSquarePathRight::L_HumanSquarePathRight() : speed(15), distance_to_walk(20), distance_travelled(0), direction(Direction::UP)
{

}


void L_HumanSquarePathRight::on_enter()
{
	BehaviorNode::on_leaf_enter();
}

void L_HumanSquarePathRight::on_update(float dt)
{
	Vec3 pos = agent->get_position();

	switch (direction)
	{
	case Direction::LEFT:
		pos.z -= speed * dt;
		agent->set_yaw(-PI);
		break;
	case Direction::UP:
		pos.x += speed * dt;
		agent->set_yaw(PI / 2);
		break;
	case Direction::RIGHT:
		pos.z += speed * dt;
		agent->set_yaw(0);
		break;
	case Direction::DOWN:
		pos.x -= speed * dt;
		agent->set_yaw(-PI / 2);
		break;
	default:
		direction = Direction::LEFT;
	}

	distance_travelled += speed * dt;
	agent->set_position(pos);

	// turn when they hv walked far enough
	if (distance_travelled >= distance_to_walk)
	{
		distance_travelled = 0.0f;
		direction = static_cast<Direction>((static_cast<int>(direction) - 1 + 4) % 4);
	}


#ifdef DEBUG
	display_leaf_text();
#endif // DEBUG
}