#pragma once
#include "BehaviorNode.h" // for success/failure and all that nodes 

class L_BirdyFlyRight : public BaseNode<L_BirdyFlyRight>
{
public:
	L_BirdyFlyRight(); // default con

protected:
	double speed;
	double EdgePositionRight;

	virtual void on_enter() override;
	virtual void on_update(float dt) override;
};