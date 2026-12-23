#pragma once
#include "BehaviorNode.h"

class L_BallCollision_Car : public BaseNode<L_BallCollision_Car>
{
public:
	L_BallCollision_Car();

protected:
	double hit_radius;
	double gravity;

	virtual void on_enter() override;
	virtual void on_update(float dt) override;
};
