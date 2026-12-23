#include <pch.h>
#include "L_BallGravity.h"

L_BallGravity::L_BallGravity() : gravity(10)
{

}

void L_BallGravity::on_enter()
{
	BehaviorNode::on_leaf_enter(); // just do for all init
}

void L_BallGravity::on_update(float dt)
{
	Vec3 pos = agent->get_position();
	
	pos.x -= gravity * dt;
	agent->set_position(pos);

	// if touch da ground despawn.
	if (pos.x < 0)
	{
		on_success();
	}



#ifdef DEBUG
	display_leaf_text();
#endif // DEBUG
}

