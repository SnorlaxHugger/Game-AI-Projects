#pragma once
#include "BehaviorNode.h" // for success/failure and all that nodes 

class L_BallCounter : public BaseNode<L_BallCounter>
{
public:
	L_BallCounter(); // default con

protected:
	double max_balls;

	virtual void on_enter() override;
	virtual void on_update(float dt) override;
};
