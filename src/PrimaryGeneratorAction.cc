#include "PrimaryGeneratorAction.hh"

#include "G4ParticleTable.hh"
#include "G4SystemOfUnits.hh"
#include "G4GeneralParticleSource.hh"
#include "G4AnalysisManager.hh"


namespace rs_mat {

    PrimaryGeneratorAction::PrimaryGeneratorAction() {

        // DEFAULT: monoenergetic 1 MeV photons
        // to change: either rebuild with new parameters or jsut use macro commands 
        GPS = new G4GeneralParticleSource();
        auto source = GPS->GetCurrentSource();

        // Position (z = -15 cm), angular distribution (no divergence), and energy distribution (monoenergetic)
        source->GetPosDist()->SetCentreCoords(G4ThreeVector(0, 0, -15.0 * cm));
        source->GetAngDist()->SetParticleMomentumDirection(G4ThreeVector(0, 0, 1));
        source->GetEneDist()->SetMonoEnergy(1 * MeV);

        // define particle type (gamma) 
        auto particleTable = G4ParticleTable::GetParticleTable();
        auto gamma = particleTable->FindParticle("gamma");
        GPS->SetParticleDefinition(gamma);

    }

    PrimaryGeneratorAction::~PrimaryGeneratorAction() {
        delete GPS;
    };

    G4double PrimaryGeneratorAction:: particleEnergy = 0.0; // initialize

    void PrimaryGeneratorAction::GeneratePrimaries(G4Event* event) {
        auto analysisManager = G4AnalysisManager::Instance();
        particleEnergy = GPS->GetCurrentSource()->GetEneDist()->GetMonoEnergy(); // sets to current energy -> gets called by GetEnergy
        analysisManager->FillH1(1, GPS->GetParticleEnergy()); // send counts and particle energy to histogram
        GPS->GeneratePrimaryVertex(event);
    }

}