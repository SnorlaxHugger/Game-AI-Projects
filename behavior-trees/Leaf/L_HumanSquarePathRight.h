#pragma once
#include "BehaviorNode.h"
#include "L_HumanSquarePath.h"


class L_HumanSquarePathRight : public BaseNode<L_HumanSquarePathRight>
{
public:
	L_HumanSquarePathRight();

protected:
	double speed;
	double distance_to_walk;
	double distance_travelled;
	Direction direction;

	virtual void on_enter() override;
	virtual void on_update(float dt) override;
};