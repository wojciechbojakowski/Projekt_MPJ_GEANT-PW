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
/// \file RunAction.cc
/// \brief Implementation of the fAnalysisManager::RunAction class

#include "RunAction.hh"
#include "DetectorConstruction.hh"
#include "PrimaryGeneratorAction.hh"

#include "G4Run.hh"
#include "G4RunManager.hh"
#include "G4SystemOfUnits.hh"
#include "G4AnalysisManager.hh"

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

RunAction::RunAction(DetectorConstruction* det, PrimaryGeneratorAction* kin) 
  : fDet(det), fKin(kin)
{
  auto analysisManager = G4AnalysisManager::Instance();
  
  // Zmieniamy na CSV, zeby prosto robic wykresy w Pythonie/Excelu
  analysisManager->SetDefaultFileType("csv"); 
  analysisManager->SetVerboseLevel(1);
  
  // Nazwa domyslna, mozesz ja zmieniac w pliku .mac komenda np. /analysis/setFileName wyniki_W_20MeV
  analysisManager->SetFileName("depozycja_energii"); 
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

RunAction::~RunAction()
{
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void RunAction::BookHisto()
{
  auto analysisManager = G4AnalysisManager::Instance();
  analysisManager->OpenFile();

  // Pobieramy rozmiar układu, aby dopasować szerokość histogramów
  G4double R = fDet->GetOuterRadius();
  G4double xMin = -R;
  G4double xMax = R;
  G4int nBins = 200; // Liczba przedzialow (binow) - im wiecej, tym wieksza rozdzielczosc, ale z poszanowaniem statystyki zdarzen

  analysisManager->SetFirstHistoId(1);
  
  // Histogram ID 1: Depozycja w osłonie (Shield)
  analysisManager->CreateH1("Shield_Edep", "Depozycja w oslonie (Shield); Pozycja X [mm]; Zdeponowana Energia [MeV]", nBins, xMin, xMax);
  
  // Histogram ID 2: Depozycja w medium (Core)
  analysisManager->CreateH1("Core_Edep", "Depozycja w medium (Core); Pozycja X [mm]; Zdeponowana Energia [MeV]", nBins, xMin, xMax);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void RunAction::BeginOfRunAction(const G4Run*)
{
  // Inicjalizacja histogramów na początku każdego "runu"
  BookHisto();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void RunAction::EndOfRunAction(const G4Run*)
{
  auto analysisManager = G4AnalysisManager::Instance();
  
  // Zapis wyników i zamknięcie pliku
  analysisManager->Write();
  analysisManager->CloseFile();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......