#include <string>
#include <cmath>
#include "random.h"
#include "GeneticAlgorithm.h"
#include "mpi.h"


using namespace std;



// ======================= MAIN =======================
int main(int argc, char *argv[]) {


int size, rank;
MPI_Init(&argc,&argv);
MPI_Comm_size(MPI_COMM_WORLD, &size);
MPI_Comm_rank(MPI_COMM_WORLD, &rank);


Random rnd;
int seed[4];
int p1, p2;

ifstream Primes("Primes");

if (Primes.is_open()) {
    for (int i = 0; i <= rank; i++) {
        Primes >> p1 >> p2;
    }
	cout << p1 << " " << p2 << endl;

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

// ======================= SIMULAZIONE =======================
Map map;

map.initialize();

Genetic_Population GA(map, rnd, rank);
GA.sort();
//GA.evolve();
//GA.print_best();
//map.print_config();


int N_generations = GA.get_n_gen();
int N_gen_migration = GA.get_n_swap();
int iter = N_generations/N_gen_migration;
if(rank == 0){
	//cout << iter << endl;
	//cout << N_gen_migration << endl;
	//cout << N_generations << endl;
}
for(int j = 1; j <= iter; j++){
	GA.evolve(N_gen_migration);

	srand(j); //non so se va bene
    int process1 = rand() % size;
    int process2 = rand() % size;
    while(process2 == process1) {
        process2 = rand() % size;
    }
    //cout << process1 << " " << process2 << endl;

    Route my_best = GA.getBest();
    int route_size = my_best.get_n_geni()+1;
    vector<int> my_route(route_size);
    
	for(int i = 0; i < route_size; i++) my_route[i] = my_best.get_gene(i);
	
    vector<int> received_route(route_size);
    
    MPI_Request req;
    MPI_Status stat1, stat2;
    
    if(rank == process1) {
		//double my_best_fitness = GA.getBest().get_length();
		//cout << rank << "Best fitness prima migrazione: " << my_best_fitness << endl;
		MPI_Isend(my_route.data(), route_size, MPI_INTEGER, process2, 0, MPI_COMM_WORLD, &req);
		MPI_Recv(received_route.data(), route_size, MPI_INTEGER, process2, 1, MPI_COMM_WORLD, &stat2);
		MPI_Wait(&req, &stat1);
		GA.replace_best(Route(received_route, map));
		//my_best_fitness = GA.getBest().get_length();
		//cout << rank << "Best fitness dopo migrazione: " << my_best_fitness << endl;
		

	} else if(rank == process2) {
		//double my_best_fitness = GA.getBest().get_length();
		//cout << rank <<  "Best fitness overall: " << my_best_fitness << endl;
		MPI_Send(my_route.data(), route_size, MPI_INTEGER, process1, 1, MPI_COMM_WORLD);
		MPI_Recv(received_route.data(), route_size, MPI_INTEGER, process1, 0, MPI_COMM_WORLD, &stat1);
		GA.replace_best(Route(received_route, map));
		//my_best_fitness = GA.getBest().get_length();
		//cout << rank << "Best fitness dopo migrazione: " << my_best_fitness << endl;
	}
}

GA.evolve(N_generations % N_gen_migration);


// Trova il migliore di ogni processo
double my_best = GA.getBest().get_length();
cout << "Best fitness overall: " << my_best << endl;
// Tutti i processi inviano il loro migliore al rank 0
//double best_fitness;
//MPI_Reduce(&my_best, &best_fitness, 1, MPI_DOUBLE, MPI_MIN, 0, MPI_COMM_WORLD);



//if (rank == 0) {
//    cout << "Best fitness overall: " << my_best << endl;
//}
	
rnd.SaveSeed();
MPI_Finalize();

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
