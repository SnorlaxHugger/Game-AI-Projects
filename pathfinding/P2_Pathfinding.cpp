#include <pch.h>
#include "Projects/ProjectTwo.h"
#include "P2_Pathfinding.h"
#include <algorithm>
#include <iterator>
#include <cstdlib>
#include <climits>    

// The 8 directions
static const int dRow[8] = { -1, -1, -1,  0, 0,  1, 1, 1 };
static const int dCol[8] = { -1,  0,  1, -1, 1, -1, 0, 1 };

#pragma region Extra Credit 
bool ProjectTwo::implemented_floyd_warshall()
{
    return true;                 
}

bool ProjectTwo::implemented_goal_bounding()
{
    return true;                     
}
#pragma endregion

bool AStarPather::initialize()
{
    // Listen for map changes so we can refresh the grid dimensions (and, later,
    // precompute neighbors). MAP_CHANGE fires whenever a map loads or you switch maps.
    Callback cb = std::bind(&AStarPather::on_map_change, this);
    Messenger::listen_for_message(Messages::MAP_CHANGE, cb);

    return true; // return false if any errors actually occur, to stop engine initialization
}

void AStarPather::on_map_change()
{
    // The flat `grid` is already max-sized, so nothing is resized here. We just cache
    // the current map's dimensions: mapWidth becomes our row stride, so a cell
    // (row, col) lives at grid[row * mapWidth + col].
    mapWidth  = terrain->get_map_width();
    mapHeight = terrain->get_map_height();
    goalBoundsReady = false;                    
    fwReady = false;                            

    // Allocate the grid pos of the new map. What node is wut pos
    for (int r = 0; r < mapHeight; ++r)
    {
        for (int c = 0; c < mapWidth; ++c)
        {
            //get_node(r, c).gridPos = GridPos{ r, c };
            //get_node(r, c).iteration = 0;

            Node& n = get_node(r, c);
            n.gridPos = GridPos{ r, c };
            n.iteration = 0;                
            
            // Precompute all da legal moves(check for walls & corner cut) once from this tiles all into 1 byte & its only done once.
            n.neighbors = 0;
            for (int i = 0; i < 8; ++i)
            {
                const int nr = r + dRow[i];
                const int nc = c + dCol[i];

                if (!terrain->is_valid_grid_position(nr, nc)) // off the map
                {
                    continue;    
                }

                if (terrain->is_wall(nr, nc)) // it's a wall
                {
                    continue;                    
                }

                const bool diag = (dRow[i] != 0 && dCol[i] != 0);
                if (diag && (terrain->is_wall(r, nc) || terrain->is_wall(nr, c)))  // can cut corner
                {
                    continue;  
                }

                n.neighbors |= (1 << i);    // if legal ,set this direction bit
            }
        }
    }
}

void AStarPather::shutdown()
{
    /*
        Free any dynamically allocated memory or any other general house-
        keeping you need to do during shutdown.
    */
}

float AStarPather::heuristic(const GridPos& a, const GridPos& b, Heuristic type) const
{
    // Must be positive
    const int xDiff = std::abs(a.row - b.row);
    const int yDiff = std::abs(a.col - b.col);

    switch (type)
    {
    case Heuristic::OCTILE:      // The one for the speed test. formula from slide 52 
        return std::min(xDiff, yDiff) * SQRT2 + std::max(xDiff, yDiff) - std::min(xDiff, yDiff);

    case Heuristic::CHEBYSHEV:   // diagonal costs the same as straight
        return static_cast<float>(std::max(xDiff, yDiff));

    case Heuristic::INCONSISTENT: // Use this code in your project for the inconsistent heuristic. idk rlly
        if ((a.row + a.col) % 2 > 0)
        {
            return std::sqrt(static_cast<float>(xDiff * xDiff + yDiff * yDiff));
        }
        return 0.0f;

    case Heuristic::MANHATTAN:   // just add them up???
        return static_cast<float>(xDiff + yDiff);

    case Heuristic::EUCLIDEAN:   // Just the straight line distance using hypo. Ofc not thru wall XD 
        return std::sqrt(static_cast<float>(xDiff * xDiff + yDiff * yDiff));


    default:
        return 0.0f;
    }
}


// Make a box from 3 nodes, then we check if there is a wall in this box we made, if yes, then yeah cant do rubberbanding, 
// but if no, then yeah can make delete the middle one 
bool AStarPather::is_box_clear(const GridPos& a, const GridPos& b) const
{
    const int MinX = std::min(a.row, b.row), MaxX = std::max(a.row, b.row);
    const int MinY = std::min(a.col, b.col), MaxY = std::max(a.col, b.col);

    
    for (int x = MinX; x <= MaxX; ++x)
    {
        for (int y = MinY; y <= MaxY; ++y)
        {
            // once we hit a wall, das it, GTFO, we no rubberband
            if (terrain->is_wall(x, y))
            {
                return false;   
            }
        }
    }

    return true;                
}


// Get 3 points at a time and check if we can get rid of the middle point. Just like the middle child (Speaking as a First child) /j
void AStarPather::rubber_band(WaypointList& path) const
{
    // Min 3 node
    if (path.size() < 3) 
    {
        return;
    }

    // std::next gives the wuts is next up in the WaypointList container(a list too xd)
    auto a = path.begin();               
    auto b = std::next(a);                
    auto c = std::next(b);               

    while (c != path.end())
    {
        const GridPos ga = terrain->get_grid_position(*a);
        const GridPos gc = terrain->get_grid_position(*c);

        // no wall in our box
        if (is_box_clear(ga, gc)) 
        {
            path.erase(b);        // yes no box, so remove b 
            b = c;                // but we also make c be the middle while the next one (aka d), will be C. do til wall is found in box
            c = std::next(b);    
        }

        // wall inside our box
        else
        {
            // check the next set of 3 
            a = b;  
            b = c;  
            c = std::next(c);   
        }
    }
}

// Just a loop that trys to add a point back if gap is > 1.5 of a gird between 2 points
void AStarPather::add_points_back(WaypointList& path) const
{
    if (path.size() < 2)
    {
        return;
    }

    // grab the distance of one grid to 1 grid. 
    const float cellSize = Vec3::Distance(terrain->get_world_position(0, 0), terrain->get_world_position(0, 1));
    const float maxGap = 1.5f * cellSize;

    // From the start to the goal, we keep looping thru to find places to add points
    for (auto i = path.begin(); std::next(i) != path.end(); )
    {
        // first we get the next point from the list
        auto nextIt = std::next(i);

        // we then get the distance of those two, then we check if its more then 1.5 gird space, if yes then add point
        const float dist = Vec3::Distance(*i, *nextIt);
        if (dist > maxGap)
        {
            // so in cases like rubberbanding, it can be very far. so we jsut put one every 1.5, so this is how many 1.5 we can fit in your mama :>
            const int pieces = static_cast<int>(std::ceil(dist / maxGap));

            for (int j = 1; j < pieces; ++j)
            {
                // fraction from distance for each point to be added from the starting point
                const float dist = static_cast<float>(j) / pieces;

                // add the next point, lerp: add frac dist of distance A to B, 
                path.insert(nextIt, Vec3::Lerp(*i, *nextIt, dist));
            }
        }

        i = nextIt; // assign i to be the next spot(those from the original lsit , not added from the the loop above^^)
    }
}


// Using Catmull-Rom spline, smooth/curve the walking line 
void AStarPather::smooth(WaypointList& path) const
{
    if (path.size() < 2)
    {
        return;                           
    }

    const std::vector<Vec3> pts(path.begin(), path.end());         // container for adding spline to this path
    const size_t last = pts.size() - 1;

    // So we build the smooth path here.
    WaypointList result;
    result.push_back(pts[0]);                                 
    for (size_t i = 0; i < last; ++i)                           
    {
        // Idk why tbh but p1 and p2 are the same from the starting point
        const Vec3& p1 = pts[(i == 0) ? 0 : i - 1];                 
        const Vec3& p2 = pts[i];
        const Vec3& p3 = pts[i + 1];
        const Vec3& p4 = pts[(i + 1 == last) ? last : i + 2];       // so as to not grab stuff of out bound :p

        // SO C++ HAS THIS ALR!?!?!? IN 2002 WTF :D
        result.push_back(Vec3::CatmullRom(p1, p2, p3, p4, 0.25f));
        result.push_back(Vec3::CatmullRom(p1, p2, p3, p4, 0.50f));
        result.push_back(Vec3::CatmullRom(p1, p2, p3, p4, 0.75f));
        result.push_back(p3);                               
    }

    path = result;                                                   // replace the straight path with the smoothed one
}

// Goal Bounding precomputtion (slide 89)
// We run Dijkstra FROM every walkable tile. Each reached node remembers which of the source's
void AStarPather::compute_goal_bounds()
{
    const int nodeCount = mapWidth * mapHeight;

    // 8 boxes per node, all reset to empty 
    goalBounds.assign(static_cast<size_t>(nodeCount) * 8, Bounds{ SHRT_MAX, SHRT_MAX, -1, -1 });

    for (int sr = 0; sr < mapHeight; ++sr)
    {
        for (int sc = 0; sc < mapWidth; ++sc)
        {
            // is a wall, no need flood it 
            if (terrain->is_wall(sr, sc))
            {
                continue;  
            }

            ++currentIteration;
            openList.clear();

            Node& source = visit(sr, sc);
            source.parent     = nullptr;
            source.givenCost  = 0.0f;
            source.finalCost  = 0.0f;            // Dijkstra: priority = g only. so no heuristic
            source.originEdge = EDGE_NONE;     
            source.onList     = OnList::Open;
            openList.push(&source);

            // this source's 8 boxes
            Bounds* boxes = &goalBounds[static_cast<size_t>(sr * mapWidth + sc) * 8];  

            Node* cur;
            while ((cur = openList.pop_cheapest()) != nullptr)
            {
                // cur is finalized now? Then grow the box for the edge its optimal path first used.

                // skip the source tile itself :p
                if (cur->originEdge != EDGE_NONE)  
                {
                    Bounds& box = boxes[cur->originEdge];
                    const short r = static_cast<short>(cur->gridPos.row);
                    const short c = static_cast<short>(cur->gridPos.col);
                    if (r < box.minRow)
                    {
                        box.minRow = r;
                    }
                    
                    if (c < box.minCol) 
                    {
                         box.minCol = c; 
                    }
                    
                    if (r > box.maxRow)
                    {
                        box.maxRow = r;
                    }

                    if (c > box.maxCol)
                    {
                        box.maxCol = c;
                    }
                }

                cur->onList = OnList::Closed;

                const unsigned char validDirs = cur->neighbors;
                for (int i = 0; i < 8; ++i)
                {
                    if (!(validDirs & (1 << i))) continue;

                    const int nx = cur->gridPos.row + dRow[i];
                    const int ny = cur->gridPos.col + dCol[i];
                    const bool diagonal = (dRow[i] != 0 && dCol[i] != 0);
                    const float newG = cur->givenCost + (diagonal ? SQRT2 : 1.0f);

                    // which edge left the source, if cur is the source, it's direction i, otherwise just inherit
                    const unsigned char childOrigin = (cur->originEdge == EDGE_NONE) ? static_cast<unsigned char>(i) : cur->originEdge;

                    Node& child = visit(nx, ny);
                    if (child.onList == OnList::None)
                    {
                        child.parent = cur; child.givenCost = newG; child.finalCost = newG;
                        child.originEdge = childOrigin; child.onList = OnList::Open;
                        openList.push(&child);
                    }

                    // cheaper route found so we take themmm
                    else if (newG < child.givenCost)  
                    {
                        child.parent = cur; 
                        child.givenCost = newG; 
                        child.finalCost = newG;
                        child.originEdge = childOrigin; 
                        child.onList = OnList::Open;   // reopen incase it was closed
                        openList.push(&child);
                    }
                }
            }
        }
    }
}

// Floyd-Warshall 
void AStarPather::compute_floyd_warshall()
{
    const size_t N = static_cast<size_t>(mapWidth) * mapHeight;

    // First make everything unreachable 
    fwDist.assign(N * N, FW_INF);
    fwNext.assign(N * N, EDGE_NONE);

    
    for (int r = 0; r < mapHeight; ++r)
    {
        for (int c = 0; c < mapWidth; ++c)
        {
            const size_t i = static_cast<size_t>(r) * mapWidth + c;
            fwDist[i * N + i] = 0.0f;

            const unsigned char validDirs = get_node(r, c).neighbors;
            for (int d = 0; d < 8; ++d)
            {
                if (!(validDirs & (1 << d))) continue;
                const size_t j = static_cast<size_t>(r + dRow[d]) * mapWidth + (c + dCol[d]);
                const bool diagonal = (dRow[d] != 0 && dCol[d] != 0);
                fwDist[i * N + j] = diagonal ? SQRT2 : 1.0f;
                fwNext[i * N + j] = static_cast<unsigned char>(d);
            }
        }
    }

    // da triple loop 
    for (size_t k = 0; k < N; ++k)
    {
        for (size_t i = 0; i < N; ++i)
        {
            const float dik = fwDist[i * N + k];
            if (dik >= FW_INF)
            {
                continue;
            }

            const float* distK = &fwDist[k * N];     // for row k
            float* distI = &fwDist[i * N];           // for row i

            const unsigned char firstStepIK = fwNext[i * N + k];

            for (size_t j = 0; j < N; ++j)
            {
                const float through = dik + distK[j];
                if (through < distI[j])
                {
                    distI[j] = through;
                    fwNext[i * N + j] = firstStepIK; 
                }
            }
        }
    }

}

// Floyd-Warshall loop up table cheatsheet :>
PathResult AStarPather::build_fw_path(PathRequest& request, const GridPos& goalPos)
{
    request.path.clear();

    const size_t N = static_cast<size_t>(mapWidth) * mapHeight;
    const GridPos startPos = terrain->get_grid_position(request.start);
    const size_t startIdx  = static_cast<size_t>(startPos.row) * mapWidth + startPos.col;
    const size_t goalIdx   = static_cast<size_t>(goalPos.row) * mapWidth + goalPos.col;

    // the goal is unreachable...
    if (startIdx != goalIdx && fwNext[startIdx * N + goalIdx] == EDGE_NONE)
    {
        return PathResult::IMPOSSIBLE;   // don't add to the start
    }

    // follow the table's first-step hops from start to goal
    GridPos cur = startPos;
    request.path.push_back(terrain->get_world_position(cur));
    while (!(cur.row == goalPos.row && cur.col == goalPos.col))
    {
        const size_t curIdx     = static_cast<size_t>(cur.row) * mapWidth + cur.col;
        const unsigned char dir = fwNext[curIdx * N + goalIdx];

        //shouldn't trigger if reachable
        if (dir == EDGE_NONE)
        {
            return PathResult::IMPOSSIBLE;    
        }

        cur = GridPos{ cur.row + dRow[dir], cur.col + dCol[dir] };
        request.path.push_back(terrain->get_world_position(cur));
    }

    // this part i just follow A*
    if (request.settings.rubberBanding)
    {
        rubber_band(request.path);
    }

    if (request.settings.smoothing)
    {
        if (request.settings.rubberBanding)
        {
            add_points_back(request.path);
        }

        smooth(request.path);
    }

    return PathResult::COMPLETE;
}

PathResult AStarPather::compute_path(PathRequest &request)
{
    /*
        This is where you handle pathing requests, each request has several fields:

        start/goal - start and goal world positions
        path - where you will build the path upon completion, path should be
            start to goal, not goal to start
        heuristic - which heuristic calculation to use
        weight - the heuristic weight to be applied
        newRequest - whether this is the first request for this path, should generally
            be true, unless single step is on

        smoothing - whether to apply smoothing to the path
        rubberBanding - whether to apply rubber banding
        singleStep - whether to perform only a single A* step
        debugColoring - whether to color the grid based on the A* state:
            closed list nodes - yellow
            open list nodes - blue

            use terrain->set_color(row, col, Colors::YourColor);
            also it can be helpful to temporarily use other colors for specific states
            when you are testing your algorithms

        method - which algorithm to use: A*, Floyd-Warshall, JPS+, or goal bounding,
            will be A* generally, unless you implement extra credit features

        The return values are:
            PROCESSING - a path hasn't been found yet, should only be returned in
                single step mode until a path is found
            COMPLETE - a path to the goal was found and has been built in request.path
            IMPOSSIBLE - a path from start to goal does not exist, do not add start position to path
    */
    
    // First, get the goal pos
    const GridPos goalPos = terrain->get_grid_position(request.goal);

    // Goal Bounding 
    if (request.settings.method == Method::GOAL_BOUNDING && !goalBoundsReady)
    {
        compute_goal_bounds();
        goalBoundsReady = true;
    }

    // Floyd-Warshall: build the all-pairs tables once per map on the first FW request.
    if (request.settings.method == Method::FLOYD_WARSHALL && !fwReady && static_cast<size_t>(mapWidth) * mapHeight <= 4096)
    {
        compute_floyd_warshall();
        fwReady = true;
    }

    // Floyd-Warshall: tables ready, easyyy look up
    if (request.settings.method == Method::FLOYD_WARSHALL && fwReady)
    {
        return build_fw_path(request, goalPos);
    }

    // Goal Bounding pruning is active only for this method, so plain A* stays exactly as before.
    const bool usingGoalBounding = (request.settings.method == Method::GOAL_BOUNDING);

    // first call, so clear everything and start from fresh.  
    if (request.newRequest)
    {
        request.path.clear();
        openList.clear();

        // To mark every cell as unexplored(SLOWWWWW)
        /*for (int r = 0; r < mapHeight; ++r)
        {
            for (int c = 0; c < mapWidth; ++c)
            {
                get_node(r, c).onList = OnList::None;
            }
        }*/

        // dont need wipe and reinitialize unexplored again, jsut auto assign when its a new search(FASTTTTTTT)
        ++currentIteration;

        const GridPos startPos = terrain->get_grid_position(request.start);

        //Node& start = get_node(startPos);
        Node& start = visit(startPos);
        start.parent    = nullptr;
        start.givenCost = 0.0f;
        start.finalCost = heuristic(startPos, goalPos, request.settings.heuristic) * request.settings.weight;
        start.onList    = OnList::Open;
        openList.push(&start);

        if (request.settings.debugColoring) terrain->set_color(startPos, Colors::Blue);
    }

    // loop til we reach the goal or til we search every possible node we can touch.
    // pop_cheapest() hands back the cheapest live node, or nullptr when the open list is empty.
    Node* parent;
    while ((parent = openList.pop_cheapest()) != nullptr) // find and grab cheapest searched node 
    {

        // YIPPEE WE FOUND THE GOAL NODE
        if (parent->gridPos == goalPos)
        {
            // Now walk thru the parents pointer til we are at the start so we can build the path
            for (Node* n = parent; n != nullptr; n = n->parent)
            {
                request.path.push_front(terrain->get_world_position(n->gridPos));
            }

            // If rubberbanding is enabled.
            // Once we found the goal, cut all da middles when we can
            if (request.settings.rubberBanding)
            {
                rubber_band(request.path);
            }

            // If smoothing is enabled.
            // add points back (>1.5 grid units) first then add the splines.
            if (request.settings.smoothing)
            {
                if (request.settings.rubberBanding)
                {
                    add_points_back(request.path);
                }
                smooth(request.path);
            }

            return PathResult::COMPLETE;
        }


        // this will be our starting pos for vvvv
        const GridPos& p = parent->gridPos;

        // precomputed legal moves (1 bit per direction)
        const unsigned char validDirs = parent->neighbors;   

        for (int i = 0; i < 8; ++i)
        {
            // no legal, go next
            if (!(validDirs & (1 << i)))
            {
                continue;
            }

            // Goal Bounding: skip this edge unless the goal lies inside its precomputed box.
            if (usingGoalBounding)
            {
                const Bounds& box = goalBounds[(static_cast<size_t>(p.row) * mapWidth + p.col) * 8 + i];

                if (goalPos.row < box.minRow || goalPos.row > box.maxRow || goalPos.col < box.minCol || goalPos.col > box.maxCol)
                {
                    continue;
                }
            }

            const int NewX = p.row + dRow[i];
            const int NewY = p.col + dCol[i];
            const bool diagonal = (dRow[i] != 0 && dCol[i] != 0);

            // MAKE SURE ITS THE RIGHT COST. (Might change later for the fixed point?)
            const float stepCost = diagonal ? SQRT2 : 1.0f;
            const float newGiven = parent->givenCost + stepCost;

            // Okay we got the neightbour node
            // Node& child = get_node(NewX, NewY);
            Node& child = visit(NewX, NewY);
            if (child.onList == OnList::None) // was it ever on the open/close list? Else we add it to the open list
            {
                child.parent = parent;
                child.givenCost = newGiven;
                child.finalCost = newGiven + heuristic(child.gridPos, goalPos, request.settings.heuristic) * request.settings.weight;
                child.onList = OnList::Open;
                openList.push(&child);
                if (request.settings.debugColoring) terrain->set_color(child.gridPos, Colors::Blue);
            }

            // update if the route we got to this child node is cheaper
            else if (newGiven < child.givenCost)
            {
                const bool wasClosed = (child.onList == OnList::Closed);
                child.parent = parent;
                child.givenCost = newGiven;
                child.finalCost = newGiven + heuristic(child.gridPos, goalPos, request.settings.heuristic) * request.settings.weight;

                // It was originally in the close list, so now put it back on the open list
                if (wasClosed)
                {
                    child.onList = OnList::Open; openList.push(&child);
                    if (request.settings.debugColoring) terrain->set_color(child.gridPos, Colors::Blue);
                }
                else
                {
                    openList.update(&child);
                }
            }
        }

        parent->onList = OnList::Closed;   // node explored, so marked closed to never explore it agaoin.
        if (request.settings.debugColoring) terrain->set_color(parent->gridPos, Colors::Yellow);

        // For single step mode: one expansion per frame, then resume on the next frame.
        if (request.settings.singleStep)
        {
            return PathResult::PROCESSING;
        }
    }

    // At this point we hv explored all the nodes we can touch, so its impossible to raech it.
    return PathResult::IMPOSSIBLE;
}
