#include"GeneticAlgorithm.h"
#include <algorithm>
#include <iomanip>
#include <string>

Genetic_Population::Genetic_Population(Map& map, Random& rnd, int rank)
    : _rnd(rnd), _map(map) {
    _rank = rank;
    _n_geni = _map.get_n_cities();
    ifstream input("input.dat"); 
    string property;
    while ( !input.eof() ){
        input >> property;
        if( property == "N_INDIVIDUALS" ){
            input >> _n_routes;
        }else if( property == "N_GENERATIONS"){
            input >> _n_generations;
            _n_gen_swap = _n_generations;
        }else if( property == "N_GEN_MIGRATIONS"){
            input >> _n_gen_swap;
        }else if( property == "P" ){
            input >> _p;
        }else if( property == "PROB_CROSSOVER" ){
            input >> _px;
        }else if( property == "PROB_MUTATION"){
            input >> _pm;
        }else if( property == "ENDINPUT" ){
            break;
        }
    }
    input.close();
    _population.resize(_n_routes);
    for(int i = 0; i < _n_routes; i++) _population[i] = Route(map, rnd);
    
    ofstream out("OUTPUT/dati_" + to_string(_rank) + ".dat"); 
    if (!out) {
        cerr << "Errore: impossibile aprire il file dati.dat" << endl;
    }
    //for(int i = 0; i < _n_routes; i++) out << setw(8) << _population[i].get_length();
    //out << endl;
    out.close();   
    ofstream outb("OUTPUT/best_route_" + to_string(_rank) + ".dat"); 
    if (!outb) {
        cerr << "Errore: impossibile aprire il file best_route.dat" << endl;
    }
    outb.close();
};


void Genetic_Population::sort(){
    for(int i = 0; i < _n_routes; i++){
        for(int j = i; j < _n_routes; j++){
            if(_population[j].get_length() < _population[i].get_length()) swap(_population[j], _population[i]);
        }
    }
};

int Genetic_Population::selection() {
    int j = int(_n_routes * pow(_rnd.Rannyu(), _p));
    return j;
};

Route Genetic_Population::pair_permutation(Route a) {
    int i = 1 + int(_rnd.Rannyu(0, _n_geni - 1));
    int j = i;
    while(j == i) j = 1 + int(_rnd.Rannyu(0, _n_geni -1));
    a.swap(i, j);
    return a;
}

Route Genetic_Population::mutation_shift(Route a) {
    int m       = int(_rnd.Rannyu(1, _n_geni));
    int start   = int(_rnd.Rannyu(1, _n_geni - m));
    int n       = int(_rnd.Rannyu(1, _n_geni - m - start));
    
    ivec segment(m);
    for(int i = 0; i < m; i++) segment(i) = a.get_gene(start + i);
    
    for(int i = start; i < start + n; i++) a.set_gene(i, a.get_gene(i + m));
        
    for(int i = 0; i < m; i++) a.set_gene(start + n + i, segment(i));
    return a;
}

Route Genetic_Population::mutation_permutation(Route a) {
    int m       = int(_rnd.Rannyu(1, _n_geni/2.));        
    int start1  = int(_rnd.Rannyu(1, _n_geni - 2 * m));   
    int start2  = int(_rnd.Rannyu(start1 + m, _n_geni - m)); 

    //ofstream out3("dati3.dat"); 
    //out3 << m << "\t" << start1 << "\t" << start2 << endl;
    //for(int i = 0; i < _n_geni; i++) out3 << a.get_gene(i) << "\t";
    //out3 << endl;

    for(int i = 0; i < m; i++) a.swap(start1 + i, start2 + i);
    
    //for(int i = 0; i < _n_geni; i++) out3 << a.get_gene(i) << "\t";
    //out3 << endl;
    
    //out3.close();
    return a;

}

Route Genetic_Population::mutation_invertion(Route a) {
    int idx1 = int(_rnd.Rannyu(1, _n_geni));
    int idx2 = int(_rnd.Rannyu(1, _n_geni));
    
    int start = min(idx1, idx2);
    int end   = max(idx1, idx2);

    int m = end - start + 1; 

    for(int i = 0; i < m / 2; i++) {
        a.swap(start + i, end - i);
    }
    return a;
}

void Genetic_Population::crossover(int idx_a, int idx_b) {
    int m = int(_rnd.Rannyu(1, _n_geni - 1));
    Route child1 = _population[idx_a];  
    Route child2 = _population[idx_b];  

    vector<bool> in_child1(_n_geni + 1, false);
    vector<bool> in_child2(_n_geni + 1, false);
    for(int k = 1; k <= m; k++) {
        in_child1[child1.get_gene(k)] = true;
        in_child2[child2.get_gene(k)] = true;
    }
    
    int fill1 = m + 1, fill2 = m + 1;
    for(int i = 1; i <= _n_geni - 1; i++) {

        int gene_b = _population[idx_b].get_gene(i);
        if(!in_child1[gene_b]) {
            child1.set_gene(fill1++, gene_b);
            in_child1[gene_b] = true;
        }

        int gene_a = _population[idx_a].get_gene(i); 
        if(!in_child2[gene_a]) {
            child2.set_gene(fill2++, gene_a);
            in_child2[gene_a] = true;
        }
    }

    child1.set_gene(_n_geni, 1);
    child2.set_gene(_n_geni, 1);
    child1.update_length(_map);
    child2.update_length(_map);
    if(!child1.check()) cerr << "ERRORE crossover: child1 non valido" << endl;
    if(!child2.check()) cerr << "ERRORE crossover: child2 non valido" << endl;


    //ofstream out2("dati2.dat", ios::app); 
    //if (!out2) {
    //    cerr << "Errore: impossibile aprire il file dati.dat" << endl;
    //}
    //out2 << idx_a << "   " << idx_b << endl;
    //for(int i = 0; i < _n_geni; i++) out2 << _population[idx_a].get_gene(i) << "\t";
    //out2 << endl;
    //for(int i = 0; i < _n_geni; i++) out2 << _population[idx_b].get_gene(i) << "\t";
    //out2 << endl;

    _population[_n_routes - 2] = child1;
    _population[_n_routes - 1] = child2;

    //for(int i = 0; i < _n_geni; i++) out2 << child1.get_gene(i) << "\t";
    //out2 << endl;
    //for(int i = 0; i < _n_geni; i++) out2 << child2.get_gene(i) << "\t";
    //out2 << endl;
    //out2 << m << endl;
    //out2.close();
}

void Genetic_Population::evolve(double generations) {
    ofstream out("OUTPUT/dati_" + to_string(_rank) + ".dat", ios::app); 
    if (!out) {
        cerr << "Errore: impossibile aprire il file dati.dat" << endl;
    }


    ofstream outb("OUTPUT/best_route_" + to_string(_rank) +".dat", ios::app); 
    if (!outb) {
        cerr << "Errore: impossibile aprire il file best_route.dat" << endl;
    }

    
    for(int gen = 0; gen < generations; gen++) {
        vector<Route> new_population;
        new_population.reserve(_n_routes);

        for(int i = 0; i < _n_routes; i += 2) {
            int idx_a = selection();
            int idx_b = selection();
            
            if(_rnd.Rannyu() < _px) {
                crossover(idx_a, idx_b);
                new_population.push_back(_population[_n_routes - 2]);
                new_population.push_back(_population[_n_routes - 1]);
            } else {
                new_population.push_back(_population[idx_a]);
                new_population.push_back(_population[idx_b]);
            }
            if(!new_population[i].check()) {
                cerr << "ERRORE: route " << i << " corrotta dopo mutazione (gen " << gen << ")" << endl;
                new_population[i].print();
            }
            
            if(_rnd.Rannyu() < _pm) {
                int which = int(_rnd.Rannyu(0, 4));
                if(which == 0)      new_population[i] = pair_permutation(new_population[i]);
                else if(which == 1) new_population[i] = mutation_shift(new_population[i]);
                else if(which == 2) new_population[i] = mutation_permutation(new_population[i]);
                else if(which == 3) new_population[i] = mutation_invertion(new_population[i]);
                new_population[i].update_length(_map);
            }
            if(!new_population[i].check()) {
                cerr << "ERRORE: route " << i << " corrotta dopo mutazione (gen " << gen << ")" << endl;
                new_population[i].print();
            }
            if(_rnd.Rannyu() < _pm) {
                int which = int(_rnd.Rannyu(0, 4));
                if(which == 0)      new_population[i+1] = pair_permutation(new_population[i+1]);
                else if(which == 1) new_population[i+1] = mutation_shift(new_population[i+1]);
                else if(which == 2) new_population[i+1] = mutation_permutation(new_population[i+1]);
                else if(which == 3) new_population[i+1] = mutation_invertion(new_population[i+1]);
                new_population[i+1].update_length(_map);
            }
            if(!new_population[i+1].check()) {
                cerr << "ERRORE: route " << i+1 << " corrotta dopo mutazione (gen " << gen << ")" << endl;
                new_population[i+1].print();
            }
        }
        _population = new_population;
        
        sort();
        out << setw(8) << _population[0].get_length();

        double ave = 0;
        for(int i = 0; i < _n_routes/2; i++) ave += _population[i].get_length();
        out << setw(12) << ave/int(_n_routes/2) << endl;

        for(int i = 0; i < _n_geni + 1; i ++) outb << _population[0].get_gene(i) << setw(4);
        outb << endl;
    }
    
    out.close();
    outb.close();
}

void Genetic_Population::print_best(){
    ofstream outb("OUTPUT/best_route.dat"); 
    if (!outb) {
        cerr << "Errore: impossibile aprire il file best_route.dat" << endl;
    }
    for(int i = 0; i < _n_geni + 1; i ++) outb << i << setw(12) << _population[0].get_gene(i) << endl;
    outb.close();
}

void Genetic_Population::print_best(int rank){
    ofstream outb("OUTPUT/best_route_" + to_string(rank) + ".dat"); 
    if (!outb) {
        cerr << "Errore: impossibile aprire il file best_route.dat" << endl;
    }
    for(int i = 0; i < _n_geni + 1; i ++) outb << _population[0].get_gene(i) << setw(4);
    outb << endl;
    outb.close();
}