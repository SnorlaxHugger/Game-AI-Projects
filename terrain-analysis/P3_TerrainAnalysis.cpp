#include <pch.h>
#include "Terrain/TerrainAnalysis.h"
#include "Terrain/MapMath.h"
#include "Agent/AStarAgent.h"
#include "Terrain/MapLayer.h"
#include "Projects/ProjectThree.h"

#include <iostream>

bool ProjectThree::implemented_fog_of_war() const // extra credit
{
    return false;
}

float distance_to_closest_wall(int row, int col)
{
    /*
        Check the euclidean distance from the given cell to every other wall cell,
        with cells outside the map bounds treated as walls, and return the smallest
        distance.  Make use of the is_valid_grid_position and is_wall member
        functions in the global terrain to determine if a cell is within map bounds
        and a wall, respectively.
    */

    float best_distance = FLT_MAX;
    int height = terrain->get_map_height();
    int width = terrain->get_map_width();

    // for rows
    for (int i = -1; i <= height; ++i)
    {
        // for height
        for (int j = -1; j <= width; ++j)
        {
            // cells outside the map bounds treated as walls or if its a wall
            if (!terrain->is_valid_grid_position(i, j) == true || terrain->is_wall(i, j) == true)
            {
                float closest_row = static_cast<float>(i - row);
                float closest_col = static_cast<float>(j - col);
                float d = std::sqrt(closest_row * closest_row + closest_col * closest_col);

                if (d < best_distance)
                {
                    best_distance = d;
                }
            }
        }
    }

    return best_distance;
}

bool is_clear_path(int row0, int col0, int row1, int col1)
{
    /*
        Two cells (row0, col0) and (row1, col1) are visible to each other if a line
        between their centerpoints doesn't intersect the four boundary lines of every
        wall cell.  You should puff out the four boundary lines by a very tiny amount
        so that a diagonal line passing by the corner will intersect it.  Make use of the
        line_intersect helper function for the intersection test and the is_wall member
        function in the global terrain to determine if a cell is a wall or not.
    */

    int height = terrain->get_map_height();
    int width = terrain->get_map_width();

    Vec2 LineStart = { static_cast<float>(row0), static_cast<float>(col0) };
    Vec2 LineEnd   = { static_cast<float>(row1), static_cast<float>(col1) };
    const float PuffedHalf = 0.5f + 0.001f;

    // MAKE SURE WE ONLY LOOK AT THE BOX OF THE 2 POINTS, slide 28 :,) 
    int minRow = std::min(row0, row1) - 1;
    int maxRow = std::max(row0, row1) + 1;
    int minCol = std::min(col0, col1) - 1;
    int maxCol = std::max(col0, col1) + 1;

    for (int row = minRow; row < maxRow; ++row)
    {
        for (int col = minCol; col < maxCol; ++col)
        {
            // if not a wall dont bother go nxt or if its not on da map at all.
            if (!terrain->is_valid_grid_position(row, col) || terrain->is_wall(row, col) == false)
            {
                continue;
            }

            Vec2 TopLeft     = {row - PuffedHalf, col - PuffedHalf};
            Vec2 TopRight    = {row - PuffedHalf, col + PuffedHalf};
            Vec2 BottomLeft  = {row + PuffedHalf, col - PuffedHalf};
            Vec2 BottomRight = {row + PuffedHalf, col + PuffedHalf};

            // top and bottom
            if (line_intersect(LineStart, LineEnd, TopLeft, TopRight) || line_intersect(LineStart, LineEnd, BottomLeft, BottomRight))
            {
                return false;
            }

            // left and right 
            if (line_intersect(LineStart, LineEnd, TopLeft, BottomLeft) || line_intersect(LineStart, LineEnd, TopRight, BottomRight))
            {
                return false;
            }

        }
    }

    // no hit any wall
    return true;
}

void analyze_openness(MapLayer<float> &layer)
{
    /*
        Mark every cell in the given layer with the value 1 / (d * d),
        where d is the distance to the closest wall or edge.  Make use of the
        distance_to_closest_wall helper function.  Walls should not be marked.
    */

    int height = terrain->get_map_height();
    int width = terrain->get_map_width();
    
    for (int row = 0; row < height; ++row)
    {
        for (int col = 0; col < width; ++col)
        {
            // if its a wall then dn 
            if (terrain->is_wall(row, col) == true)
            {
                continue;   
            }

            float closest_distance = distance_to_closest_wall(row, col);

            // value = 1 / (d * d)
            float value = 1.0f / (closest_distance * closest_distance);

            // Write that number into this cell. The engine reads it and paints the color.
            layer.set_value(row, col, value);
        }
    }
}

void analyze_visibility(MapLayer<float> &layer)
{
    /*
        Mark every cell in the given layer with the number of cells that
        are visible to it, divided by 160 (a magic number that looks good).  Make sure
        to cap the value at 1.0 as well.

        Two cells are visible to each other if a line between their centerpoints doesn't
        intersect the four boundary lines of every wall cell.  Make use of the is_clear_path
        helper function.
    */

    int height = terrain->get_map_height();
    int width = terrain->get_map_width();

    for (int row = 0; row < height; ++row)
    {
        for (int col = 0; col < width; ++col)
        {
            int found = 0;

            for (int row2 = 0; row2 < height; ++row2)
            {
                for (int col2 = 0; col2 < width; ++col2)
                {
                    if (is_clear_path(row, col, row2, col2))
                    {
                        ++found;  
                    }
                }
            }
            
            float Visible = std::min(static_cast<float>(found) / 160.0f, 1.0f);
            layer.set_value(row, col, Visible);
        }

    }
}

void analyze_visible_to_cell(MapLayer<float> &layer, int row, int col)
{
    /*
        For every cell in the given layer mark it with 1.0
        if it is visible to the given cell, 0.5 if it isn't visible but is next to a visible cell,
        or 0.0 otherwise.

        Two cells are visible to each other if a line between their centerpoints doesn't
        intersect the four boundary lines of every wall cell.  Make use of the is_clear_path
        helper function.
    */

    int height = terrain->get_map_height();
    int width = terrain->get_map_width();

    // who can see this cell
    for (int row2 = 0; row2 < height; ++row2)
    {
        for (int col2 = 0; col2 < width; ++col2)
        {
            if (is_clear_path(row, col, row2, col2))
            {
                layer.set_value(row2, col2, 1.0f);
            }

            else
            {
                layer.set_value(row2, col2, 0.0f);   
            }
        }
    }


    // dark cells touching bright cells get to be half lit
    for (int row3 = 0; row3 < height; ++row3)
    {
        for (int col3 = 0; col3 < width; ++col3)
        {
            // only care about cells that are currently dark & not a wall
            if (layer.get_value(row3, col3) != 0.0f || terrain->is_wall(row3, col3))
            {
                continue;
            }


            // check if any of its 8 neighbours are bright
            bool NextToVisible = false;
            for (int dr = -1; dr <= 1; ++dr)
            {
                for (int dc = -1; dc <= 1; ++dc)
                {
                    // skip itself
                    if (dr == 0 && dc == 0)
                    {
                        continue;              
                    }

                    int nr = row3 + dr;           // neighbor row
                    int nc = col3 + dc;           // neighbor col

                    // make sure its on the map and it is bright
                    if (terrain->is_valid_grid_position(nr, nc) && layer.get_value(nr, nc) == 1.0f)
                    {
                        NextToVisible = true;
                    }
                }
            }

            // if nxt then half lit
            if (NextToVisible)
            {
                layer.set_value(row3, col3, 0.5f);  
            }
        }
    }

    // WRITE YOUR CODE HERE
}

// THIS IS THE ONE FOR PLAYER POV
void analyze_agent_vision(MapLayer<float> &layer, const Agent *agent)
{
    /*
        For every cell in the given layer that is visible to the given agent,
        mark it as 1.0, otherwise don't change the cell's current value.

        You must consider the direction the agent is facing.  All of the agent data is
        in three dimensions, but to simplify you should operate in two dimensions, the XZ plane.

        Take the dot product between the view vector and the vector from the agent to the cell,
        both normalized, and compare the cosines directly instead of taking the arccosine to
        avoid introducing floating-point inaccuracy (larger cosine means smaller angle).

        Give the agent a field of view slighter larger than 180 degrees.

        Two cells are visible to each other if a line between their centerpoints doesn't
        intersect the four boundary lines of every wall cell.  Make use of the is_clear_path
        helper function.
    */

    int height = terrain->get_map_height();
    int width = terrain->get_map_width();
    Vec3 AgentPos = agent->get_position();
    GridPos AgentCell = terrain->get_grid_position(AgentPos);   

    // Where is forward for them
    Vec3 forward = agent->get_forward_vector();
    Vec2 facing = { forward.x, forward.z };     // dont need up down, just the top,bot,left,right
    facing.Normalize();                         // make it length 1


    // agent a field of view slighter larger than 180 degrees.
    const float FovDegrees = 190.0f;        

    // then we make da cone
    const float CosThreshold = std::cos((FovDegrees * 0.5f) * PI / 180.0f);


    for (int row = 0; row < height; ++row)
    {
        for (int col = 0; col < width; ++col)
        {
            // arrow pointing from the agent to this cell (flat)
            Vec3 CellPos = terrain->get_world_position(row, col);
            Vec2 ToCell(CellPos.x - AgentPos.x, CellPos.z - AgentPos.z);

            // do the tile im standing on :p
            if (ToCell.LengthSquared() < FLT_EPSILON)
            {
                layer.set_value(row, col, 1.0f);    
                continue;
            }

            ToCell.Normalize();

            // dot of two length arrows = cosine of the angle between them
            float dot = facing.Dot(ToCell);

            // I seeeeee youuuuu, and no walk blocking
            if (dot >= CosThreshold && is_clear_path(AgentCell.row, AgentCell.col, row, col))
            {
                // light up
                layer.set_value(row, col, 1.0f);   
            }
        }
    }

    // WRITE YOUR CODE HERE
}

void propagate_solo_occupancy(MapLayer<float> &layer, float decay, float growth)
{
    /*
        For every cell in the given layer:

            1) Get the value of each neighbor and apply decay factor
            2) Keep the highest value from step 1
            3) Linearly interpolate from the cell's current value to the value from step 2
               with the growing factor as a coefficient.  Make use of the lerp helper function.
            4) Store the value from step 3 in a temporary layer.
               A float[40][40] will suffice, no need to dynamically allocate or make a new MapLayer.

        After every cell has been processed into the temporary layer, write the temporary layer into
        the given layer;
    */

    int height = terrain->get_map_height();
    int width = terrain->get_map_width();
    float TempArray[40][40];

    for (int row = 0; row < height; ++row)
    {
        for (int col = 0; col < width; ++col)
        {
            float lay = layer.get_value(row, col);

            if (terrain->is_wall(row, col) == true)
            {
                TempArray[row][col] = lay;
                continue;
            }

            float MAX = 0;

            for (int dr = -1; dr <= 1; ++dr)
            {
                for (int dc = -1; dc <= 1; ++dc)
                {
                    if (dc == 0 && dr == 0)
                    {
                        continue;
                    }

                    int Another_L = row + dr;
                    int Another_R = col + dc;

                    if (!terrain->is_valid_grid_position(Another_L, Another_R) || terrain->is_wall(Another_L, Another_R))
                    {
                        continue;
                    }

                    // if its not diagonal then 1, else 1.41 or sqrt2
                    float dist = (dr != 0 && dc != 0)? sqrt(2.0) : 1;

                    float decaying = layer.get_value(Another_L, Another_R) * std::exp(-dist * decay);

                    if(MAX < decaying)
                    {
                        MAX = decaying;
                    }
                }
            }

            TempArray[row][col] = lerp(lay, MAX, growth);
        }
    }

    for (int row = 0; row < height; ++row)
    {
        for (int col = 0; col < width; ++col)
        {
            layer.set_value(row, col, TempArray[row][col]);
        }
    }
}

void normalize_solo_occupancy(MapLayer<float> &layer)
{
    /*
        Determine the maximum value in the given layer, and then divide the value
        for every cell in the layer by that amount.  This will keep the values in the
        range of [0, 1].  Negative values should be left unmodified.
    */
    int height = terrain->get_map_height();
    int width = terrain->get_map_width();
    float max = 0;

    for (int row = 0; row < height; ++row)
    {
        for (int col = 0; col < width; ++col)
        {
            float check = layer.get_value(row, col);
            if (check > max)
            {
                max = check;
            }
        }
    }

    // Neg value get unmoded
    if (max <= 0)
    {
        return;
    }

    for (int row = 0; row < height; ++row)
    {
        for (int col = 0; col < width; ++col)
        {
            float value = layer.get_value(row,col);
            if (value > 0)
            {
                layer.set_value(row,col, value/max);
            }
        }
    }
    // WRITE YOUR CODE HERE
}

void enemy_field_of_view(MapLayer<float> &layer, float fovAngle, float closeDistance, float occupancyValue, AStarAgent *enemy)
{
    /*
        First, clear out the old values in the map layer by setting any negative value to 0.
        Then, for every cell in the layer that is within the field of view cone, from the
        enemy agent, mark it with the occupancy value.  Take the dot product between the view
        vector and the vector from the agent to the cell, both normalized, and compare the
        cosines directly instead of taking the arccosine to avoid introducing floating-point
        inaccuracy (larger cosine means smaller angle).

        If the tile is close enough to the enemy (less than closeDistance),
        you only check if it's visible to enemy.  Make use of the is_clear_path
        helper function.  Otherwise, you must consider the direction the enemy is facing too.
        This creates a radius around the enemy that the player can be detected within, as well
        as a fov cone.
    */
    int height = terrain->get_map_height();
    int width = terrain->get_map_width();

    // clear out old value first
    for (int row = 0; row < height; ++row)
    {
        for (int col = 0; col < width; ++col)
        {
            float value = layer.get_value(row, col);
            if (value < 0)
            {
                layer.set_value(row, col, 0);
            }

        }
    }

    Vec3 Pos = enemy->get_position();
    GridPos EnemyGridPos = terrain->get_grid_position(Pos);
    Vec3 forward = enemy->get_forward_vector();
    Vec2 facing(forward.x, forward.z);
    facing.Normalize();

    // then we make da cone
    const float CosThreshold = std::cos((fovAngle * 0.5f) * PI / 180.0f);

    // now we check dist
    for (int row = 0; row < height; ++row)
    {
        for (int col = 0; col < width; ++col)
        {
            if (is_clear_path(EnemyGridPos.row, EnemyGridPos.col, row, col) == false)
            {
                continue;
            }


            Vec3 CellPos = terrain->get_world_position(row, col);
            Vec2 ToCell(CellPos.x - Pos.x, CellPos.z - Pos.z);
            float distance = ToCell.Length();

            // I can seee youuuu
            if (distance < closeDistance)
            {
                layer.set_value(row, col, occupancyValue);
            }

            // too far away
            else
            {
                ToCell.Normalize();

                // In my FOV range?
                if (facing.Dot(ToCell) >= CosThreshold) 
                {
                    layer.set_value(row, col, occupancyValue);
                }
            }
        }
    }

    // WRITE YOUR CODE HERE
}

bool enemy_find_player(MapLayer<float> &layer, AStarAgent *enemy, Agent *player)
{
    /*
        Check if the player's current tile has a negative value, ie in the fov cone
        or within a detection radius.
    */

    const auto &playerWorldPos = player->get_position();

    const auto playerGridPos = terrain->get_grid_position(playerWorldPos);

    // verify a valid position was returned
    if (terrain->is_valid_grid_position(playerGridPos) == true)
    {
        if (layer.get_value(playerGridPos) < 0.0f)
        {
            return true;
        }
    }

    // player isn't in the detection radius or fov cone, OR somehow off the map
    return false;
}

bool enemy_seek_player(MapLayer<float> &layer, AStarAgent *enemy)
{
    /*
        Attempt to find a cell with the highest nonzero value (normalization may
        not produce exactly 1.0 due to floating point error), and then set it as
        the new target, using enemy->path_to.

        If there are multiple cells with the same highest value, then pick the
        cell closest to the enemy.

        Return whether a target cell was found.
    */

    int height = terrain->get_map_height();
    int width = terrain->get_map_width();

    Vec3 Pos = enemy->get_position();
    GridPos EnemyGridPos = terrain->get_grid_position(Pos);
    
    float BestValue = 0.0f;     
    float BestDist = FLT_MAX;   
    int   BestRow = -1;         
    int   BestCol = -1;

    for (int row = 0; row < height; ++row)
    {
        for (int col = 0; col < width; ++col)
        {
            float value = layer.get_value(row, col);
            if (value <= 0.0f)
            {
                continue;
            }

            // grid distance from the enemy to this cell (for the tie-break)
            float RowDistance = static_cast<float>(row - EnemyGridPos.row);
            float ColDistance = static_cast<float>(col - EnemyGridPos.col);
            float Distance = std::sqrt(RowDistance * RowDistance + ColDistance * ColDistance);

            // new best if: higher value wins; on a tie, the closer cell wins
            if (value > BestValue || (value == BestValue && Distance < BestDist))
            {
                BestValue = value;
                BestDist = Distance;
                BestRow = row; 
                BestCol = col;
            }


        }
    }

    if (BestRow == -1)
    {
        return false;
    }

    enemy->path_to(terrain->get_world_position(BestRow, BestCol));
    return true;
}
