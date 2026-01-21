# Homework 2

> Local 127 points

## Task 1 (numarare)
> To solve this task i use a vector of n elements where I store number of paths from i to n. 
> I use dfs alghoritm (simulate stack to overcome stack overflow) to explore graph, if node is not expored 
> explore it, else add its value from vector to value at pos node in vector (for each node number of paths 
> to n is equal to sum of number of paths to n from it's childs). Explore a node only if exist a path in 
> second graph from node to child too.
> 
> Time complexity: O(n + m)  
> Space complexity: O(n)
>

## Task 2 (trenuri)
> To solve this task i use a unordered_map where max I store number of nodes from i to n. 
> I use dfs alghoritm to explore graph, if node is not expored explore it, else check if 
> max_paths[child] + 1 > max_path && max_paths[child] != 0, max nodes from this node will be 
> max_paths[child] + 1. Store this in max_path variable and at final add in map this value to key node.
> 
> Time complexity: O(n + m)  
> Space complexity: O(n)
>

## Task 3 (drumuri)
> To solve this task i use dijkstra alghoritm to get minimum cost from x and y to all nodes (save this in vectors). 
> And also to get minimum cost from each node to z (in reality from z to each node in reversed graph). 
> Then for each i from 1 to n, save minimum value of : x_cost[i] + y_cost[i] + z_cost[i], this will be minimal cost from x and y to z. 
> (to go from x and y to z we always can go from x and y to i on different paths and then from i to z on same path)
> 
> Time complexity: O(3 * m * logn + n) -> O(m * logn + n)  
> Space complexity: O(3 * n) -> O(n)
>

## Task 4 (scandal)
> To solve this task i created a directional graph, in this way:  
> If rule is 0 -> adj[-from] = to and adj[-to] = from  
> If rule is 1 -> adj[-from] = -to and adj[to] = from  
> If rule is 2 -> adj[-to] = -from and adj[from] = to  
> If rule is 3 -> adj[from] = -to and adj[to] = -from  
> PS: -val = val + graph.n (to be posible indexing)  
> Then i use kosaraju algorithm, first i use dfs on my grapf to create a stack with nodes, then I use this stack and dfs again on reversed 
> graph to get order for strongly connected components, after that i go throw this vector and set all things that are not checked 
> in pair to false. (Invites will be -values). Save and return this invites list.
>
> N = 2 * n (for my graph where I save val and -val (in reality val + graph.n))  
> Time complexity: 2 times dfs on my graph and one linear for: O(2 * (m + N) + N) -> O(n + m)  
> Space complexity: vectors for visited and stacks: O(6 * N) -> O(n)
>
