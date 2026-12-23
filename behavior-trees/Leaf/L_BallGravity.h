#pragma once
#include "BehaviorNode.h"

class L_BallGravity : public BaseNode<L_BallGravity>
{
public:
	L_BallGravity();

protected:
	double gravity;

	virtual void on_enter() override;
	virtual void on_update(float dt) override;
};