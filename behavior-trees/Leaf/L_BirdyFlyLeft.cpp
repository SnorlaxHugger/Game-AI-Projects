#include <pch.h>
#include "L_BirdyFlyLeft.h"

L_BirdyFlyLeft::L_BirdyFlyLeft() : speed(10), EdgePositionLeft(10)
{

}

void L_BirdyFlyLeft::on_enter()
{
	BehaviorNode::on_leaf_enter(); // just do for all init
}

void L_BirdyFlyLeft::on_update(float dt)
{
	Vec3 pos = agent->get_position();

	// go left
	pos.z -= speed * dt;
	agent->set_position(pos);

	if (pos.z < EdgePositionLeft)
	{
		agent->set_yaw(-PI / 2);
		on_success();
	}


#ifdef DEBUG
	display_leaf_text();
#endif // DEBUG
}

