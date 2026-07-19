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
#include <vector>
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

   
   //
   //for(int i=0; i<20; i++){
   //   cout << rnd.Rannyu() << endl;
   //}

   unsigned int N[4] = {1, 2, 10, 100};
   unsigned int M = 10000;
   double sum;

   
   ofstream out("LinearDice.txt");
     
   for(unsigned int m = 0; m < M; m++){
      sum = 0;
      for(int i = 0; i < 4; i++){ 
         for(unsigned int n = 0; n < N[i]; n++){
            sum += rnd.Rannyu();
         }
         out << sum/N[i] << " ";
      }
      out << endl;
   }
   out.close();

   ofstream out2("ExpDice.txt");
     
   for(unsigned int m = 0; m < M; m++){
      sum = 0;
      for(int i = 0; i < 4; i++){ 
         for(unsigned int n = 0; n < N[i]; n++){
            sum += rnd.Exp(1.);
         }
         out2 << sum/N[i] << " ";
      }
      out2 << endl;
   }
   out2.close();

   ofstream out3("LorentzDice.txt");
     
   for(unsigned int m = 0; m < M; m++){
      sum = 0;
      for(int i = 0; i < 4; i++){ 
         for(unsigned int n = 0; n < N[i]; n++){
            sum += rnd.Lorentz(1., 0.);
         }
         out3 << sum/N[i] << " ";
      }
      out3 << endl;
   }
   out3.close();
   
   

   /*
   ofstream out("Dati.txt");
   for ( int n = 1 ; n <= N ; n++ ) {  
      sum = 0;
      for(int l = 1 ; l <= L ; l++ ){
         sum += pow(rnd.Rannyu()-0.5, 2);
      }
      ave = sum/L; //media di un blocco
      cum_ave += ave;               //media cumulativa
      cum_ave2 += ave*ave;          

      a = cum_ave/(n);
      err = sqrt((cum_ave2/(n)-a*a)/n);

      out << a << " " << err << endl; 

      //out << sum << endl;                
   }   
   out.close();
*/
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
