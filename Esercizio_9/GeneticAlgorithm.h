#include"Route.h"
#include <armadillo>
#include <vector>

//file di prova

class Genetic_Population {
private:
    int _n_routes;
    int _n_geni;
    int _n_generations;
    double _p;
    vector<Route> _population;
    Random& _rnd;
    bool _sorted;
    Map& _map;
    double _px;
    double _pm;
    
public:
    Genetic_Population(Map& map, Random& rnd);
    void sort();
    int selection();
    Route pair_permutation(Route a);
    Route mutation_shift(Route a);
    Route mutation_permutation(Route a);
    Route mutation_invertion(Route a);
    void  crossover(int idx_a, int idx_b);
    Route getBest() const {return _population[0];} 
    void  print_best();
    
    void evolve();
};