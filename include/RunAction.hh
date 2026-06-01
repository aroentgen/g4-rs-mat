#pragma once

#include "DetectorConstruction.hh"
#include "PrimaryGeneratorAction.hh"
#include "G4UserRunAction.hh"

namespace rs_mat {
	class RunAction : public G4UserRunAction {
	public:
		RunAction(DetectorConstruction* det);  
		~RunAction() = default;

		void BeginOfRunAction(const G4Run* run) override;
		void EndOfRunAction(const G4Run* run) override;

	private:
		DetectorConstruction* detConstruction;
	};
}

