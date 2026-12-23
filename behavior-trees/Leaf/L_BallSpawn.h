#pragma once
#include "BehaviorNode.h" // for success/failure and all that nodes 

class L_BallSpawn : public BaseNode<L_BallSpawn>
{
public:
	L_BallSpawn(); // default con

protected:
	double const BallSpawnPoint = 100;

	virtual void on_enter() override;
	virtual void on_update(float dt) override;
};
