#!/bin/bash

# --- USTAW SWOJE PARAMETRY ZGODNIE Z WARIANTEM (A-F) ---
ENERGIA="6"                # np. 20 (bez wpisywania MeV)
ZDARZENIA=15000             # Liczba zdarzeń (np. 10000 dla wariantu C)
GRUBOSCI=(0.5 1 2 5 10)      # Grubości oddzielone spacją (np. dla wariantu C)

# --- ---
MATERIALY=("G4_W" "G4_Cu" "G4_Al")

echo "Rozpoczynam symulacje seryjne..."

for MAT in "${MATERIALY[@]}"; do
    for GRUBOSC in "${GRUBOSCI[@]}"; do
        
        # Tworzenie nazwy pliku wyjściowego
        NAZWA_PLIKU="wyniki_${MAT}_${ENERGIA}MeV_${GRUBOSC}mm"
        MAC_FILE="temp_run.mac"

        # Zapisywanie poleceń do pliku makra
        echo "/control/verbose 0" > $MAC_FILE
        echo "/run/verbose 0" >> $MAC_FILE
        echo "/tracking/verbose 0" >> $MAC_FILE
        echo "/oslona/setMaterial $MAT" >> $MAC_FILE
        echo "/oslona/setThickness $GRUBOSC mm" >> $MAC_FILE
     
        echo "/run/initialize" >> $MAC_FILE
        
        echo "/gun/particle e-" >> $MAC_FILE
        echo "/gun/energy $ENERGIA MeV" >> $MAC_FILE
        echo "/analysis/setFileName $NAZWA_PLIKU" >> $MAC_FILE
        echo "/run/beamOn $ZDARZENIA" >> $MAC_FILE

        echo "---------------------------------------------------"
        echo "Uruchamiam: Material=$MAT, Grubosc=$GRUBOSC mm, Energia=$ENERGIA MeV"
        
        # Uruchomienie GEANT4 z wygenerowanym makrem
        ./../build/TestEm2 $MAC_FILE

    done
done

echo "Wszystkie 15 symulacji zakonczone pomyslnie! Pliki CSV gotowe do analizy."
