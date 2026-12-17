#include "../common/helpers.h"
#include "../common/greedy_heuristics.h"
#include "../common/ls_prev_deltas.h"
#include <iostream>
#include <algorithm>
#include <numeric>
#include <random>
#include <chrono>

using namespace std;

enum class Recombination { CommonSubpaths, RemoveAndRepair };

static const int POP_SIZE = 20;
static const int NO_IMPROVEMENT_LIMIT = 300; // iterations without an accepted child
static const double W_REGRET = 0.5;
static const double W_OBJ = 0.5;

struct Individual
{
    vector<int> solution;
    int cost;
};

// greedy cycle weighted 2-regret starting from an incomplete cycle - same as in LNS lab
vector<int> tsp_cycle_weighted_regret_repair(const vector<Point> &points, const vector<vector<int>> &dist_matrix, vector<int> solution, int target_size, double w_regret, double w_obj)
{
    vector<bool> visited(points.size(), false);
    for (int v : solution)
        visited[v] = true;

    while ((int)solution.size() < target_size)
    {
        int max_idx = -1;
        double max_score = -DOUBLE_INFINITY;
        int max_insert_pos = -1;
        for (size_t i = 0; i < points.size(); ++i)
        {
            if (visited[i])
                continue;

            // best and second best insertion
            int best_val = INT_INFINITY;
            int second_val = INT_INFINITY;
            int best_insert_pos = 0;
            for (size_t insert_pos = 0; insert_pos < solution.size(); ++insert_pos)
            {
                int prev = solution[(insert_pos + solution.size() - 1) % solution.size()];
                int next = solution[insert_pos];
                int total = dist_matrix[prev][i] + dist_matrix[i][next] - dist_matrix[prev][next] + points[i].cost;
                if (total < best_val)
                {
                    second_val = best_val;
                    best_val = total;
                    best_insert_pos = insert_pos;
                }
                else if (total < second_val)
                {
                    second_val = total;
                }
            }

            int regret = (second_val == INT_INFINITY) ? 0 : second_val - best_val;
            double score = w_regret * regret - w_obj * best_val;
            if (score > max_score)
            {
                max_score = score;
                max_idx = i;
                max_insert_pos = best_insert_pos;
            }
        }
        if (max_idx == -1)
            break;
        solution.insert(solution.begin() + max_insert_pos, max_idx);
        visited[max_idx] = true;
    }
    return solution;
}

// operator 1
vector<int> recombine_common_subpaths(const vector<int> &p1, const vector<int> &p2, const vector<Point> &points)
{
    int n_nodes = points.size();
    int target = p1.size();

    // neighbours lookup of every node in parent 2
    vector<int> next2(n_nodes, -1), prev2(n_nodes, -1);
    for (size_t i = 0; i < p2.size(); ++i)
    {
        next2[p2[i]] = p2[(i + 1) % p2.size()];
        prev2[p2[i]] = p2[(i + p2.size() - 1) % p2.size()];
    }
    auto in_p2 = [&](int v) { return next2[v] != -1; };
    auto common_edge = [&](int a, int b) { return in_p2(a) && in_p2(b) && (next2[a] == b || prev2[a] == b); };

    // select a strating point on parent 1 that is not part of a common edge
    // therefore we wont split a subpath into two parts
    int n = p1.size();
    int start = -1;
    for (int i = 0; i < n; ++i)
    {
        if (!common_edge(p1[(i + n - 1) % n], p1[i]))
        {
            start = i;
            break;
        }
    }
    if (start == -1) // every edge is common, parents are the same cycle
        return p1;

    // iterate over parent 1 and cut it into common subpaths
    vector<vector<int>> subpaths;
    vector<bool> used(n_nodes, false);
    for (int k = 0; k < n; ++k)
    {
        int prev = p1[(start + k + n - 1) % n];
        int v = p1[(start + k) % n];
        if (!in_p2(v))
            continue;
        if (k > 0 && common_edge(prev, v))
            subpaths.back().push_back(v); // extend current subpath
        else
            subpaths.push_back({v}); // start a new subpath
        used[v] = true;
    }

    // add random nodes as single-node subpaths
    int count = 0;
    for (auto &s : subpaths)
        count += s.size();
    vector<int> free_nodes;
    for (int v = 0; v < n_nodes; ++v)
        if (!used[v])
            free_nodes.push_back(v);
    shuffle(free_nodes.begin(), free_nodes.end(), rng());
    for (int i = 0; count < target; ++i)
    {
        subpaths.push_back({free_nodes[i]});
        ++count;
    }

    // connect subpaths in random order and with random direction
    shuffle(subpaths.begin(), subpaths.end(), rng());
    vector<int> child;
    for (auto &s : subpaths)
    {
        // reverse subpath with 50% probability
        if (uniform_int_distribution<int>(0, 1)(rng()) == 1)
        {
            reverse(s.begin(), s.end());
        }
        child.insert(child.end(), s.begin(), s.end());
    }
    return child;
}

// operator 2
vector<int> recombine_remove_and_repair(const vector<int> &p1, const vector<int> &p2, const vector<Point> &points, const vector<vector<int>> &dist_matrix)
{
    vector<bool> in_p2(points.size(), false);
    for (int v : p2)
        in_p2[v] = true;

    vector<int> child;
    for (int v : p1)
        if (in_p2[v])
            child.push_back(v);

    return tsp_cycle_weighted_regret_repair(points, dist_matrix, child, p1.size(), W_REGRET, W_OBJ);
}

bool in_population(const vector<Individual> &population, int cost)
{
    for (auto &ind : population)
        if (ind.cost == cost)
            return true;
    return false;
}

// add random solutions improved with local search until the population is full
void fill_population(vector<Individual> &population, vector<Point> &points, vector<vector<int>> &dist_matrix)
{
    while ((int)population.size() < POP_SIZE)
    {
        auto [sol, evals] = steepest_ls_with_prev_deltas(tsp_random_heuristic(points), dist_matrix, points);
        int cost = tsp_calculate_costs(sol, dist_matrix, points);
        if (!in_population(population, cost))
            population.push_back({sol, cost});
    }
}

int best_index(const vector<Individual> &population)
{
    int best = 0;
    for (int i = 1; i < (int)population.size(); ++i)
        if (population[i].cost < population[best].cost)
            best = i;
    return best;
}

int worst_index(const vector<Individual> &population)
{
    int worst = 0;
    for (int i = 1; i < (int)population.size(); ++i)
        if (population[i].cost > population[worst].cost)
            worst = i;
    return worst;
}

struct RunResult
{
    vector<int> solution;
    int iterations;
    int last_accept;
    int restarts;
};

RunResult hybrid_evolutionary_algorithm(vector<Point> &points, vector<vector<int>> &dist_matrix, double max_time_ms, Recombination type, bool use_ls, bool use_restart)
{
    auto start_time = chrono::steady_clock::now();

    // initial population
    vector<Individual> population;
    fill_population(population, points, dist_matrix);

    int iterations = 0;
    int last_accept = 0; // iteration in which a child last entered the population
    int restarts = 0;
    uniform_int_distribution<int> pick(0, POP_SIZE - 1);
    while (elapsed_ms(start_time) < max_time_ms)
    {
        // two different parents chosen uniformly
        int a = pick(rng());
        int b = pick(rng());
        while (b == a)
            b = pick(rng());
        const vector<int> &p1 = population[a].solution;
        const vector<int> &p2 = population[b].solution;

        vector<int> child;
        if (type == Recombination::CommonSubpaths)
            child = recombine_common_subpaths(p1, p2, points);
        else
            child = recombine_remove_and_repair(p1, p2, points, dist_matrix);

        if (use_ls)
        {
            auto [child_ls, evals] = steepest_ls_with_prev_deltas(child, dist_matrix, points);
            child = child_ls;
        }
        int cost = tsp_calculate_costs(child, dist_matrix, points);

        // replace the worst solution if the child is better and is not in the population already
        int worst = worst_index(population);
        if (cost < population[worst].cost && !in_population(population, cost))
        {
            population[worst] = {child, cost};
            last_accept = iterations;
        }

        iterations++;

        // if no child was accepted many iterations, restart the population with only the best solution and refill the rest
        if (use_restart && iterations - last_accept >= NO_IMPROVEMENT_LIMIT)
        {
            Individual best = population[best_index(population)];
            population = {best};
            fill_population(population, points, dist_matrix);
            last_accept = iterations;
            restarts++;
        }
    }

    int best = best_index(population);
    return {population[best].solution, iterations, last_accept, restarts};
}

double average(const vector<int> &values)
{
    return accumulate(values.begin(), values.end(), 0.0) / values.size();
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        cerr << "Usage: " << argv[0] << " <filename> [time_limit_ms]" << endl;
        return 1;
    }
    string filename = argv[1];
    vector<Point> points = load_points(filename);
    if (points.empty())
    {
        cerr << "No points loaded" << endl;
        return 1;
    }
    vector<vector<int>> dist_matrix = calculate_distance_matrix(points);

    double time_limit_ms = 840; // from LNS
    if (argc >= 3)
        time_limit_ms = atof(argv[2]);

    const int RUNS = 20;

    struct Variant
    {
        string name;
        Recombination type;
        bool use_ls;
        bool use_restart;
    };
    vector<Variant> variants = {
        {"Hybrid Evolutionary Algorithm [operator 1 - common subpaths] with LS", Recombination::CommonSubpaths, true, false},
        {"Hybrid Evolutionary Algorithm [operator 2 - remove and repair] with LS", Recombination::RemoveAndRepair, true, false},
        {"Hybrid Evolutionary Algorithm [operator 2 - remove and repair] without LS", Recombination::RemoveAndRepair, false, false},
        {"Hybrid Evolutionary Algorithm [operator 2 - remove and repair] with LS + restart", Recombination::RemoveAndRepair, true, true},
        {"Hybrid Evolutionary Algorithm [operator 2 - remove and repair] without LS + restart", Recombination::RemoveAndRepair, false, true},
    };

    for (auto &v : variants)
    {
        vector<int> costs, iterations_list, last_accepts, restarts, best_solution;
        vector<double> times;
        int best_cost = INT_INFINITY;

        for (int i = 0; i < RUNS; ++i)
        {
            auto t = chrono::steady_clock::now();
            RunResult r = hybrid_evolutionary_algorithm(points, dist_matrix, time_limit_ms, v.type, v.use_ls, v.use_restart);
            times.push_back(elapsed_ms(t));
            iterations_list.push_back(r.iterations);
            last_accepts.push_back(r.last_accept);
            restarts.push_back(r.restarts);

            int cost = tsp_calculate_costs(r.solution, dist_matrix, points);
            costs.push_back(cost);
            if (cost < best_cost)
            {
                best_cost = cost;
                best_solution = r.solution;
            }
        }

        print_stats(v.name, costs, best_solution, best_cost, times);
        cout << " Avg iterations: " << average(iterations_list) << endl
             << " Avg last accepted iteration: " << average(last_accepts) << endl
             << " Avg restarts: " << average(restarts) << endl << endl;
    }
    return 0;
}
