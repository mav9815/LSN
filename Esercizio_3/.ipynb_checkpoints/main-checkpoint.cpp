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
#include <vector>

using namespace std;

// ======================= FUNZIONI =======================

// Singolo passo su reticolo cubico
double PriceDir(Random &rnd, double S_0, double r, double vol, double T, double K) {   
   return S_0*exp((r - 0.5*vol*vol)*T + vol*rnd.Gauss(0, sqrt(T)));
}

double PriceDis(Random &rnd, double S_0, double r, double vol, double T, double K) {  
   double S_t = S_0;
   double t = 0;
   double dt = T/100;
   for( int i = 0; i < 100; i++){
      t += dt;
      S_t *= exp((r - 0.5*vol*vol)*dt + vol*rnd.Gauss(0, sqrt(dt)));
   }
   return S_t;
}

double ProfitCall(double s_T, double r, double T, double K){
   return exp(-r*T)*max(0., s_T - K);
}

double ProfitPut(double s_T, double r, double T, double K){
   return exp(-r*T)*max(0., K - s_T);
}

// ======================= MAIN =======================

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

   // ======================= PARAMETRI =======================
   
   double S_0 = 100;
   double volatility = 0.25;
   double strike_price = 100;
   double rate_rf = 0.1;
   double delivery_time = 1;
   
   
   int n_blocks = 100;
   int M = 100000;
   int n_throws_block = int(M/n_blocks);

   double sum_CallDir_bck = 0;
   double ave2_CallDir_bck = 0;
   double sum_PutDir_bck = 0;
   double ave2_PutDir_bck = 0;

   double sum_CallDis_bck = 0;
   double ave2_CallDis_bck = 0;
   double sum_PutDis_bck = 0;
   double ave2_PutDis_bck = 0;
   
   double varianza_Call, varianza_Put;

   // ======================= PUNTO 1 =======================

   ofstream out("Dati.txt");
   if (!out.is_open()) {
      cerr << "ERRORE: impossibile aprire il file Dati.txt" << endl; // Controllo apertura file
      return 1;
   }
   out << "# step   sqrt(<r^2>)   errore" << endl;


   // ======================= SIMULAZIONE =======================

   for(int n = 1; n <= n_blocks; n++) {

      double profit_Call   = 0;
      double profit_Put    = 0; 
      for(int l = 0; l < n_throws_block; l++) {
         double price = PriceDir(rnd, S_0, rate_rf, volatility, delivery_time, strike_price);
         profit_Call += ProfitCall(price, rate_rf, delivery_time, strike_price);
         profit_Put  += ProfitPut(price, rate_rf, delivery_time, strike_price);

      }
      sum_CallDir_bck   += profit_Call/(n_throws_block);
      sum_PutDir_bck    += profit_Put/(n_throws_block);
      ave2_CallDir_bck  += pow(profit_Call/n_throws_block, 2);
      ave2_PutDir_bck   += pow(profit_Put/n_throws_block, 2);

      varianza_Call = ave2_CallDir_bck/n - pow(sum_CallDir_bck/n, 2);
      varianza_Put = ave2_PutDir_bck/n - pow(sum_PutDir_bck/n, 2);

   
      //if(n==1){
      //   varianza_Call = 0;
      //   varianza_Put = 0;
      //}
   
      out   << n - 1 
            << " " << sum_CallDir_bck/n << " " << sqrt(varianza_Call/(n - 1))
            << " " << sum_PutDir_bck/n << " " << sqrt(varianza_Put/(n - 1))
            << endl;
   }

   out.close();

   // ======================= PUNTO 2 =======================

   ofstream out2("Dati2.txt");
   if (!out2.is_open()) {
      cerr << "ERRORE: impossibile aprire il file Dati.txt" << endl; // Controllo apertura file
      return 1;
   }
   out2 << "# step   sqrt(<r^2>)   errore" << endl;


   // ======================= SIMULAZIONE =======================

   for(int n = 1; n <= n_blocks; n++) {

      double profit_Call   = 0;
      double profit_Put    = 0; 
      for(int l = 0; l < n_throws_block; l++) {
         double price = PriceDis(rnd, S_0, rate_rf, volatility, delivery_time, strike_price);
         profit_Call += ProfitCall(price, rate_rf, delivery_time, strike_price);
         profit_Put  += ProfitPut(price, rate_rf, delivery_time, strike_price);

      }
      sum_CallDis_bck   += profit_Call/(n_throws_block);
      sum_PutDis_bck    += profit_Put/(n_throws_block);
      ave2_CallDis_bck  += pow(profit_Call/n_throws_block, 2);
      ave2_PutDis_bck   += pow(profit_Put/n_throws_block, 2);

      varianza_Call  = ave2_CallDis_bck/n - pow(sum_CallDis_bck/n, 2);
      varianza_Put   = ave2_PutDis_bck/n - pow(sum_PutDis_bck/n, 2);

   
      //if(n==1){
      //   varianza_Call = 0;
      //   varianza_Put = 0;
      //}
   
      out2  << n - 1 
            << " " << sum_CallDis_bck/n << " " << sqrt(varianza_Call/(n - 1))
            << " " << sum_PutDis_bck/n << " " << sqrt(varianza_Put/(n - 1))
            << endl;
   }

   out2.close();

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