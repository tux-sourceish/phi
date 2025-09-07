# Phi-Rechner

Dieses Projekt enthält zwei kleine C++ Programme zur Berechnung der Zahl Phi (des goldenen Schnitts) mit hoher Präzision.

## Dateien

*   `phi.cpp`: Ein einfaches Programm, das Phi auf eine angegebene Anzahl von Nachkommastellen berechnet.
*   `phibereich.cpp`: Ein erweitertes Programm, das entweder Phi auf eine angegebene Anzahl von Nachkommastellen berechnet, einen bestimmten Bereich von Nachkommastellen ausgibt oder die Nachkommastellen mit einer Verzögerung "streamt".

## Voraussetzungen

Um die Programme zu kompilieren, benötigen Sie `g++` und die Entwicklungsbibliotheken für Boost und GMP. Sie können diese auf Debian/Ubuntu-basierten Systemen wie folgt installieren:

```bash
sudo apt-get update
sudo apt-get install -y g++ libboost-all-dev libgmp-dev
```

## Kompilierung

Führen Sie die folgenden Befehle aus, um die Programme zu kompilieren. Die Verwendung von `-std=c++11` (oder neuer) wird empfohlen.

**phi:**
```bash
g++ -std=c++11 -o phi phi.cpp -lgmp
```

**phibereich:**
```bash
g++ -std=c++11 -o phibereich phibereich.cpp -lboost_system -lboost_thread -lgmp -pthread
```

## Benutzung

### phi

```bash
# Beispiel: Phi mit 100 Nachkommastellen berechnen
./phi 100
```

### phibereich

```bash
# Modus 1: Gesamte Zahl mit N Nachkommastellen ausgeben
./phibereich 100

# Modus 2: Einen Bereich von Nachkommastellen ausgeben (z.B. von Stelle 50 bis 100)
./phibereich 50 100

# Modus 3: Die Nachkommastellen einzeln ausgeben ("streamen")
./phibereich -c 100
```
