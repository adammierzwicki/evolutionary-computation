# Hybrid Evolutionary Algorithms
Adam Mierzwicki 160318, Marcin Perek 160298
## Table of contents
1. Problem description
2. Pseudocode 
3. Results
4. Trajectories of a single run
5. Best solutions
6. Best solutions - node indices
7. Information whether the best solutions have been checked with the solution checker.
8. (Link to) the source code
9. Conclusions

## 1. Problem description
We are given three columns of integers with a row for each node. The first two columns contain x and y coordinates of the node positions in a plane. The third column contains node costs. The goal is to select exactly 50% of the nodes (if the number of nodes is odd we round the number of nodes to be selected up) and form a Hamiltonian cycle (closed path) through this set of nodes such that the sum of the total length of the path plus the total cost of the selected nodes is minimized. The distances between nodes are calculated as Euclidean distances rounded mathematically to integer values. 

We perform 5 experiments on a hybrid evolutionary algorithm (HEA), testing 2 recombination operators, the need for local search after recombination and an additional diversification mechanism (population restart).

### Algorithm parameters
- elite population of 20 solutions,
- steady state algorithm - in each iteration a single offspring is created and it can replace one solution in the population,
- parents are selected from the population with uniform probability (two different solutions),
- the offspring replaces the worst solution in the population only if it is better than it and there is no solution with the same objective function value in the population (no copies of the same solution),
- the initial population consists of random solutions improved with the steepest local search with move evaluations from previous iterations (list of moves); solutions with an objective value already present in the population are discarded,
- the same local search is optionally applied to each offspring,
- the stopping condition is the same as in ILS/LNS - the average running time of MSLS (840 ms), each variant was run 20 times.

<div style="page-break-after: always;"></div>

### Recombination operators
- **Operator 1 (common subpaths)** - we locate all nodes and edges common to both parents. Going along the first parent we cut it into maximal subpaths built from common edges, every common node that is not part of a common edge forms a single-node subpath. The traversal starts at a node that does not begin with a common edge, so no subpath is split into two parts. Then random nodes not used so far are added as additional single-node subpaths until the offspring has 50% of the nodes. Finally, all subpaths are shuffled and connected in random order, each subpath is reversed with probability 50% (random choice of the connected end).
- **Operator 2 (remove and repair)** - the first parent is the starting solution. We remove from it all nodes that are not present in the second parent and repair the solution with the same heuristic as in LNS - greedy cycle weighted 2-regret (weights 0.5/0.5). Unlike operator 1, this operator preserves the order and traversal direction of the first parent.

### Tested variants
- operator 1 with LS,
- operator 2 with LS,
- operator 2 without LS (LS is still used for the initial population),
- operator 2 with LS + restart,
- operator 2 without LS + restart.

### Diversification - population restart
The variants of operator 2 without restart converged prematurely - the last accepted offspring was on average created in the first 500-700 iterations, and after that no new offspring was good enough and different enough to enter the population (see the number of iterations table). To keep the search going we added a restart mechanism: if no offspring has been accepted for 300 consecutive iterations, the population is reduced to its best solution and filled up again with new random solutions improved by local search, in the same way as the initial population.

<div style="page-break-after: always;"></div>

## 2. Pseudocode

### Hybrid evolutionary algorithm
```
population = fill_population([])
iterations = 0
last_accept = 0

while running_time < average_time_of_one_msls_run  // 840ms
    choose two different parents p1, p2 from population uniformly at random
    if operator 1
        child = recombine_common_subpaths(p1, p2)
    else
        child = recombine_remove_and_repair(p1, p2)
    if use_ls
        child = steepest_ls_with_prev_deltas(child)

    worst = solution with the highest cost in population
    if cost(child) < cost(worst) and no solution in population has cost equal to cost(child)
        replace worst with child
        last_accept = iterations
    iterations += 1

    if use_restart and iterations - last_accept >= 300
        population = fill_population([best solution in population])
        last_accept = iterations

return best solution in population
```

### Fill population
```
while len(population) < 20
    solution = steepest_ls_with_prev_deltas(random_solution())
    if no solution in population has cost equal to cost(solution)
        add solution to population
return population
```

<div style="page-break-after: always;"></div>

### Operator 1: common subpaths
```
target_size = len(p1)
common_edge(a, b) = a and b are in p2 and they are neighbours in p2

start = position in p1 such that the edge (p1[start-1], p1[start]) is not a common edge
if no such position
    return p1  // parents are the same cycle

subpaths = []
for k in 0 .. len(p1) - 1
    v = p1[start + k], prev = p1[start + k - 1]
    if v is not in p2
        continue
    if k > 0 and common_edge(prev, v)
        append v to the last subpath
    else
        start a new subpath [v]

free_nodes = shuffled nodes not used in subpaths
while number of nodes in subpaths < target_size
    add next free node as a single-node subpath

shuffle subpaths
child = []
for subpath in subpaths
    reverse subpath with probability 0.5
    append subpath to child
return child
```

### Operator 2: remove and repair
```
child = nodes of p1 that are also in p2, in the order of p1
return greedy_cycle_weighted_2_regret_repair(child, len(p1))
```

<div style="page-break-after: always;"></div>

### Repair: greedy cycle weighted 2-regret
```
remaining nodes = all nodes not in the partial solution

repeat
    for node in remaining nodes
        initialize best cost and second best cost to infinity
        for position in insert positions in solution
            distance = distance from node before position to node + distance from node to node after position
                       - distance from node before position to node after position
            total cost = distance + node cost
            record and update best cost, second best cost and best position for this node
        regret = second best cost - best cost
        score = w_regret * regret - w_obj * best cost
    choose node with the highest score
    insert chosen node into its best position in solution
    delete chosen node from remaining nodes
until solution contains target_size nodes
```

<div style="page-break-after: always;"></div>

## 3. Results

### Comparison with the best earlier methods
<table>
    <thead>
        <tr>
            <th style="text-align:center">Method</th>
            <th style="text-align:center">Instance A</th>
            <th style="text-align:center">Instance B</th>
        </tr>
    </thead>
    <tbody>
        <tr>
            <th>Greedy cycle weighted 2-regret</th>
            <td>73349.6 (72011 - 75532)</td>
            <td>57751.4 (52906 - 63326)</td>
        </tr>
        <tr>
            <th>Steepest LS with previous deltas, random start</th>
            <td>76082.7 (73618 - 79726)</td>
            <td>52570.2 (49632 - 55701)</td>
        </tr>
        <tr>
            <th>MSLS</th>
            <td>73569.1 (73187 - 74095)</td>
            <td>50207.2 (49651 - 50547)</td>
        </tr>
        <tr>
            <th>ILS</th>
            <td>71683.4 (71497 - 72033)</td>
            <td><b>48455.1</b> (<b>48157</b> - 49195)</td>
        </tr>
        <tr>
            <th>LNS, multiple subpaths, with LS</th>
            <td>71755.6 (71649 - 72357)</td>
            <td>48889.6 (48253 - 49995)</td>
        </tr>
        <tr>
            <th>LNS, multiple subpaths, w/o LS</th>
            <td>71790.8 (71683 - 71950)</td>
            <td>49016.6 (48412 - 50230)</td>
        </tr>
        <tr>
            <th>HEA, operator 1, with LS</th>
            <td><b>71592.0</b> (<b>71484</b> - <b>71739</b>)</td>
            <td>48623.3 (48339 - <b>48902</b>)</td>
        </tr>
        <tr>
            <th>HEA, operator 2, with LS</th>
            <td>72639.0 (72245 - 73061)</td>
            <td>49063.3 (48482 - 49631)</td>
        </tr>
        <tr>
            <th>HEA, operator 2, w/o LS</th>
            <td>72724.6 (71964 - 73266)</td>
            <td>49499.8 (48979 - 49929)</td>
        </tr>
        <tr>
            <th>HEA, operator 2, with LS + restart</th>
            <td>72320.1 (71812 - 72632)</td>
            <td>48648.1 (48361 - 48928)</td>
        </tr>
        <tr>
            <th>HEA, operator 2, w/o LS + restart</th>
            <td>72437.1 (71894 - 72715)</td>
            <td>49006.4 (48426 - 49453)</td>
        </tr>
    </tbody>
</table>

<div style="page-break-after: always;"></div>

### Running time comparison [ms]
<table>
    <thead>
        <tr>
            <th style="text-align:center">Method</th>
            <th style="text-align:center">Instance A (avg)</th>
            <th style="text-align:center">Instance B (avg)</th>
        </tr>
    </thead>
    <tbody>
        <tr>
            <th>Steepest LS with previous deltas, random start</th>
            <td>2.30</td>
            <td>2.47</td>
        </tr>
        <tr>
            <th>MSLS</th>
            <td>831.52</td>
            <td>812.60</td>
        </tr>
        <tr>
            <th>ILS</th>
            <td>840.19</td>
            <td>840.19</td>
        </tr>
        <tr>
            <th>LNS, multiple subpaths, with LS</th>
            <td>840.496</td>
            <td>840.408</td>
        </tr>
        <tr>
            <th>LNS, multiple subpaths, w/o LS</th>
            <td>840.26</td>
            <td>840.285</td>
        </tr>
        <tr>
            <th>HEA, operator 1, with LS</th>
            <td>840.247</td>
            <td>840.358</td>
        </tr>
        <tr>
            <th>HEA, operator 2, with LS</th>
            <td>840.142</td>
            <td>840.154</td>
        </tr>
        <tr>
            <th>HEA, operator 2, w/o LS</th>
            <td>840.073</td>
            <td>840.108</td>
        </tr>
        <tr>
            <th>HEA, operator 2, with LS + restart</th>
            <td>845.763</td>
            <td>842.441</td>
        </tr>
        <tr>
            <th>HEA, operator 2, w/o LS + restart</th>
            <td>848.373</td>
            <td>847.154</td>
        </tr>
    </tbody>
</table>

### Number of iterations
Average values over 20 runs. "Last accept" is the iteration in which an offspring entered the population for the last time.
<table>
    <thead>
        <tr>
            <th rowspan="2" style="text-align:center">Method</th>
            <th colspan="3" style="text-align:center">Instance A</th>
            <th colspan="3" style="text-align:center">Instance B</th>
        </tr>
        <tr>
            <th style="text-align:center">iterations</th>
            <th style="text-align:center">last accept</th>
            <th style="text-align:center">restarts</th>
            <th style="text-align:center">iterations</th>
            <th style="text-align:center">last accept</th>
            <th style="text-align:center">restarts</th>
        </tr>
    </thead>
    <tbody>
        <tr>
            <th>HEA, operator 1, with LS</th>
            <td>1360.45</td><td>1321.15</td><td>0</td>
            <td>1020.6</td><td>1014.45</td><td>0</td>
        </tr>
        <tr>
            <th>HEA, operator 2, with LS</th>
            <td>3957</td><td>564.35</td><td>0</td>
            <td>3081.75</td><td>667.05</td><td>0</td>
        </tr>
        <tr>
            <th>HEA, operator 2, w/o LS</th>
            <td>7891.7</td><td>486.1</td><td>0</td>
            <td>7100.4</td><td>678.85</td><td>0</td>
        </tr>
        <tr>
            <th>HEA, operator 2, with LS + restart</th>
            <td>2877.8</td><td>2817.05</td><td>3.65</td>
            <td>2433.45</td><td>2311.55</td><td>2.85</td>
        </tr>
        <tr>
            <th>HEA, operator 2, w/o LS + restart</th>
            <td>4465.95</td><td>4440.2</td><td>6.45</td>
            <td>3936.2</td><td>3893.8</td><td>5.4</td>
        </tr>
    </tbody>
</table>

<div style="page-break-after: always;"></div>

### Comparison of all methods
<table>
    <thead>
        <tr>
            <th style="text-align:center">Method</th>
            <th style="text-align:center">Instance A</th>
            <th style="text-align:center">Instance B</th>
        </tr>
    </thead>
    <tbody>
        <tr>
            <th>Random</th>
            <td>261052.4 (236589 - 292354)</td>
            <td>206729.0 (182493 - 234208)</td>
        </tr>
        <tr>
            <th>NN</th>
            <td>87476.6 (84362 - 90075)</td>
            <td>59397.3 (56007 - 63166)</td>
        </tr>
        <tr>
            <th>NN (any position)</th>
            <td>74306.5 (72328 - 77022)</td>
            <td>59476.2 (52915 - 66164)</td>
        </tr>
        <tr>
            <th>Greedy cycle</th>
            <td>73758.4 (72590 - 75345)</td>
            <td>59832.5 (53016 - 63736)</td>
        </tr>
        <tr>
            <th>NN (any position) 2-regret</th>
            <td>121360.0 (110950 - 135771)</td>
            <td>73649.8 (68761 - 79756)</td>
        </tr>
        <tr>
            <th>Greedy cycle 2-regret</th>
            <td>120368.0 (110303 - 128089)</td>
            <td>72368.0 (67078 - 76382)</td>
        </tr>
        <tr>
            <th>NN (any position) weighted 2-regret</th>
            <td>75561.2 (72419 - 78504)</td>
            <td>55698.3 (50485 - 61406)</td>
        </tr>
        <tr>
            <th>Greedy cycle weighted 2-regret</th>
            <td>73349.6 (72011 - 75532)</td>
            <td>57751.4 (52906 - 63326)</td>
        </tr>
        <tr>
            <th>Steepest LS, nodes, random start</th>
            <td>90206.2 (82646 - 99841)</td>
            <td>66119.5 (59051 - 73991)</td>
        </tr>
        <tr>
            <th>Steepest LS, nodes, greedy start</th>
            <td>73017.8 (71955 - 74682)</td>
            <td>54292.1 (49978 - 61265)</td>
        </tr>
        <tr>
            <th>Steepest LS, edges, random start</th>
            <td>76116.6 (73687 - 80203)</td>
            <td>52428.8 (50436 - 55344)</td>
        </tr>
        <tr>
            <th>Steepest LS, edges, greedy start</th>
            <td>72996.7 (71955 - 74682)</td>
            <td>53091.5 (49346 - 60354)</td>
        </tr>
        <tr>
            <th>Greedy LS, nodes, random start</th>
            <td>87950.4 (81247 - 95195)</td>
            <td>63794.9 (57198 - 71026)</td>
        </tr>
        <tr>
            <th>Greedy LS, nodes, greedy start</th>
            <td>73016.5 (71955 - 74682)</td>
            <td>54265.4 (49978 - 61265)</td>
        </tr>
        <tr>
            <th>Greedy LS, edges, random start</th>
            <td>76177.0 (74163 - 79378)</td>
            <td>52844.8 (50612 - 56161)</td>
        </tr>
        <tr>
            <th>Greedy LS, edges, greedy start</th>
            <td>72978.5 (71955 - 74664)</td>
            <td>53223.3 (49661 - 60506)</td>
        </tr> 
        <tr>
            <th>Steepest LS with candidate edges</th>
            <td>80135.4 (76405 - 87003)</td>
            <td>52554.9 (49573 - 56602)</td>
        </tr>
        <tr>
            <th>Steepest LS with previous deltas</th>
            <td>76082.7 (73618 - 79726)</td>
            <td>52570.2 (49632 - 55701)</td>
        </tr>
        <tr>
            <th>MSLS</th>
            <td>73569.1 (73187 - 74095)</td>
            <td>50207.2 (49651 - 50547)</td>
        </tr>
        <tr>
            <th>ILS</th>
            <td>71683.4 (71497 - 72033)</td>
            <td><b>48455.1</b> (<b>48157</b> - 49195)</td>
        </tr>
        <tr>
            <th>LNS, random nodes, with LS</th>
            <td>72182.9 (71641 - 73582)</td>
            <td>49153.3 (48260 - 50085)</td>
        </tr>
        <tr>
            <th>LNS, random nodes, w/o LS</th>
            <td>72381.3 (71790 - 73169)</td>
            <td>49117.6 (48311 - 50025)</td>
        </tr>
        <tr>
            <th>LNS, single subpath, with LS</th>
            <td>72224.9 (71835 - 72950)</td>
            <td>49455.5 (48304 - 51067)</td>
        </tr>
        <tr>
            <th>LNS, single subpath, w/o LS</th>
            <td>72310.1 (71870 - 73245)</td>
            <td>49695.9 (48972 - 50721)</td>
        </tr>
        <tr>
            <th>LNS, multiple subpaths, with LS</th>
            <td>71755.6 (71649 - 72357)</td>
            <td>48889.6 (48253 - 49995)</td>
        </tr>
        <tr>
            <th>LNS, multiple subpaths, w/o LS</th>
            <td>71790.8 (71683 - 71950)</td>
            <td>49016.6 (48412 - 50230)</td>
        </tr>
        <tr>
            <th>LNS, weighted nodes, with LS</th>
            <td>72413.8 (71760 - 73163)</td>
            <td>49028.4 (48214 - 49713)</td>
        </tr>
        <tr>
            <th>LNS, weighted nodes, w/o LS</th>
            <td>72494.9 (71802 - 73232)</td>
            <td>49469.3 (48790 - 50169)</td>
        </tr>
        <tr>
            <th>HEA, operator 1, with LS</th>
            <td><b>71592.0</b> (<b>71484</b> - <b>71739</b>)</td>
            <td>48623.3 (48339 - <b>48902</b>)</td>
        </tr>
        <tr>
            <th>HEA, operator 2, with LS</th>
            <td>72639.0 (72245 - 73061)</td>
            <td>49063.3 (48482 - 49631)</td>
        </tr>
        <tr>
            <th>HEA, operator 2, w/o LS</th>
            <td>72724.6 (71964 - 73266)</td>
            <td>49499.8 (48979 - 49929)</td>
        </tr>
        <tr>
            <th>HEA, operator 2, with LS + restart</th>
            <td>72320.1 (71812 - 72632)</td>
            <td>48648.1 (48361 - 48928)</td>
        </tr>
        <tr>
            <th>HEA, operator 2, w/o LS + restart</th>
            <td>72437.1 (71894 - 72715)</td>
            <td>49006.4 (48426 - 49453)</td>
        </tr>
    </tbody>
</table>

<div style="page-break-after: always;"></div>

### Running time [ms] of all methods
<table>
    <thead>
        <tr>
            <th rowspan="2" style="text-align:center">Method</th>
            <th colspan="2" style="text-align:center">Instance</th>
        </tr>
        <tr>
            <th style="text-align:center">A (avg)</th>
            <th style="text-align:center">B (avg)</th>
        </tr>
    </thead>
    <tbody>
        <tr>
            <th>Steepest LS, nodes, random start</th>
            <td>17.79</td>
            <td>17.33</td>
        </tr>
        <tr>
            <th>Steepest LS, nodes, greedy start</th>
            <td>0.64</td>
            <td>1.36</td>
        </tr>
        <tr>
            <th>Steepest LS, edges, random start</th>
            <td>13.90</td>
            <td>13.91</td>
        </tr>
        <tr>
            <th>Steepest LS, edges, greedy start</th>
            <td><b>0.46</b></td>
            <td>1.66</td>
        </tr>
        <tr>
            <th>Greedy LS, nodes, random start</th>
            <td>2.44</td>
            <td>2.36</td>
        </tr>
        <tr>
            <th>Greedy LS, nodes, greedy start</th>
            <td>0.81</td>
            <td><b>1.12</b></td>
        </tr>
        <tr>
            <th>Greedy LS, edges, random start</th>
            <td>1.79</td>
            <td>1.78</td>
        </tr>
        <tr>
            <th>Greedy LS, edges, greedy start</th>
            <td>0.81</td>
            <td>1.22</td>
        </tr>
        <tr>
            <th>Steepest LS with candidate edges</th>
            <td>2.50</td>
            <td>2.61</td>
        </tr>
        <tr>
            <th>Steepest LS with previous deltas</th>
            <td>2.30</td>
            <td>2.47</td>
        </tr>
        <tr>
            <th>MSLS</th>
            <td>831.52</td>
            <td>812.60</td>
        </tr>
        <tr>
            <th>ILS</th>
            <td>840.19</td>
            <td>840.19</td>
        </tr>
        <tr>
            <th>LNS, random nodes, with LS</th>
            <td>840.362</td>
            <td>840.307</td>
        </tr>
        <tr>
            <th>LNS, random nodes, w/o LS</th>
            <td>840.34</td>
            <td>840.359</td>
        </tr>
        <tr>
            <th>LNS, single subpath, with LS</th>
            <td>840.462</td>
            <td>840.434</td>
        </tr>
        <tr>
            <th>LNS, single subpath, w/o LS</th>
            <td>840.332</td>
            <td>840.348</td>
        </tr>
        <tr>
            <th>LNS, multiple subpaths, with LS</th>
            <td>840.496</td>
            <td>840.408</td>
        </tr>
        <tr>
            <th>LNS, multiple subpaths, w/o LS</th>
            <td>840.26</td>
            <td>840.285</td>
        </tr>
        <tr>
            <th>LNS, weighted nodes, with LS</th>
            <td>840.263</td>
            <td>840.331</td>
        </tr>
        <tr>
            <th>LNS, weighted nodes, w/o LS</th>
            <td>840.311</td>
            <td>840.331</td>
        </tr>
        <tr>
            <th>HEA, operator 1, with LS</th>
            <td>840.247</td>
            <td>840.358</td>
        </tr>
        <tr>
            <th>HEA, operator 2, with LS</th>
            <td>840.142</td>
            <td>840.154</td>
        </tr>
        <tr>
            <th>HEA, operator 2, w/o LS</th>
            <td>840.073</td>
            <td>840.108</td>
        </tr>
        <tr>
            <th>HEA, operator 2, with LS + restart</th>
            <td>845.763</td>
            <td>842.441</td>
        </tr>
        <tr>
            <th>HEA, operator 2, w/o LS + restart</th>
            <td>848.373</td>
            <td>847.154</td>
        </tr>
    </tbody>
</table>


<div style="page-break-after: always;"></div>

## 4. Trajectories of a single run
\* algorithm was run for longer than in the previous experiments to match the number of iterations on slower PC

### Convergence and diversity of the population - instance A
<img src="img/trajectories/6_summary_A.png" width="700">

### Convergence and diversity of the population - instance B
<img src="img/trajectories/6_summary_B.png" width="700">

<div style="page-break-after: always;"></div>

### Offspring of every iteration - instance A
<img src="img/trajectories/2_offspring_A.png" width="650">

<div style="page-break-after: always;"></div>

### Offspring of every iteration - instance B
<img src="img/trajectories/2_offspring_B.png" width="650">

<div style="page-break-after: always;"></div>

### Population on the plane- instance A 
<img src="img/trajectories/7_population_map_A.gif" width="800">

### Population on the plane- instance B
<img src="img/trajectories/7_population_map_B.gif" width="800">


<div style="page-break-after: always;"></div>

## 5. Best solutions
### Instance A
<table>
    <tr>
        <td align="center">Operator 1, with LS (cost 71484)<br><img src="img/Instance_A_HEA_operator_1_with_LS.png" width="400"></td>
        <td align="center">Operator 2, with LS (cost 72245)<br><img src="img/Instance_A_HEA_operator_2_with_LS.png" width="400"></td>
    </tr>
    <tr>
        <td align="center">Operator 2, w/o LS (cost 71964)<br><img src="img/Instance_A_HEA_operator_2_w_o_LS.png" width="400"></td>
        <td align="center">Operator 2, with LS + restart (cost 71812)<br><img src="img/Instance_A_HEA_operator_2_with_LS_restart.png" width="400"></td>
    </tr>
    <tr>
        <td align="center">Operator 2, w/o LS + restart (cost 71894)<br><img src="img/Instance_A_HEA_operator_2_w_o_LS_restart.png" width="400"></td>
        <td></td>
    </tr>
</table>

<div style="page-break-after: always;"></div>

### Instance B
<table>
    <tr>
        <td align="center">Operator 1, with LS (cost 48339)<br><img src="img/Instance_B_HEA_operator_1_with_LS.png" width="400"></td>
        <td align="center">Operator 2, with LS (cost 48482)<br><img src="img/Instance_B_HEA_operator_2_with_LS.png" width="400"></td>
    </tr>
    <tr>
        <td align="center">Operator 2, w/o LS (cost 48979)<br><img src="img/Instance_B_HEA_operator_2_w_o_LS.png" width="400"></td>
        <td align="center">Operator 2, with LS + restart (cost 48361)<br><img src="img/Instance_B_HEA_operator_2_with_LS_restart.png" width="400"></td>
    </tr>
    <tr>
        <td align="center">Operator 2, w/o LS + restart (cost 48426)<br><img src="img/Instance_B_HEA_operator_2_w_o_LS_restart.png" width="400"></td>
        <td></td>
    </tr>
</table>

<div style="page-break-after: always;"></div>

## 6. Best solutions - node indices
### Instance A
HEA, operator 1, with LS (cost 71484)

`[104, 171, 2, 189, 187, 30, 141, 87, 102, 185, 45, 73, 135, 114, 181, 192, 158, 58, 84, 134, 72, 176, 150, 106, 113, 89, 42, 151, 182, 57, 64, 107, 88, 78, 193, 153, 170, 146, 159, 130, 47, 147, 101, 29, 178, 184, 136, 186, 164, 1, 169, 3, 50, 93, 85, 174, 8, 54, 9, 33, 131, 36, 177, 52, 179, 53, 140, 144, 67, 16, 51, 35, 156, 28, 180, 132, 76, 4, 71, 157, 91, 80, 48, 31, 60, 116, 149, 63, 168, 49, 108, 152, 100, 123, 83, 160, 97, 127, 69, 129]`

HEA, operator 2, with LS (cost 72245)

`[8, 174, 85, 93, 50, 3, 169, 1, 164, 186, 136, 184, 178, 29, 101, 147, 47, 130, 159, 146, 170, 153, 193, 78, 88, 107, 64, 57, 182, 138, 151, 42, 89, 106, 150, 176, 72, 134, 84, 58, 158, 192, 181, 114, 135, 73, 140, 45, 87, 141, 30, 187, 189, 2, 171, 92, 69, 127, 97, 168, 63, 149, 116, 60, 31, 48, 91, 80, 108, 49, 152, 123, 90, 132, 76, 4, 71, 157, 115, 112, 139, 51, 16, 35, 156, 180, 28, 102, 185, 67, 144, 53, 179, 52, 177, 36, 131, 33, 9, 54]`

HEA, operator 2, w/o LS (cost 71964)

`[139, 112, 4, 76, 132, 71, 157, 91, 80, 48, 31, 60, 116, 149, 63, 168, 49, 108, 152, 100, 123, 83, 160, 97, 127, 69, 92, 171, 2, 189, 187, 30, 141, 180, 28, 87, 45, 73, 135, 114, 181, 192, 158, 58, 84, 134, 72, 176, 174, 150, 106, 89, 42, 151, 138, 182, 57, 64, 107, 88, 78, 193, 153, 170, 146, 159, 130, 47, 147, 101, 29, 178, 184, 136, 186, 164, 1, 169, 3, 50, 93, 85, 142, 8, 54, 9, 33, 131, 36, 177, 52, 179, 53, 140, 144, 67, 185, 35, 16, 51]`

HEA, operator 2, with LS + restart (cost 71812)

`[92, 171, 2, 189, 187, 30, 141, 87, 45, 73, 135, 114, 181, 58, 84, 134, 158, 192, 111, 182, 57, 64, 107, 88, 78, 193, 153, 170, 146, 159, 130, 47, 37, 147, 101, 29, 178, 184, 136, 186, 164, 142, 85, 1, 169, 3, 50, 93, 106, 89, 42, 151, 150, 176, 174, 8, 54, 9, 33, 131, 36, 177, 52, 179, 53, 140, 144, 67, 16, 51, 35, 185, 102, 28, 180, 132, 76, 4, 71, 157, 91, 80, 48, 31, 60, 116, 149, 63, 168, 11, 49, 108, 152, 100, 123, 83, 160, 97, 127, 69]`

HEA, operator 2, w/o LS + restart (cost 71894)

`[168, 97, 127, 69, 92, 171, 2, 189, 187, 30, 141, 87, 45, 73, 135, 114, 181, 192, 158, 58, 84, 134, 72, 176, 174, 85, 1, 3, 50, 93, 113, 89, 42, 106, 150, 151, 138, 182, 57, 64, 107, 88, 78, 193, 153, 170, 146, 159, 130, 47, 147, 101, 29, 178, 184, 136, 186, 164, 8, 9, 54, 33, 131, 36, 177, 52, 179, 53, 140, 144, 67, 16, 51, 156, 35, 185, 102, 28, 180, 90, 160, 123, 100, 132, 76, 4, 71, 157, 91, 80, 48, 31, 60, 108, 152, 49, 11, 63, 149, 116]`

<div style="page-break-after: always;"></div>

### Instance B
HEA, operator 1, with LS (cost 48339)

`[42, 147, 116, 37, 146, 149, 28, 145, 158, 177, 125, 170, 115, 180, 6, 29, 132, 197, 36, 175, 134, 45, 157, 60, 40, 71, 155, 97, 154, 140, 47, 38, 21, 30, 183, 69, 160, 172, 136, 133, 120, 8, 117, 72, 46, 86, 184, 3, 151, 27, 66, 67, 24, 34, 152, 181, 167, 73, 59, 85, 51, 82, 87, 179, 88, 99, 171, 74, 20, 2, 14, 153, 182, 52, 80, 127, 129, 90, 10, 114, 196, 61, 105, 94, 81, 190, 70, 187, 54, 192, 162, 76, 185, 57, 89, 156, 48, 96, 198, 121]`

HEA, operator 2, with LS (cost 48482)

`[90, 129, 80, 127, 10, 114, 196, 61, 105, 94, 81, 190, 70, 187, 54, 192, 162, 76, 185, 57, 89, 156, 48, 96, 198, 121, 42, 147, 116, 37, 146, 13, 149, 28, 145, 158, 26, 125, 177, 170, 115, 180, 6, 29, 132, 197, 36, 62, 175, 134, 45, 157, 60, 71, 40, 64, 47, 140, 154, 38, 21, 30, 183, 189, 69, 160, 172, 136, 133, 120, 8, 117, 72, 46, 184, 3, 151, 98, 34, 24, 67, 152, 181, 167, 73, 59, 85, 51, 82, 87, 179, 88, 99, 171, 17, 74, 20, 2, 14, 153]`

HEA, operator 2, w/o LS (cost 48979)

`[104, 76, 185, 57, 89, 156, 48, 96, 198, 121, 50, 147, 116, 37, 146, 13, 149, 28, 145, 158, 125, 177, 19, 178, 132, 29, 6, 197, 36, 62, 175, 134, 45, 157, 60, 40, 71, 155, 115, 170, 97, 154, 140, 47, 38, 21, 30, 183, 168, 69, 160, 172, 136, 133, 120, 117, 72, 46, 184, 3, 151, 98, 34, 24, 67, 152, 181, 167, 73, 59, 85, 51, 82, 87, 179, 88, 99, 171, 17, 74, 20, 2, 14, 153, 90, 129, 127, 80, 192, 54, 78, 10, 114, 196, 61, 105, 94, 81, 70, 190]`

HEA, operator 2, with LS + restart (cost 48361)

`[187, 70, 190, 104, 76, 185, 57, 89, 156, 48, 96, 198, 121, 42, 147, 116, 37, 146, 13, 149, 28, 145, 65, 178, 103, 132, 29, 197, 6, 180, 115, 170, 125, 26, 154, 140, 97, 155, 71, 175, 134, 45, 157, 60, 40, 64, 47, 38, 21, 30, 183, 189, 69, 160, 172, 136, 133, 120, 72, 46, 184, 3, 151, 98, 167, 73, 59, 85, 51, 82, 87, 179, 181, 152, 34, 24, 67, 99, 171, 17, 74, 20, 2, 14, 153, 90, 129, 127, 80, 192, 162, 54, 78, 10, 114, 196, 61, 105, 94, 81]`

HEA, operator 2, w/o LS + restart (cost 48426)

`[10, 127, 80, 129, 90, 153, 2, 14, 20, 74, 17, 171, 99, 88, 179, 87, 82, 51, 85, 59, 73, 167, 181, 152, 34, 24, 67, 66, 27, 151, 184, 3, 46, 72, 120, 133, 136, 172, 160, 69, 168, 183, 30, 21, 38, 47, 140, 154, 97, 155, 71, 40, 60, 157, 45, 134, 175, 62, 36, 197, 132, 29, 6, 180, 115, 170, 125, 177, 158, 145, 28, 149, 13, 146, 37, 116, 147, 42, 121, 198, 96, 48, 156, 89, 57, 185, 76, 162, 192, 54, 187, 70, 190, 169, 81, 94, 105, 61, 196, 114]`

<div style="page-break-after: always;"></div>

## 7. Solution verification
All solutions have been verified with the solution checker and the experiment results match the results from the checker.

## 8. Source code
Source code is available on 
[Github](https://github.com/adammierzwicki/evolutionary-computation/tree/main/lab9).

## 9. Conclusions
The hybrid evolutionary algorithm with common subpaths recombination operator 1 and local search was the best of the tested variants on both instances. On instance A it found new best solution and was on average than previous best ILS. On instance B it loses with ILS but still gives comparable result. It also has the lowest worst solution of all methods, so its results are the most stable.

Remove and repair recombination operator without any diversification mechanism converged prematurely. The last offspring entered the population on average after only 500-700 iterations, and all later iterations introduced nothing new. It uses deterministic greedy heuristic to fill the solution and does not change the direction of subpaths, so it lacks exploration and quickly makes the population uniform.

Adding the population restart fixed the premature convergence. Offspring were then accepted until almost the end of the run, and the results of operator 2 improved significantly on both instances.

Local search after recombination improves the results on average in all operator 2 variants (with and without restart). Variants with LS performed approximately half of the number of iterations of variants without LS, which is caused by overhead of local search. Local search improves the result because offsprings are local optima, so they have a higher chance of entering the population.
