#pragma once
#include "BehaviorNode.h"

class L_CarSpawner : public BaseNode <L_CarSpawner>
{
public:
    L_CarSpawner();

protected:
    Vec3 Pos;

    virtual void on_enter() override;
    virtual void on_update(float dt) override;
};