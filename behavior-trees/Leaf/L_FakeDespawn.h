#pragma once
#include "BehaviorNode.h"

class L_FakeDespawn : public BaseNode<L_FakeDespawn>
{
public:
	L_FakeDespawn();

protected:
	double teleport;

	virtual void on_enter() override;
	virtual void on_update(float dt) override;
};