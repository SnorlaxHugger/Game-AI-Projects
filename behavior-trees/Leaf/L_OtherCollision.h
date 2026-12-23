#pragma once
#include "BehaviorNode.h" // for success/failure and all that nodes 

class L_OtherCollision : public BaseNode<L_OtherCollision>
{
public:
	L_OtherCollision(); // default con

protected:

	double hit_radius;

	virtual void on_enter() override;
	virtual void on_update(float dt) override;
};
