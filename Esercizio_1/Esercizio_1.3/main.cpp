/****************************************************************
*****************************************************************
    _/    _/  _/_/_/  _/       Numerical Simulation Laboratory
   _/_/  _/ _/       _/       Physics Department
  _/  _/_/    _/    _/       Universita' degli Studi di Milano
 _/    _/       _/ _/       Prof. D.E. Galli
_/    _/  _/_/_/  _/_/_/_/ email: Davide.Galli@unimi.it
*****************************************************************
*****************************************************************/

#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include "random.h"

using namespace std;
 
int main (int argc, char *argv[]){

   Random rnd;
   int seed[4];
   int p1, p2;
   ifstream Primes("Primes");
   if (Primes.is_open()){
      Primes >> p1 >> p2 ;
   } else cerr << "PROBLEM: Unable to open Primes" << endl;
   Primes.close();

   ifstream input("seed.in");
   string property;
   if (input.is_open()){
      while ( !input.eof() ){
         input >> property;
         if( property == "RANDOMSEED" ){
            input >> seed[0] >> seed[1] >> seed[2] >> seed[3];
            rnd.SetRandom(seed,p1,p2);
         }
      }
      input.close();
   } else cerr << "PROBLEM: Unable to open seed.in" << endl;

   


   int M_Block = 100000, N = 100;
   double L = 1., d = 1.1;

   double x, y, cum_ave = 0, cum_ave2 = 0, varianza; 
   unsigned int count;
   ofstream out("Dati.txt");

   for(int n = 1; n <= N; n++){
      count = 0;
      for ( int m = 1 ; m <= M_Block ; m++ ) {  
      
         x = rnd.Rannyu();
         y = rnd.Rannyu();
         
         if( x*x + y*y < 1){
            if( rnd.Rannyu(0, d/2.) + 0.5*L*x/sqrt(x*x + y*y) > d/2.) count++;
         }
         else m--;
      }
      cum_ave += 2*L*M_Block/(count*d);
      cum_ave2 += pow(2*L*M_Block/(count*d), 2);

      varianza = cum_ave2/n - pow(cum_ave/n, 2);
   
      out << cum_ave/n << " " << sqrt(varianza/(n - 1)) << endl;
   }
   
   out.close();

   rnd.SaveSeed();
   return 0;
}

/****************************************************************
*****************************************************************
    _/    _/  _/_/_/  _/       Numerical Simulation Laboratory
   _/_/  _/ _/       _/       Physics Department
  _/  _/_/    _/    _/       Universita' degli Studi di Milano
 _/    _/       _/ _/       Prof. D.E. Galli
_/    _/  _/_/_/  _/_/_/_/ email: Davide.Galli@unimi.it
*****************************************************************
*****************************************************************/
