#pragma once

#include "G4VUserPrimaryGeneratorAction.hh"
#include "G4GeneralParticleSource.hh"
#include "G4ParticleGun.hh"
#include "G4SystemOfUnits.hh"

namespace rs_mat {
	class PrimaryGeneratorAction : public G4VUserPrimaryGeneratorAction {
	public:
		PrimaryGeneratorAction();
		~PrimaryGeneratorAction();

		void GeneratePrimaries(G4Event*) override; 
		G4GeneralParticleSource* GPS; 
		G4GeneralParticleSource* GetGPS() const { return GPS; } 
		static G4double GetEnergy() { return particleEnergy; }
		static G4double particleEnergy;
	private: 
	};
}
