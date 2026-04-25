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
/// \file DetectorMessenger.cc
/// \brief Implementation of the DetectorMessenger class

#include "DetectorMessenger.hh"
#include "DetectorConstruction.hh"

#include "G4UIdirectory.hh"
#include "G4UIcmdWithAString.hh"
#include "G4UIcmdWithADoubleAndUnit.hh"

DetectorMessenger::DetectorMessenger(DetectorConstruction* Det)
 : G4UImessenger(), fDetector(Det)
{
  // Tworzymy główny katalog dla naszych komend w makrze
  fOslonaDir = new G4UIdirectory("/oslona/");
  fOslonaDir->SetGuidance("Kontrola parametrow oslony ze skryptu makra.");

  // Komenda do zmiany materiału (np. /oslona/setMaterial G4_W)
  fMaterCmd = new G4UIcmdWithAString("/oslona/setMaterial", this);
  fMaterCmd->SetGuidance("Wybierz material oslony (np. G4_W, G4_Cu, G4_Al).");
  fMaterCmd->SetParameterName("choice", false);
  fMaterCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

  // Komenda do zmiany grubości (np. /oslona/setThickness 10 mm)
  fThickCmd = new G4UIcmdWithADoubleAndUnit("/oslona/setThickness", this);
  fThickCmd->SetGuidance("Ustaw grubosc oslony.");
  fThickCmd->SetParameterName("Size", false);
  fThickCmd->SetRange("Size>0.");
  fThickCmd->SetUnitCategory("Length");
  fThickCmd->AvailableForStates(G4State_PreInit, G4State_Idle);
}

DetectorMessenger::~DetectorMessenger()
{
  delete fMaterCmd;
  delete fThickCmd;
  delete fOslonaDir;
}

void DetectorMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{
  // Przekazanie wartości z makra do funkcji w DetectorConstruction
  if( command == fMaterCmd ) {
    fDetector->SetShieldMaterial(newValue);
  }
  
  if( command == fThickCmd ) {
    fDetector->SetShieldThickness(fThickCmd->GetNewDoubleValue(newValue));
  }
}