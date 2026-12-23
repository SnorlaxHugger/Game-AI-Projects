#include <pch.h>
#include "L_BirdyFlyRight.h"

L_BirdyFlyRight::L_BirdyFlyRight() : speed(10)
{

}

void L_BirdyFlyRight::on_enter()
{
	EdgePositionRight = terrain->mapSizeInWorld - 10;
	BehaviorNode::on_leaf_enter(); // just do for all init
}

void L_BirdyFlyRight::on_update(float dt)
{
	Vec3 pos = agent->get_position();

	// go right
	pos.z += speed * dt;
	agent->set_position(pos);

	if (EdgePositionRight < pos.z)
	{
		agent->set_yaw(PI / 2);
		on_success();
	}


#ifdef DEBUG
	display_leaf_text();
#endif // DEBUG
}

