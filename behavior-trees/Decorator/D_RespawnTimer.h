#pragma once
#include "BehaviorNode.h"

class D_RespawnTimer : public BaseNode<D_RespawnTimer>
{
public:
	D_RespawnTimer();

protected:
	float delay;

	virtual void on_enter() override;
	virtual void on_update(float dt) override;
};
