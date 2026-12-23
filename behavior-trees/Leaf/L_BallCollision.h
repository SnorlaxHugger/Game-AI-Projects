#pragma once
#include "BehaviorNode.h"

class L_BallCollision : public BaseNode<L_BallCollision>
{
public:
	L_BallCollision();

protected:
	double hit_radius;
	double gravity;

	virtual void on_enter() override;
	virtual void on_update(float dt) override;
}; 
