# Laboratorio di Simulazione numerica

Questa repository contiene gli esericizio svolti del corso di *Laboratorio di Simulazione Numerica* presso l'Università degli studi di Milano.

## Struttura della repository
La repository è organizzata in cartelle:
```text
Esercizio_01/
Esercizio_02/
...
Esercizio_10/
Notebook risultati
```
La cartelle `Notebook risultati` contiene tutti i notebook commentati con l'analisi dei risultati 
delle esercitazioni, mentre le cartelle `Esercizio_XX` contengono il codice C++,
i file di input e quelli di output, oltre ad eventuali script python per lanciare alcune simulazioni in modo automatico.

Le cartelle `Esercizio_XX` contengono in genere delle sottocartelle rispettive ai singoli moduli dell'esercitazione e al tipo di file che contengono:
ad esempio
```text
Esercizio_4/
    Esercizio_4.1/
        SOURCE/
        INPUT/
        OUTPUT/
        ARCHIVE/
    Esercizio_4.2/
        ...
```
- SOURCE/ - file C++ per la simulazione e alcuni script python per il lancio delle simulazioni
- INPUT/ - file di testo (.dat .txt .xyz) che contengono le configurazioni e i parametri di input delle simulazioni
- OUTPUT/ - file di testo (.dat .txt .xyz) che contengono le configurazioni finali e i risultati grezzi delle simulazioni
- ARCHIVE/ - archivio in cui sono stati salvati i risultati (in genere la simulazione non modifica il contenuto della cartella ARCHIVE)
