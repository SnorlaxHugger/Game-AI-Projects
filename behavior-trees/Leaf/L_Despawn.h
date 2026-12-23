#pragma once
#include "BehaviorNode.h"

class L_Despawn : public BaseNode<L_Despawn>
{
public:
	L_Despawn(); // default con

protected:
	virtual void on_enter() override;
	virtual void on_update(float dt) override;
};