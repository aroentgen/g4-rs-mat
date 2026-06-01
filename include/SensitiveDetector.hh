#pragma once 

#include "G4VSensitiveDetector.hh"
#include "G4Step.hh"
#include "G4TouchableHistory.hh"

namespace rs_mat {

	class SensitiveDetector : public G4VSensitiveDetector {
	public:
		explicit SensitiveDetector(const G4String& name);
		~SensitiveDetector() override = default;

		void Initialize(G4HCofThisEvent* hce) override;

		G4bool ProcessHits(G4Step* step, G4TouchableHistory* history) override;

	};

} 
