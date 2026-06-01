#include "DetectorConstruction.hh"
#include "DetectorMessenger.hh"
#include "SensitiveDetector.hh"

#include "G4NistManager.hh"
#include "G4SystemOfUnits.hh"
#include "G4RunManager.hh"

#include "G4Material.hh"
#include "G4Element.hh"
#include "G4Box.hh"
#include "G4Tubs.hh"
#include "G4SubtractionSolid.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4SDManager.hh"
#include "G4GeometryManager.hh"
#include "G4PhysicalVolumeStore.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4SolidStore.hh"

namespace rs_mat
{
    // messenger 
    DetectorConstruction::DetectorConstruction() { Messenger = new DetectorMessenger(this); }
    DetectorConstruction::~DetectorConstruction() { delete Messenger; }

    // simulation geometry parameters 
    namespace {
        const G4double worldHalfZ = 20.0 * CLHEP::cm;   // world half-length
        const G4double worldHalfXY = 10.0 * CLHEP::cm;   // world half-width

        const G4double colGap = 1.0 * CLHEP::cm;   // col-shield gap
        const G4double colHalfZ = 2.0 * CLHEP::cm;   // collimator half thickness
        const G4double colHalfXY = 5.0 * CLHEP::cm;   // collimator half width 
        const G4double colHole = 0.25 * CLHEP::cm;   // collimator aperture

        const G4double detHalfZ = 2.5 * CLHEP::mm;   // collimator half thickness 
        const G4double shieldHalfXY = 5.0 * CLHEP::cm;   // shield half width; thickness is at .hh 
        const G4double detGap = 2.0 * CLHEP::cm;   // col2-det gap 
        const G4double maxThickness = 20.0 * CLHEP::cm;   // maximum allowed shield thickness
    }

    G4double DetectorConstruction::GetNewDensity(G4double f)
    {
        const G4double baseFrac = 1.0 - f; 
        return 1.0 / ((baseFrac / baseDensity) + (f / fillerDensity));
    }

    G4Material* DetectorConstruction::BuildShieldingMaterial()
    {
        G4NistManager* nist = G4NistManager::Instance();
        // find or build base material
        // NOTE: you can do the same thing with how fillerMaterial is defined (building from elemental mass fractions) 
        G4Material* baseMaterial = nist->FindOrBuildMaterial("G4_CONCRETE"); 

        const G4double frac = fillerFraction;
        const G4double concreteFrac = 1.0 - frac; 

        const G4double newDensity = GetNewDensity(frac); // compute new density 

        // return baseMaterial if wt% is 0
        if (frac <= 0.0) { shieldMaterial = baseMaterial; return shieldMaterial; } 

        // create filler material; if statement is a catch case to not create duplicates 
        if (!fillerMaterial) {
            fillerMaterial = new G4Material("Filler", fillerDensity, 3, kStateSolid);

            // add element to material
            fillerMaterial->AddElement(nist->FindOrBuildElement("Ca"), 0.400443);
            fillerMaterial->AddElement(nist->FindOrBuildElement("C"), 0.120003);
            fillerMaterial->AddElement(nist->FindOrBuildElement("O"), 0.479554);
        }

        if (frac >= 1.0) { shieldMaterial = fillerMaterial; return shieldMaterial; }

        // create a new material named mat_<wtFrac>
        G4String newMaterial = "mat_" + std::to_string((int)(frac * 100));

        // catch case to prevent duplicate materials 
        G4Material* existMaterial = G4Material::GetMaterial(newMaterial, false);
        if (existMaterial) {
            shieldMaterial = existMaterial;
            return shieldMaterial;
        }

        // create shieldMaterial 
        shieldMaterial = new G4Material(newMaterial, newDensity, 2, kStateSolid);
        shieldMaterial->AddMaterial(baseMaterial, concreteFrac);
        shieldMaterial->AddMaterial(fillerMaterial, frac);

        return shieldMaterial;
    }

    void DetectorConstruction::SetFillerFraction(G4double f)
    {
        fillerFraction = f; // set filler fraction to new value, f 
        if (shieldLogic) {
            ReinitializeMaterial(); // reinitialize material if it exists
        }
        else {
            BuildShieldingMaterial(); // build material if it does not exist 
        }
    }

    void DetectorConstruction::SetShieldThickness(G4double t)
    {
        // catch case for when users try to set >20 cm thickness
        if (t > maxThickness) {
            G4cout << "[Shield] ERROR: Thickness exceeds maximum of " << maxThickness / CLHEP::cm << " cm. Ignoring." << G4endl;
            return;
        }

        shieldThickness = t; // set shield thickness to new value, t 

        // redefine collimator and detector positions 
        if (shieldSolid) {
            const G4double shieldFrontZ = -(t / 2.);
            const G4double shieldBackZ = (t / 2.);
            const G4double col1Z = shieldFrontZ - colGap - colHalfZ;
            const G4double col2Z = shieldBackZ + colGap + colHalfZ;
            const G4double detZ = col2Z + colHalfZ + detGap + detHalfZ;

            shieldSolid->SetZHalfLength(t / 2.);
            col1Phys->SetTranslation(G4ThreeVector(0, 0, col1Z));
            col2Phys->SetTranslation(G4ThreeVector(0, 0, col2Z));
            detPhys->SetTranslation(G4ThreeVector(0, 0, detZ));

            G4RunManager::GetRunManager()->GeometryHasBeenModified(); // tell RunManager that geometry has been changed. 
        }

        G4cout << "[Shield] Thickness set to: " << t / CLHEP::cm << " cm" << G4endl; // print new shield thickness 
    }

    void DetectorConstruction::ReinitializeMaterial()
    {
        G4Material* newMat = BuildShieldingMaterial();
        // G4cout << "[Debug] eto frac: " << fillerFraction << G4endl;
        // G4cout << "[Debug] binuo mo to: " << newMat->GetName() << G4endl;
        // G4cout << "[Debug] slogic ngayon: " << shieldLogic << G4endl
        shieldLogic->SetMaterial(newMat);
        G4RunManager::GetRunManager()->GeometryHasBeenModified(); // rebuild geometry 
        G4RunManager::GetRunManager()->PhysicsHasBeenModified();  // rebuild physics tables
        G4cout << "[Shield] Current material set to: " << newMat->GetName() << G4endl;
    }

    // build geometry
    G4VPhysicalVolume* DetectorConstruction::Construct()
    {
        G4GeometryManager::GetInstance()->OpenGeometry();
        G4PhysicalVolumeStore::GetInstance()->Clean();
        G4LogicalVolumeStore::GetInstance()->Clean();
        G4SolidStore::GetInstance()->Clean();

        // solid, logical and physical volumes 
        // to be modified by the setters 
        shieldSolid = nullptr;
        shieldLogic = nullptr;
        detLogic = nullptr;
        col1Phys = nullptr;
        col2Phys = nullptr;
        detPhys = nullptr;
        shieldMaterial = nullptr;   
        fillerMaterial = nullptr;  

        // define shield and collimator geometry 
        const G4double shieldHalfZ = shieldThickness / 2.;
        const G4double shieldFrontZ = -shieldHalfZ;
        const G4double shieldBackZ = shieldHalfZ;
        const G4double col1Z = shieldFrontZ - colGap - colHalfZ;
        const G4double col2Z = shieldBackZ + colGap + colHalfZ;
        const G4double detZ = col2Z + colHalfZ + detGap + detHalfZ;

        G4NistManager* nist = G4NistManager::Instance();
        G4Material* vacuum = nist->FindOrBuildMaterial("G4_Galactic"); 
        G4Material* lead = nist->FindOrBuildMaterial("G4_Pb");
        G4Material* air = nist->FindOrBuildMaterial("G4_AIR");
        BuildShieldingMaterial();

        auto solidWorld = new G4Box("world", worldHalfXY, worldHalfXY, worldHalfZ);
        auto logicWorld = new G4LogicalVolume(solidWorld, vacuum, "worldLV");
        auto physWorld = new G4PVPlacement(nullptr, {}, logicWorld, "world", nullptr, false, 0, true);

        // Pb collimator 1 
        auto solidBlock1 = new G4Box("colBlock1", colHalfXY, colHalfXY, colHalfZ);
        auto solidHole1 = new G4Tubs("colHole1", 0., colHole, colHalfZ + 1. * mm, 0. * deg, 360. * deg);
        auto solidCol1 = new G4SubtractionSolid("collimator1", solidBlock1, solidHole1);
        auto logicCol1 = new G4LogicalVolume(solidCol1, lead, "collimator1LV");
        col1Phys = new G4PVPlacement(nullptr, G4ThreeVector(0, 0, col1Z), logicCol1, "collimator1PV", logicWorld, false, 0, true);

        // Shield
        shieldSolid = new G4Box("shield", shieldHalfXY, shieldHalfXY, shieldHalfZ);
        shieldLogic = new G4LogicalVolume(shieldSolid, shieldMaterial, "shieldLV");
        new G4PVPlacement(nullptr, G4ThreeVector(0, 0, 0), shieldLogic, "shieldPV", logicWorld, false, 0, true);

        // Pb collimator 2
        auto solidBlock2 = new G4Box("colBlock2", colHalfXY, colHalfXY, colHalfZ);
        auto solidHole2 = new G4Tubs("colHole2", 0., colHole, colHalfZ + 1. * mm, 0. * deg, 360. * deg);
        auto solidCol2 = new G4SubtractionSolid("collimator2", solidBlock2, solidHole2);
        auto logicCol2 = new G4LogicalVolume(solidCol2, lead, "collimator2LV");
        col2Phys = new G4PVPlacement(nullptr, G4ThreeVector(0, 0, col2Z), logicCol2, "collimator2PV", logicWorld, false, 0, true);

        // Detector
        auto solidDetector = new G4Tubs("detector", 0., colHole, detHalfZ, 0. * deg, 360. * deg);
        detLogic = new G4LogicalVolume(solidDetector, air, "detectorLV");
        detPhys = new G4PVPlacement(nullptr, G4ThreeVector(0, 0, detZ), detLogic, "detectorPV", logicWorld, false, 0, true);

        return physWorld;
    }

    void DetectorConstruction::ConstructSDandField()
    {
        G4SDManager* sdManager = G4SDManager::GetSDMpointer();

        // for some reason every /run/initialize creates a duplicate sd. 
        // this is not really an issue during my runs but just to be safe and avoid crashes,  
        // here's my caveman solution lol
        G4VSensitiveDetector* sdExist = sdManager->FindSensitiveDetector("detectorSD", false);

        if (!sdExist) {
            auto* sd = new SensitiveDetector("detectorSD");
            sdManager->AddNewDetector(sd);
            detLogic->SetSensitiveDetector(sd);
        }
        else {
            detLogic->SetSensitiveDetector(sdExist);
        }
    }

} 