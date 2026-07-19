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
      Primes >> p1 >> p2;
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

   
   //
   //for(int i=0; i<20; i++){
   //   cout << rnd.Rannyu() << endl;
   //}

   int M = 100000, N = 100;
   int L = int(M / N);

   double ave, a, sum, cum_ave = 0, cum_ave2 = 0, err;
   ofstream out("Dati.txt");

   for (int n = 1; n <= N; n++) {
      sum = 0;
      for (int l = 1; l <= L; l++) {
         sum += rnd.Rannyu();
      }

      ave = sum / L;         // media del blocco n
      cum_ave  += ave;       // somma delle medie dei blocchi
      cum_ave2 += ave * ave; // somma dei quadrati

      a = cum_ave / n;       // media cumulativa

      if (n > 1)
         err = sqrt((cum_ave2/n - a*a) / (n - 1)); // errore corretto
      else
         err = 0;

      out << a << " " << err << "\n";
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
