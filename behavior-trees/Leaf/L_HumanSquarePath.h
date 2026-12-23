#pragma once
#include "BehaviorNode.h"

enum class Direction { LEFT, UP, RIGHT, DOWN };

class L_HumanSquarePath : public BaseNode<L_HumanSquarePath>
{
public:
	L_HumanSquarePath();

protected:
	double speed;
	double distance_to_walk;
	double distance_travelled;
	Direction direction;

	virtual void on_enter() override;
	virtual void on_update(float dt) override;
};
