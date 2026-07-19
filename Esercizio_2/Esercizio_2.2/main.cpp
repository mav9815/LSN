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
void LatticeStep(Random &rnd, double &x, double &y, double &z) {
   int dir = int(rnd.Rannyu() * 6);
   if(dir == 0) x += 1;
   else if(dir == 1) x -= 1;
   else if(dir == 2) y += 1;
   else if(dir == 3) y -= 1;
   else if(dir == 4) z += 1;
   else if(dir == 5) z -= 1;
}

// Singolo passo nel continuo
void ContinumStep(Random &rnd, double &x, double &y, double &z) {
   double phi = rnd.Rannyu(0, 2 * M_PI);
   double costheta = rnd.Rannyu(-1, 1); // Campionamento uniforme del coseno
   double sintheta = sqrt(1.0 - costheta * costheta);
   x += sintheta * cos(phi);
   y += sintheta * sin(phi);
   z += costheta;
}

// Simula una singola random walk (su lattice) e aggiorna r^2 medio nel blocco
void SimulateWalk_Lattice(Random &rnd, vector<double> &r2_accum, int n_steps) {
   double x = 0, y = 0, z = 0;

   for(int i = 0; i < n_steps; i++) {
       LatticeStep(rnd, x, y, z);
       double r2 = x*x + y*y + z*z;
       r2_accum[i] += r2;
   }
}

// Simula una singola random walk (continuo) e aggiorna r^2 medio nel blocco
void SimulateWalk_Continum(Random &rnd, vector<double> &r2_accum, int n_steps) {
   double x = 0, y = 0, z = 0;

   for(int i = 0; i < n_steps; i++) {
       ContinumStep(rnd, x, y, z);
       double r2 = x*x + y*y + z*z;
       r2_accum[i] += r2;
   }
}

// Calcolo media e errore
double Error(double mean, double mean2, int n) {
   if(n == 1) return 0.0;
   return sqrt((mean2 - mean*mean)/(n-1));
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
   int n_blocks = 100;
   int n_steps = 100;
   int walks_per_block = 100;

   // ======================= PUNTO 1 =======================

   vector<double> global_mean(n_steps, 0.0);
   vector<double> global_mean2(n_steps, 0.0);

   ofstream out("Dati.txt");
   if (!out.is_open()) {
      cerr << "ERRORE: impossibile aprire il file Dati.txt" << endl; // Controllo apertura file
      return 1;
   }
   out << "# step   sqrt(<r^2>)   errore" << endl;


   // ======================= SIMULAZIONE =======================

   for(int iblk = 0; iblk < n_blocks; iblk++) {

      vector<double> block_r2(n_steps, 0.0);

      // Simulazione delle walk nel blocco
      for(int iw = 0; iw < walks_per_block; iw++) {
         SimulateWalk_Lattice(rnd, block_r2, n_steps);
      }

      // Media nel blocco + sqrt
      for(int i = 0; i < n_steps; i++) {
         double block_mean = sqrt(block_r2[i] / walks_per_block);

         global_mean[i]  += block_mean;
         global_mean2[i] += block_mean * block_mean;
      }
   }

   // ======================= ANALISI DATI =======================

   for(int i = 0; i < n_steps; i++) {

      double mean = global_mean[i] / n_blocks;
      double mean2 = global_mean2[i] / n_blocks;
      double err = Error(mean, mean2, n_blocks);

      out << i+1 << " " << mean << " " << err << endl;
   }

   out.close();



   // ======================= PUNTO 2 =======================

   global_mean.clear();
   global_mean2.clear();

   global_mean.resize(n_steps, 0.0);
   global_mean2.resize(n_steps, 0.0);

   ofstream out2("Dati2.txt");
   if (!out2.is_open()) {
      cerr << "ERRORE: impossibile aprire il file Dati.txt" << endl; // Controllo apertura file
      return 1;
   }
   out2 << "# step   sqrt(<r^2>)   errore" << endl;


   // ======================= SIMULAZIONE =======================

   for(int iblk = 0; iblk < n_blocks; iblk++) {

      vector<double> block_r2(n_steps, 0.0);

      // Simulazione delle walk nel blocco
      for(int iw = 0; iw < walks_per_block; iw++) {
         SimulateWalk_Continum(rnd, block_r2, n_steps);
      }

      // Media nel blocco + sqrt
      for(int i = 0; i < n_steps; i++) {
         double block_mean = sqrt(block_r2[i] / walks_per_block);

         global_mean[i]  += block_mean;
         global_mean2[i] += block_mean * block_mean;
      }
   }

   // ======================= ANALISI DATI =======================

   for(int i = 0; i < n_steps; i++) {

      double mean = global_mean[i] / n_blocks;
      double mean2 = global_mean2[i] / n_blocks;
      double err = Error(mean, mean2, n_blocks);

      out2 << i+1 << " " << mean << " " << err << endl;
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