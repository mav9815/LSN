#ifndef __Route__
#define __Route__


#include"City.h"

class Route{

private:

  ivec geni;
  double _length_route;
  int _n_cities;
  int _check;
  //Map& _map; 

public:
	Route() {};

	Route(Map& map, Random& rnd){ 
		_n_cities = map.get_n_cities();
		geni.set_size(_n_cities + 1);
		
		geni.head(_n_cities) = linspace<ivec>(1, _n_cities, _n_cities);
		geni(_n_cities) = 1;
		_check = sum(geni);

		for(int j = _n_cities - 1; j > 1; j--) {
			int r = int(rnd.Rannyu(1, j - 1)); 
			std::swap(geni(r), geni(j));
		}

		_length_route = 0;
		for(int i = 0; i < _n_cities; i++) {
			_length_route += map.distance(geni(i)-1, geni(i+1)-1);
		}
	};            // inizializza la route
	double  get_length() const {return _length_route;};
	int  	get_gene(int i) const {return geni(i);};
	void    set_gene(int i, int gene) { geni(i) = gene;};
	int     get_n_geni() const { return geni.size() - 1;};
	void	update_length(Map& map){
                _length_route = 0;
                for(int i = 0; i < _n_cities; i++) _length_route += map.distance(geni(i)-1, geni(i+1)-1);
            };
	void    swap(int i, int j){ std::swap(geni(i), geni(j));};

	bool  check() {return sum(geni)==_check;};
	void  print() {geni.print();}

};


/*Route::Route(Map& map, Random& rnd) { 
  _n_cities = map.get_n_cities();
  geni.set_size(_n_cities + 1);
  
  geni.head(_n_cities) = linspace<ivec>(1, _n_cities, _n_cities);
  geni(_n_cities) = 1;
  _check = sum(geni);

  for(int j = _n_cities - 1; j > 1; j--) {
    int r = int(rnd.Rannyu(1, j + 1)); 
    std::swap(geni(r), geni(j));
  }

  _length_route = 0;
  for(int i = 0; i < _n_cities; i++) {
    _length_route += map.distance(geni(i)-1, geni(i+1)-1);
  }
};

void Route::update_length(Map& map){
	_length_route = 0;
	for(int i = 0; i <#ifndef __Route__
#define __Route__ _n_cities; i++) _length_route += map.distance(geni(i)-1, geni(i+1)-1);
};
*/
///// ATTENZIONE: NON SO COME GESTIRE LA DEGENERAZIONE
/*class Genetic_Population{

private:
  double _n_routes;
  double _n_geni;
  double _p;
  field <Route> _population;
  Random& _rnd;

public:
  Genetic_Population(int n_routes, double p, Map& map, Random& rnd){ //potrei far leggere n_routes da file
    _n_routes = n_routes;
    _rnd = rnd;
    _p = p;
    _population.set_size(_n_routes);
    for(int i = 0; i < _n_routes; i++) _population(i).initialize(map, _rnd); //potrei fare in modo da ottimizzare senza chiedere la map
    _n_geni = _population(0).get_n_geni(); // andrebbe sistemato poichè prende la dimensione solo del primo
  }

  void sort();
  Route selection();
  Route pair_permutation(Route a);

  void mutation();
  void crossover();


};

void Genetic_Population::sort(){
  for(int i = 0; i < _n_routes; i++){
    for(int j = i; j < _n_routes; j++){
      if(_population(j).get_length() < _population(i).get_length()) swap(_population(j), _population(i));
    }
  }
};

Route Genetic_Population::selection(){
    int j = int(_n_routes * pow(_rnd.Rannyu(), _p));  // forse da problemi di bound
    return _population(j);
};

Route Genetic_Population::pair_permutation(Route a){
  int i = 1 + int(_rnd.Rannyu(0, _n_geni));
  int j = i;
  while(j == i) j = 1 + int(_rnd.Rannyu(0, _n_geni));
  a.swap(i, j);
};

*/

#endif // __Route__