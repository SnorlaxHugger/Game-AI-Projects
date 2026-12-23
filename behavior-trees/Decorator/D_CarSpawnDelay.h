#pragma once
#include "BehaviorNode.h"

class D_CarSpawnDelay : public BaseNode<D_CarSpawnDelay>
{
public:
    D_CarSpawnDelay();

protected:
    float delay;

    virtual void on_enter() override;
    virtual void on_update(float dt) override;
};