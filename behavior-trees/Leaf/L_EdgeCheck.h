#pragma once
#include "BehaviorNode.h"

class L_EdgeCheck : public BaseNode<L_EdgeCheck>
{
public:
	L_EdgeCheck();

protected:
	double EdgePositionLeft;
	double EdgePositionRight;

	virtual void on_enter() override;
	virtual void on_update(float dt) override;
};