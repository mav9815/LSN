#include"Route.h"
#include <armadillo>
#include <vector>

//file di prova

class Genetic_Population {
private:
    int _n_routes;
    int _n_geni;
    int _n_generations;
    int _n_gen_swap;
    int _rank;
    double _p;
    vector<Route> _population;
    Random& _rnd;
    bool _sorted;
    Map& _map;
    double _px;
    double _pm;
    
public:
    Genetic_Population(Map& map, Random& rnd, int rank);
    void sort();
    int selection();
    Route pair_permutation(Route a);
    Route mutation_shift(Route a);
    Route mutation_permutation(Route a);
    Route mutation_invertion(Route a);
    void  crossover(int idx_a, int idx_b);
    Route getBest() const {return _population[0];} 
    void  replace_best(Route best){_population[0] = best;}
    int     get_n_gen() {return _n_generations;}
    int     get_n_swap() {return _n_gen_swap;}
    void  print_best();
    void  print_best(int rank);

    
    void evolve(double generations);
};