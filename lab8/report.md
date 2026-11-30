# Similarity correlation tests
Adam Mierzwicki 160318, Marcin Perek 160298
## Table of contents
1. Problem description
2. Pseudocode
3. Results
4. Information whether the best solutions have been checked with the solution checker
5. Source code
6. Conclusions

## 1. Problem description
We are given three columns of integers with a row for each node. The first two columns contain x and y coordinates of the node positions in a plane. The third column contains node costs. The goal is to select exactly 50% of the nodes (if the number of nodes is odd we round the number of nodes to be selected up) and form a Hamiltonian cycle (closed path) through this set of nodes such that the sum of the total length of the path plus the total cost of the selected nodes is minimized. The distances between nodes are calculated as Euclidean distances rounded mathematically to integer values. 

For both instance A and B we generate 1000 local optima using greedy local search with edge exchange and best result from iterated local search (ILS) using steepest local search with list of moves.

For each greedy solution we calculate:
- average similarity to all other local optima
- similarity to the best greedy solution
- similarity to the best ILS solution

Similarity is measured in 2 ways:
- common nodes - number of common selected nodes
- common edges - number of common edges, order of nodes does not matter because the problem is symmetric so e.g. edge (i, j) is the same as edge (j, i)

For each combination of instance, similarity and similarity measure we plot the 
relationship between solution cost and similarity. For each chart we calculate Pearson correlation coefficient (r).

<div style="page-break-after: always;"></div>

## 2. Pseudocode
```py
for instance in (A, B):
    for measure in (common_edges, common_nodes):
        # compute similarity matrix
        for i in range(1000):
            for j in range(1000):
                sim[i, j] = | intersection of set[i] and set[j] |

        # avg sim
        avg_sim = (row-wise sum of sim matrix - diagonal) / (1000 - 1)
        r = np.corrcoef(costs, avg_sim)

        # similarity to the best greedy solution
        cost_best = costs without the best solution
        sim_best = similarity of each solution to the best solution
        r_best = np.corrcoef(cost_best, sim_best)

        # similarity to the best ILS solution
        sim_ils = similarity of each solution to the best ILS solution
        r_ils = np.corrcoef(costs, sim_ils)
```


<div style="page-break-after: always;"></div>

## 3. Results

### Average similarity to all other local optima
<table>
    <tr>
        <th colspan="2" align="center">Common edges</th>
    </tr>
    <tr>
        <td align="center"><img src="img/A_avg_common_edges.png" width="800"></td>
        <td align="center"><img src="img/B_avg_common_edges.png" width="800"></td>
    </tr>
    <tr>
        <th colspan="2" align="center">Common nodes</th>
    </tr>
    <tr>
        <td align="center"><img src="img/A_avg_common_nodes.png" width="800"></td>
        <td align="center"><img src="img/B_avg_common_nodes.png" width="800"></td>
    </tr>
</table>


### Similarity to the best greedy solution
<table>
    <tr>
        <th colspan="2" align="center">Common edges</th>
    </tr>
    <tr>
        <td align="center"><img src="img/A_best_common_edges.png" width="800"></td>
        <td align="center"><img src="img/B_best_common_edges.png" width="800"></td>
    </tr>
    <tr>
        <th colspan="2" align="center">Common nodes</th>
    </tr>
    <tr>
        <td align="center"><img src="img/A_best_common_nodes.png" width="800"></td>
        <td align="center"><img src="img/B_best_common_nodes.png" width="800"></td>
    </tr>
</table>

### Similarity to the best ILS solution
<table>
    <tr>
        <th colspan="2" align="center">Common edges</th>
    </tr>
    <tr>
        <td align="center"><img src="img/A_ils_common_edges.png" width="800"></td>
        <td align="center"><img src="img/B_ils_common_edges.png" width="800"></td>
    </tr>
    <tr>
        <th colspan="2" align="center">Common nodes</th>
    </tr>
    <tr>
        <td align="center"><img src="img/A_ils_common_nodes.png" width="800"></td>
        <td align="center"><img src="img/B_ils_common_nodes.png" width="800"></td>
    </tr>
</table>


<div style="page-break-after: always;"></div>

## 5. Best solutions - node indices
### Instance A
Greedy best (cost 73771)<br>
`144, 53, 140, 73, 135, 45, 185, 35, 156, 16, 51, 4, 71, 157, 91, 76, 132, 90, 123, 83, 160, 152, 108, 80, 48, 31, 60, 49, 11, 149, 116, 63, 119, 168, 97, 127, 69, 171, 2, 187, 30, 141, 180, 28, 102, 87, 98, 25, 114, 181, 58, 84, 134, 72, 176, 174, 150, 106, 43, 113, 89, 42, 151, 138, 182, 57, 107, 88, 78, 153, 170, 146, 159, 130, 47, 147, 101, 178, 29, 163, 136, 186, 164, 85, 1, 169, 3, 50, 93, 8, 194, 54, 9, 33, 131, 36, 177, 179, 52, 67`

ILS (cost 71484)<br>
`35, 156, 51, 16, 67, 144, 140, 53, 179, 52, 177, 36, 131, 33, 9, 54, 8, 174, 85, 93, 50, 3, 169, 1, 164, 186, 136, 184, 178, 29, 101, 147, 47, 130, 159, 146, 170, 153, 193, 78, 88, 107, 64, 57, 182, 151, 42, 89, 113, 106, 150, 176, 72, 134, 84, 58, 158, 192, 181, 114, 135, 73, 45, 87, 141, 30, 187, 189, 2, 171, 104, 129, 69, 127, 97, 160, 83, 123, 100, 152, 108, 49, 168, 63, 149, 116, 60, 31, 48, 80, 91, 157, 71, 4, 76, 132, 180, 28, 102, 185`

### Instance B
Greedy best (cost 50058)<br>
`82, 87, 99, 171, 17, 74, 2, 14, 20, 153, 182, 52, 90, 129, 127, 80, 192, 54, 10, 148, 114, 196, 61, 105, 94, 81, 70, 190, 194, 104, 162, 76, 185, 57, 89, 156, 48, 96, 198, 121, 147, 116, 149, 28, 145, 158, 125, 170, 6, 29, 132, 175, 134, 45, 157, 60, 71, 155, 141, 40, 33, 64, 47, 140, 154, 38, 30, 130, 183, 21, 189, 69, 160, 172, 136, 133, 8, 117, 120, 72, 46, 3, 184, 122, 151, 98, 27, 11, 66, 67, 24, 34, 152, 181, 167, 73, 59, 85, 51, 179`

ILS (cost 48187)<br>
`184, 46, 72, 117, 8, 120, 133, 136, 172, 160, 69, 189, 183, 30, 21, 38, 47, 140, 154, 97, 155, 71, 40, 60, 157, 45, 134, 175, 36, 197, 132, 29, 6, 180, 115, 170, 125, 177, 158, 145, 28, 149, 13, 146, 37, 116, 147, 42, 121, 198, 96, 48, 89, 57, 185, 76, 104, 190, 70, 81, 94, 105, 61, 196, 114, 10, 78, 54, 162, 192, 80, 127, 129, 90, 153, 14, 2, 20, 74, 17, 171, 99, 88, 179, 87, 82, 51, 85, 59, 73, 167, 181, 152, 34, 24, 67, 66, 27, 151, 3`

<div style="page-break-after: always;"></div>


## 6. Solution verification
All solutions have been verified with the solution checker and the experiment results match the results from the checker.


## 7. Source code
Source code is available on 
[Github](https://github.com/adammierzwicki/evolutionary-computation/tree/main/lab8).


## 8. Conclusions
The plots show consistent relationship between solution cost and similarity in both instances confirmed by the Pearson correlation coefficients. The better the local optimum, the more similar it is to other good local optima. Best solutions share on average around 45% of edges and around 87% (instance A) or 85% (instance B) of nodes with other good local optima. This shows that high-quality solutions settle for very similar choice of nodes but they differ in the specific edges connecting them.

Same is visible in comparison to best greedy and best ILS solutions where more than 90% of nodes are shared but only around 55-60% of edges are shared.

The correlation for edges is higher than for nodes when comparing average similarity to all other solutions and opposite is true when comparing similarity to the best ILS solution. This shows that neither of the measures alone is better for assessing solution quality.

Highest correlation coefficient is observed for similarity to the best ILS solution, indicating that the best ILS solution is a good representative of high-quality solutions in terms of both nodes and edges.