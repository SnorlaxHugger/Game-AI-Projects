#pragma once
#include "BehaviorNode.h"

class L_CheckMouseClickOnce : public BaseNode<L_CheckMouseClickOnce>
{
public:
    L_CheckMouseClickOnce();

protected:
    bool pressed;

    virtual void on_enter() override;
    virtual void on_update(float dt) override;
};
