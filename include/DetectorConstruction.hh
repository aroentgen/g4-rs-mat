#pragma once

#include "G4VUserDetectorConstruction.hh"
#include "G4Material.hh"
#include "G4LogicalVolume.hh"
#include "G4VPhysicalVolume.hh"
#include "G4Box.hh"
#include "G4RunManager.hh"
#include "globals.hh"

namespace rs_mat
{

    class DetectorMessenger;

    class DetectorConstruction : public G4VUserDetectorConstruction
    {
    public:
        DetectorConstruction();
        ~DetectorConstruction() override;

        G4VPhysicalVolume* Construct() override;
        void ConstructSDandField() override;
        void ReinitializeMaterial();

        // getters 
        G4double GetShieldThickness() const { return shieldThickness; }
        G4double GetFillerFraction()  const { return fillerFraction; }
        G4double GetMaterialDensity() const { return GetNewDensity(fillerFraction); }
        const G4Material* GetShieldMaterial()  const { return shieldMaterial; }
        G4LogicalVolume* GetShieldLogic() const { return shieldLogic; }

        // setters
        void SetFillerFraction(G4double f);
        void SetShieldThickness(G4double t);

    private:
        // initialization 
        G4Box* shieldSolid = nullptr;
        G4LogicalVolume* shieldLogic = nullptr;
        G4LogicalVolume* detLogic = nullptr;
        G4VPhysicalVolume* col1Phys = nullptr;
        G4VPhysicalVolume* col2Phys = nullptr;
        G4VPhysicalVolume* detPhys = nullptr;
        G4Material* shieldMaterial = nullptr;
        G4Material* fillerMaterial = nullptr;
        DetectorMessenger* Messenger = nullptr;
        
        // edit default values here: 
        G4double shieldThickness = 2.0 * CLHEP::cm;
        G4double fillerFraction = 0.0;
        static constexpr G4double baseDensity = 2.30 * CLHEP::g / CLHEP::cm3;
        static constexpr G4double fillerDensity = 2.80 * CLHEP::g / CLHEP::cm3;

        static G4double GetNewDensity(G4double fillerFrac);
        G4Material* BuildShieldingMaterial();
    };

} 

