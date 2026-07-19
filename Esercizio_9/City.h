
/****************************************************************
*****************************************************************
    _/    _/  _/_/_/  _/       Numerical Simulation Laboratory
   _/_/  _/ _/       _/       Physics Department
  _/  _/_/    _/    _/       Universita' degli Studi di Milano
 _/    _/       _/ _/       Prof. D.E. Galli
_/    _/  _/_/_/  _/_/_/_/ email: Davide.Galli@unimi.it
*****************************************************************
*****************************************************************/

#ifndef __Particle__
#define __Particle__

#include <armadillo>
#include "random.h"
#include <iomanip>

using namespace std;
using namespace arma;

//class City {
//
//private:
//  const int _ndim = 2; // Dimensionality of the system
//  vec _x;               // Current position vector
//
//public: // Function declarations
//  void initialize();                      // Initialize particle properties
//
//  double getposition(int dim, bool xnew);// Get the position of the particle along a specific dimension
//  void   setposition(int dim, double position); // Set the position of the particle along a specific dimension
//
//  double pbc(double position, double side);     // Apply periodic boundary conditions
//
//};


class Map{

private:
	const int _ndim = 2; // Dimensionality of the system
	int _n_cities;
	field <vec> _map;
	int _config;
  
public:

  	Map(){  
		ifstream input("input.dat"); 
		string property;
		while ( !input.eof() ){
			input >> property;
			if( property == "N_GENI"){
				input >> _n_cities;
			} else if( property == "CONFIG"){
				input >> _config;
			} else if( property == "ENDINPUT" ){
            	break;
        	}
		}
		input.close();
  	}
  	void initialize(Random& rnd){
	
		_map.set_size(_n_cities);
		if(_config == 0){
			for(int i = 0; i < _n_cities; i++){
				_map[i].set_size(2);
				double theta = rnd.Rannyu(0, 2*M_PI);
				_map[i][0] = cos(theta);
				_map[i][1] = sin(theta);
			}
		}else if(_config == 1){
			for(int i = 0; i < _n_cities; i++){
				_map[i].set_size(2);
				_map[i][0] = rnd.Rannyu();
				_map[i][1] = rnd.Rannyu();
			}
		}
	};


	void print_config(){
		ofstream outconf;
		outconf.open("config.dat"); 
		if (!outconf) {
			cerr << "Errore: impossibile aprire il file config.xyz" << endl;
		}
		for(int i = 0; i < _n_cities; i ++) outconf << i << setw(12) << _map[i][0] << setw(12) << _map[i][1] << endl;
		outconf.close();
	};

	void initialize_square(int n_cities, Random rnd);

	double distance(int i, int j) {return sqrt(pow(_map[i][0]-_map[j][0], 2)+pow(_map[i][1]-_map[j][1], 2));};

	double get_position(int city, int dim) {return _map[city][dim];};
	double get_n_cities() {return _n_cities;}
  
};





#endif // __Particle__

/****************************************************************
*****************************************************************
    _/    _/  _/_/_/  _/       Numerical Simulation Laboratory
   _/_/  _/ _/       _/       Physics Department
  _/  _/_/    _/    _/       Universita' degli Studi di Milano
 _/    _/       _/ _/       Prof. D.E. Galli
_/    _/  _/_/_/  _/_/_/_/ email: Davide.Galli@unimi.it
*****************************************************************
*****************************************************************/