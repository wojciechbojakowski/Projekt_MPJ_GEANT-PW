//
// ********************************************************************
// * License and Disclaimer                                           *
// *                                                                  *
// * The  Geant4 software  is  copyright of the Copyright Holders  of *
// * the Geant4 Collaboration.  It is provided  under  the terms  and *
// * conditions of the Geant4 Software License,  included in the file *
// * LICENSE and available at  http://cern.ch/geant4/license .  These *
// * include a list of copyright holders.                             *
// *                                                                  *
// * Neither the authors of this software system, nor their employing *
// * institutes,nor the agencies providing financial support for this *
// * work  make  any representation or  warranty, express or implied, *
// * regarding  this  software system or assume any liability for its *
// * use.  Please see the license in the file  LICENSE  and URL above *
// * for the full disclaimer and the limitation of liability.         *
// *                                                                  *
// * This  code  implementation is the result of  the  scientific and *
// * technical work of the GEANT4 collaboration.                      *
// * By using,  copying,  modifying or  distributing the software (or *
// * any work based  on the software)  you  agree  to acknowledge its *
// * use  in  resulting  scientific  publications,  and indicate your *
// * acceptance of all terms of the Geant4 Software license.          *
// ********************************************************************
//
/// \file SteppingAction.cc
/// \brief Implementation of the SteppingAction class

#include "SteppingAction.hh"
#include "DetectorConstruction.hh"

#include "G4Step.hh"
#include "G4AnalysisManager.hh"
#include "G4LogicalVolume.hh"
#include "G4SystemOfUnits.hh"

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

SteppingAction::SteppingAction(DetectorConstruction* det) : fDetector(det) {}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void SteppingAction::UserSteppingAction(const G4Step* step)
{
    // 1. Pobieramy depozycje energii z biezacego kroku
    G4double edep = step->GetTotalEnergyDeposit();
    
    // Jesli czastka nic nie zdeponowala (np. po prostu leci), przerywamy zeby oszczedzac czas
    if (edep <= 0.) return;

    // 2. Pobieramy pozycje na osi X (głębokość transportu)
    G4double x = step->GetPreStepPoint()->GetPosition().x();

    // 3. Sprawdzamy, w jakiej objętości logicznej aktualnie się znajdujemy
    G4LogicalVolume* volume = step->GetPreStepPoint()->GetTouchableHandle()->GetVolume()->GetLogicalVolume();
    G4String volumeName = volume->GetName();

    // 4. Inicjalizacja menedżera analizy
    auto analysisManager = G4AnalysisManager::Instance();

    // 5. Rozdzielenie energii do odpowiednich histogramów
    // W RunAction.cc zdefiniowaliśmy: ID 1 -> Shield, ID 2 -> Core
    if (volumeName == "Shield") {
        // Dodajemy zdeponowaną energię do histogramu osłony na odpowiedniej głębokości X
        analysisManager->FillH1(1, x, edep);
    } 
    else if (volumeName == "Core") {
        // Dodajemy zdeponowaną energię do histogramu rdzenia na odpowiedniej głębokości X
        analysisManager->FillH1(2, x, edep);
    }
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......