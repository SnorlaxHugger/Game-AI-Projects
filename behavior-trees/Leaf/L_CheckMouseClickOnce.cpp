#include <pch.h>
#include "L_CheckMouseClickOnce.h"

L_CheckMouseClickOnce::L_CheckMouseClickOnce() : pressed(false)
{}

void L_CheckMouseClickOnce::on_enter()
{
    BehaviorNode::on_leaf_enter();
}

void L_CheckMouseClickOnce::on_update(float dt)
{
    static bool wasPressed = false; 

    pressed = (InputHandler::get_current_state(MouseButtons::LEFT) == InputHandler::InputState::PRESSED);

    if (pressed && !wasPressed)
    {
        wasPressed = true;

        const auto& mousePos = InputHandler::get_mouse_position();
        const auto& plane = terrain->get_terrain_plane();
        const auto worldPos = renderer->screen_to_world(mousePos.x, mousePos.y, plane);

        if (worldPos.second == true)
        {
            auto& bb = agent->get_blackboard();
            bb.set_value("Click Position", worldPos.first);
            on_success();
        }
        else
        {
            on_failure();
        }
    }
    else if (!pressed)
    {
        wasPressed = false;
        on_failure();
    }

#ifdef DEBUG
    display_leaf_text();
#endif // DEBUG
}
