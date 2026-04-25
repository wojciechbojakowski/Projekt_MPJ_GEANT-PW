# Symulacja oddziaływania wiązki elektronów z osłonami światłowodów (GEANT4)

Repozytorium zawiera projekt środowiska **GEANT4** dedykowany analizie skuteczności osłon (**W, Cu, Al**) przed promieniowaniem beta w kontekście ochrony światłowodów. Wszystko opierało się na przykładzie TESTEM2

---

## 🧱 Struktura projektu

```bash
.
├── src/                # Kod źródłowy C++
├── include/            # Pliki nagłówkowe             
├── scripts/            # Skrypty bash i Python
├── build/              # Pliki kompilacji (tworzone lokalnie)
└── README.md
```

---

## 🚀 Jak uruchomić projekt

### 1. Przygotowanie środowiska (sourcing)

Zanim zaczniesz, załaduj biblioteki GEANT4 do powłoki terminala (podmień ścieżkę na swoją):

```bash
source /sciezka/do/twojego/geant4/bin/geant4.sh
```

---

### 2. Budowanie projektu

Standardowy workflow z użyciem CMake:

```bash
mkdir build && cd build
cmake ..
make -j$(nproc)
```

---

### 3. Uruchomienie

#### 🔹 Tryb interaktywny (GUI)

```bash
./TestEm2
```

#### 🔹 Uruchomienie makra (np. wizualizacja)

```bash
./TestEm2 ../vis.mac #u mnie nie działa
```

#### 🔹 Seryjne symulacje (batch)

```bash
bash scripts/run_batch.sh
```

Skrypt automatycznie uruchamia **15 wariantów symulacji**.

---

## 📂 Przewodnik po plikach (gdzie co edytować?)

### 🛠 Geometria i materiały

**Plik:** `src/DetectorConstruction.cc`

* Zmiana promienia rdzenia (`r`) i osłony (`R`) — klasa `G4Tubs`
* Edycja odległości źródła od osłony (domyślnie: **10 mm**)
* Materiały z bazy `G4NistManager`:

  * `G4_W`
  * `G4_Cu`
  * `G4_Al`

---

### 🔫 Generator wiązki

**Plik:** `src/PrimaryGeneratorAction.cc`

* Typ cząstki: domyślnie **elektron (e−)**
* Kierunek wiązki: oś **X**
* Energia wiązki: `SetParticleEnergy()`

---

### ⚛️ Fizyka i procesy

**Plik:** `src/TestEm2.cc`

W funkcji `main()`:

* użyta lista procesów: `G4EmStandardPhysics`

Aktywne procesy:

* jonizacja
* promieniowanie hamowania
* kreacja par

---

### 📊 Zbieranie i zapis danych

#### `src/SteppingAction.cc`

* Segmentacja geometrii wzdłuż osi **X**
* Zliczanie depozycji energii: `GetTotalEnergyDeposit()`

#### `src/RunAction.cc`

* Konfiguracja histogramu:

  * liczba binów
  * zakres osi X
* Eksport danych do **CSV**

---

## 🐍 Analiza danych

Folder `scripts/` zawiera skrypty, który:
- plik `skrypt_run2.sh` zawiera skrypt do uruchamiania wielu symulacji dla danej energii dla różnych materiałów i róźnych grubości i również symulacje bez osłony. 
- skrypty w pythnie wykorzystują matplotlib i wczytują pliki **CSV**
	* Wyznacza próg tłumienia (**10% względem przypadku bez osłony**)
	* Generuje wykresy:

  		* depozycja energii w medium
  		* depozycja energii w osłonie

---

## 📈 Wyniki

### 🔹 Wynik 1

![Wynik 1](docs/results/result1.png)

---

### 🔹 Wynik 2

![Wynik 2](docs/results/result2.png)

---

### 🔹 Wynik 3

![Wynik 3](docs/results/result3.png)

---

## 📝 Uwagi

* Upewnij się, że masz poprawnie skonfigurowane środowisko GEANT4
* Wyniki można rozszerzyć o inne materiały lub energie wiązki
