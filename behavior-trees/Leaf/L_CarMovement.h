#pragma once
#include "BehaviorNode.h"

class L_CarMovement : public BaseNode <L_CarMovement>
{
public:
    L_CarMovement();

protected:
    double speed;

    virtual void on_enter() override;
    virtual void on_update(float dt) override;
};