#pragma once
#include "BehaviorNode.h"

class L_FakeRespawn : public BaseNode<L_FakeRespawn>
{
public:
	L_FakeRespawn();

protected:
	double teleport;

	virtual void on_enter() override;
	virtual void on_update(float dt) override;
};
