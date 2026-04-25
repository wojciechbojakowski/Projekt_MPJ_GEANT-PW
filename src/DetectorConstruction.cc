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
/// \file DetectorConstruction.cc
/// \brief Implementation of the DetectorConstruction class

#include "DetectorConstruction.hh"
#include "DetectorMessenger.hh"
#include "G4AutoDelete.hh"
#include "G4GlobalMagFieldMessenger.hh"
#include "G4LogicalVolume.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4NistManager.hh"
#include "G4PVPlacement.hh"
#include "G4PhysicalVolumeStore.hh"
#include "G4RunManager.hh"
#include "G4SolidStore.hh"
#include "G4SystemOfUnits.hh"
#include "G4Tubs.hh"
#include "G4Box.hh"

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4ThreadLocal
G4GlobalMagFieldMessenger* DetectorConstruction::fMagFieldMessenger = nullptr;

// Poprawione wymiary: r = 1mm, hz = 150mm
DetectorConstruction::DetectorConstruction()
 : fRadiusCore(1.*mm), fThicknessShield(5.*mm), fHz(150.*mm) 
{
  DefineMaterials();
  fDetectorMessenger = new DetectorMessenger(this);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

DetectorConstruction::~DetectorConstruction()
{
  delete fDetectorMessenger;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorConstruction::DefineMaterials()
{
  G4NistManager* nist = G4NistManager::Instance();
  
  // Wczytanie materiałów potrzebnych w zadaniu
  nist->FindOrBuildMaterial("G4_AIR");
  nist->FindOrBuildMaterial("G4_Al");
  nist->FindOrBuildMaterial("G4_Cu");
  nist->FindOrBuildMaterial("G4_W");

  // Domyślne przypisanie
  fShieldMat = nist->FindOrBuildMaterial("G4_Al");
  fCoreMat = nist->FindOrBuildMaterial("G4_AIR");  
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4VPhysicalVolume* DetectorConstruction::Construct()
{
  // Objętość świata powiększona odpowiednio, by pomieścić kaskadę
  G4double worldSize = 2.0 * fHz + 100.*mm; // Zapas na długości
  G4double worldSizeXY = 5.0 * (fRadiusCore + fThicknessShield + 10.*mm); 

  G4Box* solidWorld = new G4Box("World", worldSizeXY, worldSizeXY, worldSize);
  G4LogicalVolume* logicWorld = new G4LogicalVolume(solidWorld, G4NistManager::Instance()->FindOrBuildMaterial("G4_AIR"), "World");
  G4VPhysicalVolume* physiWorld = new G4PVPlacement(0, G4ThreeVector(), logicWorld, "World", 0, false, 0);

  // 1. Core - Medium transmisyjne (cylinder wewnętrzny)
  fSolidCore = new G4Tubs("Core", 0, fRadiusCore, fHz, 0, 360*deg);
  fLogicCore = new G4LogicalVolume(fSolidCore, fCoreMat, "Core");
  new G4PVPlacement(0, G4ThreeVector(), fLogicCore, "Core", logicWorld, false, 0);

  // 2. Shield - Osłona (warstwa cylindryczna) 
  G4double R = fRadiusCore + fThicknessShield; 
  fSolidShield = new G4Tubs("Shield", fRadiusCore, R, fHz, 0, 360*deg);
  fLogicShield = new G4LogicalVolume(fSolidShield, fShieldMat, "Shield");
  new G4PVPlacement(0, G4ThreeVector(), fLogicShield, "Shield", logicWorld, false, 0);

  return physiWorld;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorConstruction::ConstructSDandField()
{
  G4ThreeVector fieldValue = G4ThreeVector();
  fMagFieldMessenger = new G4GlobalMagFieldMessenger(fieldValue);
  fMagFieldMessenger->SetVerboseLevel(1);
  G4AutoDelete::Register(fMagFieldMessenger);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorConstruction::SetShieldMaterial(const G4String& matName)
{
  G4Material* pMaterial = G4NistManager::Instance()->FindOrBuildMaterial(matName);
  if (pMaterial) {
    fShieldMat = pMaterial;
    if (fLogicShield) fLogicShield->SetMaterial(fShieldMat);
    G4RunManager::GetRunManager()->PhysicsHasBeenModified();
  } else {
    G4cout << "UWAGA: Material " << matName << " nie zostal znaleziony!" << G4endl;
  }
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorConstruction::SetShieldThickness(G4double val)
{
  fThicknessShield = val;
  G4RunManager::GetRunManager()->ReinitializeGeometry();
}