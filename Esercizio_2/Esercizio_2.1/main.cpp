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

   


   int M_Block = 1000, N = 100;
   
   double block_sum1, block_sum2, x, cum_squared1 = 0, cum_squared2 = 0, I_1 = 0, I_2 = 0, varianza1, varianza2; 
  
   ofstream out("Dati.txt");

   for(int n = 1; n <= N; n++){
      block_sum1 = block_sum2 = 0;
      for ( int m = 1 ; m <= M_Block ; m++ )  block_sum1 += M_PI*cos(M_PI*rnd.Rannyu()/2)/2;
      
      I_1 += block_sum1/M_Block;
      cum_squared1 += pow(block_sum1/M_Block, 2);
      varianza1 = cum_squared1/n - pow(I_1/n, 2);

      
      
      for ( int m = 1 ; m <= M_Block ; m++ ){
         x = 1 - sqrt(1 - rnd.Rannyu());   
         block_sum2 += M_PI*cos(M_PI*x/2)/(2*2*(1-x));
      }
      
      I_2 += block_sum2/M_Block;
      cum_squared2 += pow(block_sum2/M_Block, 2);

      varianza2 = cum_squared2/n - pow(I_2/n, 2);

   
      out << I_1/n << " " << sqrt(varianza1/(n - 1)) << " " << I_2/n << " " << sqrt(varianza2/(n - 1)) <<endl;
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
