#include <pch.h>
#include "L_Despawn.h"

L_Despawn::L_Despawn()
{}

void L_Despawn::on_enter()
{
	BehaviorNode::on_leaf_enter();
}

void L_Despawn::on_update(float dt)
{
	agents->destroy_agent(agent);
	on_success();

#ifdef DEBUG
	display_leaf_text();
#endif
}