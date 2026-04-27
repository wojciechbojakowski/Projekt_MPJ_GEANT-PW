#!/bin/bash

# --- USTAW SWOJE PARAMETRY ---
ENERGIA="100"
ZDARZENIA=5000
GRUBOSCI=("5" "10" "20" "50" "100")  
MATERIALY=("G4_W" "G4_Cu" "G4_Al")

# =====================================================================
# 1. RUN BAZOWY (BRAK OSŁONY - MATERIAŁ POWIETRZE)
# =====================================================================
echo "Uruchamiam symulacje BAZOWA (brak oslony)..."
NAZWA_BAZOWA="wyniki_BRAK_OSLONY_${ENERGIA}MeV"
MAC_FILE="temp_run.mac"

echo "/control/verbose 0" > $MAC_FILE
echo "/run/verbose 0" >> $MAC_FILE
echo "/oslona/setMaterial G4_AIR" >> $MAC_FILE
echo "/oslona/setThickness 1 mm" >> $MAC_FILE # Grubość nieistotna dla powietrza
echo "/run/initialize" >> $MAC_FILE
echo "/gun/particle e-" >> $MAC_FILE
echo "/gun/energy $ENERGIA MeV" >> $MAC_FILE
echo "/analysis/setFileName $NAZWA_BAZOWA" >> $MAC_FILE
echo "/run/beamOn $ZDARZENIA" >> $MAC_FILE

./../build/TestEm2 $MAC_FILE
echo "Otrzymano plik referencyjny: $NAZWA_BAZOWA"

# =====================================================================
# 2. SYMULACJE SERYJNE DLA MATERIAŁÓW I GRUBOŚCI
# =====================================================================
echo "Rozpoczynam symulacje seryjne dla materialow..."

for MAT in "${MATERIALY[@]}"; do
    for GRUBOSC in "${GRUBOSCI[@]}"; do
        
        # Tworzenie bezpiecznej nazwy (zamieniamy kropke na podkreślnik w nazwie pliku, jesli 0.5 sprawia problem)
        GR_NAZWA=$(echo $GRUBOSC | sed 's/\./_/')
        NAZWA_PLIKU="wyniki_${MAT}_${ENERGIA}MeV_${GR_NAZWA}mm"
        
        echo "---------------------------------------------------"
        echo "Uruchamiam: Material=$MAT, Grubosc=$GRUBOSC mm"

        echo "/control/verbose 0" > $MAC_FILE
        echo "/run/verbose 0" >> $MAC_FILE
        echo "/oslona/setMaterial $MAT" >> $MAC_FILE
        echo "/oslona/setThickness $GRUBOSC mm" >> $MAC_FILE
        echo "/run/initialize" >> $MAC_FILE
        echo "/gun/particle e-" >> $MAC_FILE
        echo "/gun/energy $ENERGIA MeV" >> $MAC_FILE
        echo "/analysis/setFileName $NAZWA_PLIKU" >> $MAC_FILE
        echo "/run/beamOn $ZDARZENIA" >> $MAC_FILE

        ./../build/TestEm2 $MAC_FILE
    done
done

echo "Wszystkie symulacje zakonczone! Masz 15 plików z osłonami + 1 referencyjny."
