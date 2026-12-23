#pragma once
#include "BehaviorNode.h"

class D_BallDropDelay : public BaseNode<D_BallDropDelay>
{
public:
    D_BallDropDelay();

protected:
    float delay;

    virtual void on_enter() override;
    virtual void on_update(float dt) override;
};