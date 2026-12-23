#pragma once
#include "Misc/PathfindingDetails.hpp"
#include <vector>

// I love a good old scoped >:)
enum class OnList : unsigned char { None, Open, Closed };

struct Node
{
    Node* parent;               // Parent
    GridPos gridPos;            // Nodes location
    float finalCost;            // Final cost f(x):  f(x) = g + h * weight
    float givenCost;            // Given cost g(x)
    unsigned char neighbors;    // Store the precomputed neighbors as a byte(8 char for each direction info) in memory at start, 
                                // then if need check just look at mem, no need do check anymore, slide 38.
    unsigned int iteration;
    OnList       onList;        // On open/closed list?
    unsigned char originEdge;   // For Goal Bounding precompution 
};

// Open list that holds pointers to the nodes 
// ^^^^ nodes discovered but not yet expanded. tldr: "the to-do list"
struct OpenList
{
    // popping the cheapest means scanning the whole list(O(n), so instead, we section them first by popping from the lowest non-empty bucket
    static constexpr float BUCKET_WIDTH = 0.1f;      // range for each bucket. IDK ANYMORE, I SPENT AN HOUR FINDING IT AND ITS LIEK STILL 0.36 AT BEST
    std::vector<std::vector<Node*>> buckets;         // buckets[k] holds nodes with f in [k*BUCKET_WIDTH, (k+1)*BUCKET_WIDTH)
    size_t lowest = 0;                              

    static size_t bucket_of(float f) { return static_cast<size_t>(f / BUCKET_WIDTH); }

    // resetttt, clear every bucket.
    void clear()
    {
        for (auto& b : buckets)
        {
            b.clear();           
        }
        lowest = 0;
    }

    // add node into the bucket
    void push(Node* n)
    {
        const size_t idx = bucket_of(n->finalCost);
        if (idx >= buckets.size())
        {
            buckets.resize(idx + 1);
        }
        
        buckets[idx].push_back(n);
        
        // found cheaper node, update it 
        if (idx < lowest)
        {
            lowest = idx;              
        }
    }

    // just drop a fresh copy in the lower bucket
    void update(Node* n) { push(n); }

    // Find cheapest node from the top(cheapest) bucket
    Node* pop_cheapest()
    {
        for (;;)
        {
            // climb to the cheapest bucket
            while (lowest < buckets.size() && buckets[lowest].empty())
            {
                ++lowest;
            }

            if (lowest >= buckets.size())
            {
                return nullptr;   
            }

            // loop til we the cheapest node in this bucketttt
            std::vector<Node*>& b = buckets[lowest];
            size_t best = 0;
            for (size_t i = 1; i < b.size(); ++i)
            {
                if (b[i]->finalCost < b[best]->finalCost)
                {
                    best = i;
                }
            }

            // swap & pop the winner out of the bucket
            Node* n = b[best];
            b[best] = b.back();    
            b.pop_back();

            // if copy of node was previously in this bucket but not anymore or if its in the close list alr
            if (n->onList == OnList::Closed || bucket_of(n->finalCost) != lowest)
            {
                continue;
            }

            return n;
        }
    }
};

class AStarPather
{
public:
    /* 
        The class should be default constructible, so you might need to define a constructor.
        If needed, you can modify the framework where the class is constructed in the
        initialize functions of ProjectTwo and ProjectThree.
    */

    /* ************************************************** */
    // DO NOT MODIFY THESE SIGNATURES
    bool initialize();
    void shutdown();
    PathResult compute_path(PathRequest &request);
    /* ************************************************** */

    /*
        You should create whatever functions, variables, or classes you need.
        It doesn't all need to be in this header and cpp, structure it whatever way
        makes sense to you.
    */

private:
    // 2D grid but make it in a 1D array. 
    static constexpr int MAX_DIM = 800;              // Pre-allocate all nodes (800x800 is the biggest map)
    static constexpr float SQRT2 = 1.41421356f;      // precompute sqrt2
    static constexpr unsigned char EDGE_NONE = 255;  // Goal Bounding
    static constexpr float FW_INF = 1e15f;              
    
    float heuristic(const GridPos& a, const GridPos& b, Heuristic type) const; // the five kind of algo

    // Rubberbanding
    bool is_box_clear(const GridPos& a, const GridPos& b) const;  // is the rectangle a..b wall-free?
    void rubber_band(WaypointList& path) const;                   // delete redundant middle waypoints

    // Spline via Catmull-Rom/Smoothing?
    void add_points_back(WaypointList& path) const;  // Add points back in (when > 1.5 grid squares)
    void smooth(WaypointList& path) const;           // insert 3 Catmull-Rom points between every points after doing rubberbanding. Slide 83 - 94 ish

    Node grid[MAX_DIM * MAX_DIM];          // 1D array :3
    OpenList openList;                     // search frontier

    // faster way, dont need clear all, just update node to unexplored if we are visiting it in a new search
    unsigned int currentIteration = 0;    // Just a counter for visit cfunction 

    // grab a node, but if it's a leftover from an older search, wipe it fresh first
    Node& visit(int row, int col)
    {
        // get current node
        Node& n = get_node(row, col);   

        // check if this node has been found this search
        if (n.iteration != currentIteration)     
        {
            n.iteration = currentIteration;      // stamped that it was found on this search
            n.onList    = OnList::None;          // treat it as unexplored
        }
        return n;
    }
    Node& visit(const GridPos& gp) { return visit(gp.row, gp.col); } // Function to grab the 2D pos 

    // slow way
    Node& get_node(int row, int col)   { return grid[row * mapWidth + col]; } // Function to make the 1D array
    Node& get_node(const GridPos& gp)  { return get_node(gp.row, gp.col); }   // Function to grab the 2D pos 
    int  mapWidth  = 0;                    
    int  mapHeight = 0;                   

    void on_map_change();

    // Goal Bounding: each node store 8 axis-aligned boxes 
    struct Bounds { short minRow, minCol, maxRow, maxCol; };   // empty/unused box = inverted range (min > max)
    std::vector<Bounds> goalBounds;                            // size mapWidth * mapHeight * 8
    bool goalBoundsReady = false;                              // built once per map and reset on map change
    void compute_goal_bounds();                                // Dijkstra used here boooo

    // Floyd-Warshall: precompute the best route between EVERY pair of tiles
    std::vector<float> fwDist;                                               
    std::vector<unsigned char> fwNext;                                       
    bool fwReady = false;                                                    // built lazily on first Floyd-Warshall request but reset on map change
    void compute_floyd_warshall();                                           // build the dist + nextHop matrices via 3 loops
    PathResult build_fw_path(PathRequest& request, const GridPos& goalPos);  // walk nextHop start->goal
};