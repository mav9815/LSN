#include <cmath>

class DataBlocking {
private:
    double block_ave   = 0.0;
    int    data_counter  = 0;
    int    block_counter = 0;
    double sum_ave  = 0.0;
    double sum_ave2 = 0.0;

public:
    DataBlocking() = default;

    void Add(double x) {
        block_ave += x;
        data_counter++;
    }

    // Chiude il blocco corrente e aggiorna le statistiche globali.
    void Compute_Glob_Ave() {
        if (data_counter == 0) return;          // evita divisione per zero
        block_ave /= double(data_counter);

        block_counter++;
        sum_ave  += (block_ave           - sum_ave)  / double(block_counter);
        sum_ave2 += (block_ave*block_ave - sum_ave2) / double(block_counter);

        // Resetta il blocco automaticamente
        block_ave    = 0.0;
        data_counter = 0;
    }

    double Get_Glob_ave() const { return sum_ave; }
    double Get_Block_ave() const { return block_ave; }   // utile solo PRIMA di Compute_Glob_Ave

    // Resetta tutto (incluso block_counter — BUG FIX 2).
    void Reset() {
        data_counter  = 0;
        block_counter = 0;     
        sum_ave       = 0.0;
        sum_ave2      = 0.0;
        block_ave     = 0.0;
    }

    void ResetBlock() {
        data_counter = 0;
        block_ave    = 0.0;
    }


    double Get_Error() const {
        if (block_counter < 2) return 0.0;
        double var = sum_ave2 - sum_ave * sum_ave;
        if (var < 0.0) var = 0.0;              
        return std::sqrt(var / double(block_counter - 1));
    }
};


class HistogramBlocking {
private:
    double block_count  = 0.0;
    double sum_count    = 0.0;
    double sum_count2   = 0.0;
    int    block_counter = 0;

public:
    HistogramBlocking() = default;

    void Add(int x) { block_count += x; }

    void Compute_Glob_Ave() {
        block_counter++;
        sum_count  += block_count;
        sum_count2 += block_count * block_count;
        block_count = 0.0;   // resetta il bin del blocco corrente
    }

    // Restituisce la media per blocco.
    double Get_Glob_ave() const {
        if (block_counter == 0) return 0.0;
        return sum_count / double(block_counter);
    }

    double Get_Error() const {
        if (block_counter < 2) return 0.0;
        double mean  = sum_count  / double(block_counter);
        double mean2 = sum_count2 / double(block_counter);
        double var   = mean2 - mean * mean;
        if (var < 0.0) var = 0.0;
        return std::sqrt(var / double(block_counter - 1));
    }

    void ResetBlock() { block_count = 0.0; }

    void Reset() {
        block_count   = 0.0;
        sum_count     = 0.0;
        sum_count2    = 0.0;
        block_counter = 0;
    }
};