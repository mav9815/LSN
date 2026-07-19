#ifndef __Route__
#define __Route__


#include"City.h"
#include <armadillo>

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
  Route(vector<int> received_geni, Map& map) {
    _n_cities = map.get_n_cities();
    geni.set_size(_n_cities + 1);
    for(int j = 0; j < _n_cities + 1; j++) geni(j) = received_geni[j];
    
    _check = sum(geni);
    _length_route = 0;
    for(int i = 0; i < _n_cities; i++) {
      _length_route += map.distance(geni(i)-1, geni(i+1)-1);
    }
  };
  ivec    get_route() {return geni;};
	double  get_length() const {return _length_route;};
	int  	  get_gene(int i) const {return geni(i);};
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


#endif // __Route__