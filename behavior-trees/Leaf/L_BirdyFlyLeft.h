#pragma once
#include "BehaviorNode.h" // for success/failure and all that nodes 

class L_BirdyFlyLeft : public BaseNode<L_BirdyFlyLeft>
{  
public: 
	L_BirdyFlyLeft(); // default con

protected:
	double speed;
	double EdgePositionLeft;

	virtual void on_enter() override;
	virtual void on_update(float dt) override;
};