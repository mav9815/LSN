/****************************************************************
*****************************************************************
    _/    _/  _/_/_/  _/       Numerical Simulation Laboratory
   _/_/  _/ _/       _/       Physics Department
  _/  _/_/    _/    _/       Universita' degli Studi di Milano
 _/    _/       _/ _/       Prof. D.E. Galli
_/    _/  _/_/_/  _/_/_/_/ email: Davide.Galli@unimi.it
*****************************************************************
*****************************************************************/

#ifndef __Map__
#define __Map__

#include <armadillo>
#include <vector>
#include <cmath>
#include <array>
#include <iomanip>

#include "random.h"

using namespace std;
using namespace arma;

class Map{

private:
    const int _ndim = 2;
    int _n_cities = 0;
    vector<array<double,2>> _map;
    int _config;

public:

    Map(){
        ifstream input("input.dat");
        string property;
        while(input >> property){
            if(property == "N_GENI"){
                input >> _n_cities;
            }
            else if(property == "CONFIG"){
                input >> _config;
            }
            else if(property == "ENDINPUT"){
                break;
            }
        }
        input.close();
    }
    
    void initialize(Random& rnd){
        _map.resize(_n_cities);
        if(_config == 0){
            for(int i = 0; i < _n_cities; i++){
                double theta = rnd.Rannyu(0, 2*M_PI);
                _map[i][0] = cos(theta);
                _map[i][1] = sin(theta);
            }
        }

        else if(_config == 1){
            for(int i = 0; i < _n_cities; i++){
                _map[i][0] = rnd.Rannyu();
                _map[i][1] = rnd.Rannyu();
            }
        }
    }

    void initialize(){
        ifstream input("cap_prov_ita.dat");
        if(!input){
            cerr << "Errore: impossibile aprire il file cap.dat" << endl;
            return;
        }
        double lat, lon;
    
        _map.clear();
        while(input >> lat >> lon){
            _map.push_back({lat, lon});
        }
        input.close();
        _n_cities = _map.size();
    }

    void print_config(){
        ofstream outconf("config.dat");
        if(!outconf){
            cerr << "Errore: impossibile aprire il file config.dat" << endl;
            return;
        }
        for(int i = 0; i < _n_cities; i++){
            outconf << i
                    << setw(12) << _map[i][0]
                    << setw(12) << _map[i][1]
                    << endl;
        }
        outconf.close();
    }

    double distance(int i, int j){
        return sqrt(pow(_map[i][0] - _map[j][0], 2) + pow(_map[i][1] - _map[j][1], 2));
    }

    double get_position(int city, int dim){return _map[city][dim];}
    void set_position(int i, double x, double y){
						_map[i][0] = x;
						_map[i][1] = y;
					}
    int get_n_cities(){return _n_cities;}
};

#endif