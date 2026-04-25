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
/// \file DetectorConstruction.hh
/// \brief Definition of the DetectorConstruction class

#ifndef DetectorConstruction_h
#define DetectorConstruction_h 1

#include "G4Material.hh"
#include "G4ThreeVector.hh"
#include "G4VPhysicalVolume.hh"
#include "G4VUserDetectorConstruction.hh"
#include "globals.hh"
#include "G4Threading.hh"

class G4Tubs;
class G4LogicalVolume;
class DetectorMessenger;
class G4GlobalMagFieldMessenger;

const G4int kMaxBin = 500;

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

class DetectorConstruction : public G4VUserDetectorConstruction
{
  public:
    DetectorConstruction();
    ~DetectorConstruction() override;

  public:
    void SetMaterial(const G4String&);
    void SetLBining(const G4ThreeVector&);
    void SetRBining(const G4ThreeVector&);

    G4VPhysicalVolume* Construct() override;

    void ConstructSDandField() override;

    // Metody dodane na potrzeby zadania (zmiana materiału i grubości z makra)
    void SetShieldMaterial(const G4String& matName); 
    void SetShieldThickness(G4double val);           
    void SetCoreRadius(G4double val);                

    // ZACHOWANE Z TESTEM2 - zapobiegają błędom kompilacji w RunAction/SteppingAction
    const G4VPhysicalVolume* GetEcal() const { return fPhysiEcal; };
    const G4Material* GetMaterial() const { return fMaterial; };

    G4int GetnLtot() const { return fNLtot; };
    G4int GetnRtot() const { return fNRtot; };
    G4double GetdLradl() const { return fDLradl; };
    G4double GetdRradl() const { return fDRradl; };
    G4double GetdLlength() const { return fDLlength; };
    G4double GetdRlength() const { return fDRlength; };
    G4double GetfullLength() const { return fEcalLength; };
    G4double GetfullRadius() const { return fEcalRadius; };

    // NOWE GETTERY - niezbędne dla PrimaryGeneratorAction
    G4double GetCoreRadius() const { return fRadiusCore; }
    G4double GetShieldThickness() const { return fThicknessShield; }
    G4double GetOuterRadius() const { return fRadiusCore + fThicknessShield; }
    
    // Getter dla osi Z (żeby wiedzieć, na jakiej głębokości jesteśmy)
    G4double GetHz() const { return fHz; }

  private:
    void DefineMaterials();
    void UpdateParameters();

    // Wymiary z zadania
    G4double fRadiusCore;      
    G4double fThicknessShield; 
    G4double fHz;              

    // Materiały z zadania
    G4Material* fCoreMat;      
    G4Material* fShieldMat;    

    // Bryły logiczne i fizyczne z zadania
    G4Tubs* fSolidCore = nullptr;
    G4Tubs* fSolidShield = nullptr;
    G4LogicalVolume* fLogicCore = nullptr;
    G4LogicalVolume* fLogicShield = nullptr;

    // Parametry biningowania zachowane z TestEm2
    G4int fNLtot = 40, fNRtot = 50;  
    G4double fDLradl = 0.5, fDRradl = 0.1;  
    G4double fDLlength = 0., fDRlength = 0.;  

    G4Material* fMaterial = nullptr;  

    G4double fEcalLength = 0.;  
    G4double fEcalRadius = 0.;  

    // Puste wskaźniki dla Ecal, by TestEm2 "myślał", że jest ok
    G4Tubs* fSolidEcal = nullptr;  
    G4LogicalVolume* fLogicEcal = nullptr;  
    G4VPhysicalVolume* fPhysiEcal = nullptr;  

    DetectorMessenger* fDetectorMessenger = nullptr;  

    static G4ThreadLocal G4GlobalMagFieldMessenger* fMagFieldMessenger;
};

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
#endif
