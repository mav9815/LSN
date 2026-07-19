#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <iomanip>
#include <vector>
#include "DataBlocking.h"
#include "random.h"
using namespace std;

// ======================== PARAMETRI FISICI ========================
struct VMCParams {
   double mu     = 0.8;
   double sigma  = 0.5;
   double step   = 2.3;      // passo Metropolis
   int    N      = 100;      // numero blocchi
   int    M      = 1000;     // passi per blocco
   int    burnin = 200;      // passi di burn-in per ogni valutazione
};

struct SAParams {
   double step_SA   = 0.08;
   int    n_attempts = 10;   // tentativi per ogni beta
   double beta_max  = 1000;
   double beta_step = 10;
};

// ======================= FUNZIONI FISICHE =======================

double potential(double x) {
   return pow(x, 4) - (5.0 / 2.0) * x * x;
}

double psi(double x, double mu, double sigma) {
   double arg1 = -pow(x - mu, 2) / (2.0 * sigma * sigma);
   double arg2 = -pow(x + mu, 2) / (2.0 * sigma * sigma);
   return exp(arg1) + exp(arg2);
}

double psi2(double x, double mu, double sigma) {
   double p = psi(x, mu, sigma);
   return p * p;
}

double local_energy(double x, double mu, double sigma) {
   double sig2 = sigma * sigma;
   double sig4 = sig2 * sig2;
   
   double A = exp(-pow(x - mu, 2) / (2.0 * sig2));
   double B = exp(-pow(x + mu, 2) / (2.0 * sig2));
   
   double wA = pow(x - mu, 2);
   double wB = pow(x + mu, 2);
   
   double kinetic = 1.0 / (2.0 * sig2) - (wA * A + wB * B) / (2.0 * sig4 * (A + B));
   return kinetic + potential(x);
}

// Passo Metropolis
double metro(double x_old, Random& rnd, double step, 
            double mu, double sigma, int& accepted) {
   double x_new = x_old + rnd.Rannyu(-step, step);
   double ratio = psi2(x_new, mu, sigma) / psi2(x_old, mu, sigma);
   
   if (rnd.Rannyu() < min(1.0, ratio)) {
      accepted++;
      return x_new;
   }
   return x_old;
}

// ======================= FUNZIONI AUSILIARIE =======================

Random init_rng(const string& primes_file, const string& seed_file) {
   Random rnd;
   int seed[4];
   int p1, p2;
   
   ifstream Primes(primes_file);
   if (!Primes.is_open()) {
      cerr << "ERRORE: impossibile aprire " << primes_file << endl;
      exit(1);
   }
   Primes >> p1 >> p2;
   Primes.close();
   
   ifstream input(seed_file);
   if (!input.is_open()) {
      cerr << "ERRORE: impossibile aprire " << seed_file << endl;
      exit(1);
   }
   
   string property;
   while (!input.eof()) {
      input >> property;
      if (property == "RANDOMSEED") {
         input >> seed[0] >> seed[1] >> seed[2] >> seed[3];
         rnd.SetRandom(seed, p1, p2);
      }
   }
   input.close();
   
   return rnd;
}

// Adatta il passo Metropolis per mantenere ~50% accettanza
// (da usare durante il burn-in iniziale)
void adapt_step(double& step, int accepted, int total, 
               double target_rate = 0.5, double factor = 1.02) {
   double rate = double(accepted) / double(total);
   if (rate > target_rate) {
      step *= factor;
   } else {
      step /= factor;
   }
}

// ======================= COMPUTE_ENERGY =======================
// Valuta <E> con una catena indipendente (catena di valutazione).
// Questo evita bias legati al burn-in insufficiente nei parametri proposti.

double compute_energy(double x_start, Random& rnd,
                     double mu, double sigma,
                     const VMCParams& params) {
   double x = x_start;
   int accepted = 0;
   
   // Burn-in
   for (int m = 0; m < params.burnin; ++m) {
      x = metro(x, rnd, params.step, mu, sigma, accepted);
   }
   
   DataBlocking db;
   for (int blk = 1; blk <= params.N; ++blk) {
      accepted = 0;
      db.ResetBlock();
      
      for (int m = 0; m < params.M; ++m) {
         x = metro(x, rnd, params.step, mu, sigma, accepted);
         db.Add(local_energy(x, mu, sigma));
      }
      db.Compute_Glob_Ave();
   }
   
   return db.Get_Glob_ave();
}

// ======================= SIMULATED ANNEALING =======================

pair<double, double> simulated_annealing(Random& rnd,
                                       double& mu_init, double& sigma_init,
                                       const VMCParams& vmc_params,
                                       const SAParams& sa_params,
                                       ofstream* out_file = nullptr) {
   double mu     = mu_init;
   double sigma  = sigma_init;
   double x_current = 0.8;  // posizione iniziale
   
   // Burn-in iniziale con i parametri di partenza
   int dummy = 0;
   for (int m = 0; m < 2000; ++m) {
      x_current = metro(x_current, rnd, vmc_params.step, mu, sigma, dummy);
   }
   
   // Valuta energia iniziale
   double E_current = compute_energy(x_current, rnd, mu, sigma, vmc_params);
   // nota che x_current non viene passato come riferimento. Le catene SA e VMC sono slegate: solo VMC parte da x_current

   double step_SA  = sa_params.step_SA;
   
   // Loop di temperatura
   for (double beta = 1.0; beta <= sa_params.beta_max; beta += sa_params.beta_step) {
      int accepted_SA = 0;
      
      // Tentativi a questa temperatura
      for (int tent = 1; tent <= sa_params.n_attempts; ++tent) {

         double mu_new = mu + rnd.Rannyu(-step_SA, step_SA);
         double sigma_new = sigma + rnd.Rannyu(-step_SA, step_SA);
         
         // Mantieni i parametri positivi
         while (sigma_new <= 0.0) sigma_new = sigma + rnd.Rannyu(-step_SA, step_SA);
         while (mu_new <= 0.0) mu_new = mu + rnd.Rannyu(-step_SA, step_SA);
         
         //double x_eval = 1.0;  // punto di partenza per la catena di valutazione
         double E_new = compute_energy(x_current, rnd, mu_new, sigma_new, vmc_params);
         
         // Test di accettanza Metropolis
         double delta_E = E_new - E_current;
         double ratio = exp(-beta * delta_E);
         bool accept = (rnd.Rannyu() < min(1.0, ratio));
         
         if (accept) {
               mu = mu_new;
               sigma = sigma_new;
               E_current = E_new;
               accepted_SA++;
         }
         
         if (out_file) {
               *out_file << fixed << setprecision(2) << beta
                        << setw(6) << tent
                        << setw(12) << setprecision(6) << mu
                        << setw(12) << sigma
                        << setw(16) << E_current
                        << setw(12) << setprecision(6) 
                        << (accept ? 1 : 0)
                        << setw(10) << step_SA << endl;
         }
      }
      
      // Adatta lo step SA in base al tasso di accettanza
      if (accepted_SA < 3) step_SA /= 1.2;
   }
   
   mu_init = mu;
   sigma_init = sigma;
   return {mu, sigma};
}

// ======================= FINAL VMC RUN =======================
// Run finale di VMC con parametri ottimizzati.
// Calcola energia, istogramma della probabilità, statistiche.
void final_vmc_run(double mu, double sigma, Random& rnd,
                  const VMCParams& params) {
   double x = 1.0;
   int dummy = 0;
   
   // Burn-in iniziale
   for (int m = 0; m < 2000; ++m) {
      x = metro(x, rnd, params.step, mu, sigma, dummy);
   }
   
   // Setup istogramma
   const double x_min = -3.0;
   const double x_max = 3.0;
   const int n_bins   = 100;
   const double bin_size = (x_max - x_min) / n_bins;
   vector<HistogramBlocking> histogram(n_bins);
   
   // File output
   ofstream out_energy("Dati.txt");
   if (!out_energy.is_open()) {
      cerr << "ERRORE: impossibile aprire Dati.txt" << endl;
      return;
   }
   out_energy << "# blocco   media_locale   media_cumulativa   errore" << endl;
   
   // Run di misura
   DataBlocking db;
   double total_accept = 0.0;
   
   for (int blk = 1; blk <= params.N; ++blk) {
      db.ResetBlock();
      for (int i = 0; i < n_bins; ++i) {
         histogram[i].ResetBlock();
      }
      
      int accepted = 0;
      for (int m = 0; m < params.M; ++m) {
         x = metro(x, rnd, params.step, mu, sigma, accepted);
         
         // Riempi istogramma
         int bin = int((x - x_min) / bin_size);
         if (bin >= 0 && bin < n_bins) {
               histogram[bin].Add(1);
         }
         
         // Accumula energia
         db.Add(local_energy(x, mu, sigma));
      }
      
      db.Compute_Glob_Ave();
      for (int i = 0; i < n_bins; ++i) {
         histogram[i].Compute_Glob_Ave();
      }
      total_accept += accepted;
      
      out_energy << setw(8)  << blk
                  << setw(14) << db.Get_Block_ave()
                  << setw(18) << db.Get_Glob_ave()
                  << setw(14) << db.Get_Error() << endl;
   }
   out_energy.close();
   
   // Stampa accettanza
   double global_accept = total_accept / (params.N * params.M);
   cout << "Accettanza globale: " << fixed << setprecision(2) 
      << global_accept * 100.0 << "%" << endl;
   cout << "Energia finale: " << db.Get_Glob_ave() << " +/- " 
      << db.Get_Error() << endl;
   
   // Scrivi istogramma (normalizzato)
   ofstream out_psi2("psi_2.txt");
   if (!out_psi2.is_open()) {
      cerr << "ERRORE: impossibile aprire psi_2.txt" << endl;
      return;
   }
   out_psi2 << "# x_center   psi2_normalized" << endl;
   for (int i = 0; i < n_bins; ++i) {
      double x_center = x_min + (i + 0.5) * bin_size;
      double psi2_norm = histogram[i].Get_Glob_ave() / double(params.M);
      out_psi2 << setw(14) << setprecision(6) << x_center
               << setw(18) << psi2_norm << endl;
   }
   out_psi2.close();
}

// ======================= MAIN =======================
int main(int argc, char* argv[]) {
   // Inizializza RNG
   Random rnd = init_rng("Primes", "seed.in");
   
   // Parametri VMC
   VMCParams vmc_params;
   vmc_params.mu    = 0.8;
   vmc_params.sigma = 0.5;
   vmc_params.step  = 2.3;
   vmc_params.N     = 100;
   vmc_params.M     = 1000;
   vmc_params.burnin = 200;
   
   // Parametri Simulated Annealing
   SAParams sa_params;
   sa_params.step_SA   = 0.08;
   sa_params.n_attempts = 10;
   sa_params.beta_max  = 1000;
   sa_params.beta_step = 10;
   
   // Apri file di output per SA
   ofstream out_sa("Dati2.txt");
   if (!out_sa.is_open()) {
      cerr << "ERRORE: impossibile aprire Dati2.txt" << endl;
      return 1;
   }
   out_sa << "# beta   tent   mu   sigma   energia   accept   step_SA" << endl;
   cout << "--- Inizio Simulated Annealing ---" << endl;
   double mu_opt = vmc_params.mu;
   double sigma_opt = vmc_params.sigma;
   simulated_annealing(rnd, mu_opt, sigma_opt, vmc_params, sa_params, &out_sa);
   out_sa.close();
   
   cout << "Parametri ottimali trovati:" << endl;
   cout << "  mu    = " << fixed << setprecision(6) << mu_opt << endl;
   cout << "  sigma = " << setprecision(6) << sigma_opt << endl;
   
   cout << "\n--- Inizio VMC finale ---" << endl;
   VMCParams vmc_final;
   vmc_final.mu    = mu_opt;
   vmc_final.sigma = sigma_opt;
   vmc_final.step  = 2.2;
   vmc_final.N     = 1000;
   vmc_final.M     = 10000;
   vmc_final.burnin = 200;
   
   final_vmc_run(vmc_final.mu, vmc_final.sigma, rnd, vmc_final);
   
   rnd.SaveSeed();
   cout << "\nSimulazione completata." << endl;
   
   return 0;
}