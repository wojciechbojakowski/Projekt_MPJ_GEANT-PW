import csv
import matplotlib.pyplot as plt
import os

# ==========================================
# KONFIGURACJA - Zmień tylko tę wartość
# ==========================================
energia_val = "6"  # Wpisz "6", "20", "100" itp.
zrodlo_energii = f"{energia_val}MeV"
materialy = ["G4_W", "G4_Cu", "G4_Al"]
grubosci = [0.5, 1, 2, 5, 10]
promien_rdzenia = 1.0

# Plik referencyjny (z Twojego nowego skryptu Bash)
plik_ref = f"wyniki_BRAK_OSLONY_{zrodlo_energii}_h1_Core_Edep.csv"

# ==========================================
# FUNKCJE POMOCNICZE
# ==========================================
def wczytaj_energie(nazwa_pliku):
    os_y = []
    if not os.path.exists(nazwa_pliku):
        print(f"⚠️  Brak pliku: {nazwa_pliku}")
        return None
    with open(nazwa_pliku, 'r') as plik:
        czytnik = csv.reader(plik, delimiter=',')
        for wiersz in czytnik:
            if not wiersz or wiersz[0].strip().startswith('#'):
                continue
            try:
                os_y.append(float(wiersz[1]))
            except ValueError:
                pass
    return os_y

def formatuj_grubosc(val):
    """Konwertuje 0.5 na 0_5 dla zgodności z plikami Bash"""
    return str(val).replace('.', '_')

# ==========================================
# ANALIZA PROGU 10%
# ==========================================
y_ref = wczytaj_energie(plik_ref)
suma_ref = sum(y_ref) if y_ref else 0
prog_10 = suma_ref * 0.1

print(f"\n=== ANALIZA SKUTECZNOŚCI DLA {zrodlo_energii} ===")
if suma_ref > 0:
    print(f"Depozycja bazowa (bez osłony): {suma_ref:.4f} MeV")
    print(f"Próg 10%: {prog_10:.4f} MeV\n")
else:
    print("❌ Nie znaleziono pliku referencyjnego! Pomijam test 10%.\n")

# ==========================================
# GENEROWANIE WYKRESÓW PUNKTOWYCH
# ==========================================
fig_core, axs_core = plt.subplots(1, 3, figsize=(16, 5), sharey=True)
fig_shield, axs_shield = plt.subplots(1, 3, figsize=(16, 5), sharey=False)

fig_core.suptitle(f"Depozycja w medium - {zrodlo_energii}", fontsize=14, fontweight='bold')
fig_shield.suptitle(f" Depozycja w osłonie - {zrodlo_energii}", fontsize=14, fontweight='bold')

for i, mat in enumerate(materialy):
    ax_c, ax_s = axs_core[i], axs_shield[i]
    ax_c.set_title(f"Osłona: {mat}"); ax_s.set_title(f"Materiał: {mat}")
    ax_c.set_xlabel("X [mm]"); ax_s.set_xlabel("X [mm]")
    if i == 0:
        ax_c.set_ylabel("Energia [MeV]"); ax_s.set_ylabel("Energia [MeV]")

    for gr in grubosci:
        gr_str = formatuj_grubosc(gr)
        p_shield = f"wyniki_{mat}_{zrodlo_energii}_{gr_str}mm_h1_Shield_Edep.csv"
        p_core = f"wyniki_{mat}_{zrodlo_energii}_{gr_str}mm_h1_Core_Edep.csv"

        y_s, y_c = wczytaj_energie(p_shield), wczytaj_energie(p_core)

        if y_s and y_c:
            # Slicing Geant4 bins (under/overflow)
            y_s, y_c = y_s[1:-1], y_c[1:-1]
            R_max = promien_rdzenia + gr
            n_bins = len(y_s)
            x = [-R_max + (k + 0.5) * (2*R_max/n_bins) for k in range(n_bins)]

            # Rysowanie punktów
            ax_s.plot(x, y_s, marker='o', markersize=2, linestyle='none', alpha=0.6, label=f"{gr} mm")
            ax_c.plot(x, y_c, marker='s', markersize=3, linestyle='none', alpha=0.8, label=f"{gr} mm")
            
            # Logika tłumienia 10%
            if suma_ref > 0:
                suma_c = sum(y_c)
                status = "✅ OK" if suma_c < prog_10 else "❌ SŁABO"
                print(f"[{mat}] {gr}mm -> Suma: {suma_c:.4f} MeV | {status}")

    ax_s.legend(); ax_c.legend()
    ax_s.grid(True, linestyle=':', alpha=0.5); ax_c.grid(True, linestyle=':', alpha=0.5)
    ax_c.set_xlim(-1.2, 1.2) # Zoom na rdzeń (trochę szerzej niż 1mm)
    
    # Linie graniczne rdzenia
    for ax in [ax_c, ax_s]:
        ax.axvline(x=-1, color='gray', linestyle='--', linewidth=0.8)
        ax.axvline(x=1, color='gray', linestyle='--', linewidth=0.8)

plt.tight_layout()

# Zapisywanie z dynamiczną nazwą
fig_core.savefig(f"Rysunek_8_Medium_{zrodlo_energii}.png", dpi=300)
fig_shield.savefig(f"Rysunek_9_Oslona_{zrodlo_energii}.png", dpi=300)

print(f"\n✅ Wykresy punktowe gotowe: Rysunek_8_Medium_{zrodlo_energii}.png")
plt.show()