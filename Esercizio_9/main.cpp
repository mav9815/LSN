#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include "random.h"
#include "GeneticAlgorithm.h"
using namespace std;



// ======================= MAIN =======================
int main(int argc, char *argv[]) {
Random rnd;
int seed[4];
int p1, p2;
	
ifstream Primes("Primes");
if (Primes.is_open()) {
	Primes >> p1 >> p2;
	Primes >> p1 >> p2;
	Primes >> p1 >> p2;
} else {
	cerr << "PROBLEM: Unable to open Primes" << endl;
	return 1;
}
Primes.close();
ifstream input("seed.in");
string property;
if (input.is_open()) {
	while (!input.eof()) {
		input >> property;
		if (property == "RANDOMSEED") {
			input >> seed[0] >> seed[1] >> seed[2] >> seed[3];
			rnd.SetRandom(seed, p1, p2);
		}
	}
	input.close();
} else {
	cerr << "PROBLEM: Unable to open seed.in" << endl;
	return 1;
}

// ======================= PARAMETRI SIMULAZIONE =======================
Map map;
map.initialize(rnd);

Genetic_Population GA(map, rnd);
GA.sort();
GA.evolve();
GA.print_best();
map.print_config();

	
rnd.SaveSeed();
return 0;
}

///////////////////////////////////////////////////////////////////////////////////////////
//for(int i = 0; i < static_cast<int>(population.size()); ++i) {
//	population(i).initialize(map, rnd);
//	//population(i).print();
//}
//for (auto& r : population) {
//   r.initialize(map, rnd);
//   r.print();
//}