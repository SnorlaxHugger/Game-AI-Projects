#include <pch.h>
#include "L_EdgeCheck.h"

L_EdgeCheck::L_EdgeCheck():EdgePositionLeft(0), EdgePositionRight(5) 
{

}

void L_EdgeCheck::on_enter()
{
	BehaviorNode::on_leaf_enter();
}

void L_EdgeCheck::on_update(float dt)
{
	Vec3 Pos = agent->get_position();

	(Pos.z < EdgePositionLeft || Pos.z > EdgePositionRight)  ? on_success() : on_failure();

}