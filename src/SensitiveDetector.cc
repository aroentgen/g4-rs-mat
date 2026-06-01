#include "SensitiveDetector.hh"

#include "G4Step.hh"
#include "G4Track.hh"
#include "G4StepPoint.hh"
#include "G4AnalysisManager.hh"
#include "G4SystemOfUnits.hh"
#include "G4StepStatus.hh"

namespace rs_mat {

	SensitiveDetector::SensitiveDetector(const G4String& name): G4VSensitiveDetector(name){	}

	void SensitiveDetector::Initialize(G4HCofThisEvent*)
	{

	}

	G4bool SensitiveDetector::ProcessHits(G4Step* step, G4TouchableHistory*)
	{
		
		const G4StepPoint* prePoint = step->GetPreStepPoint(); // state of the particle at the start of this step
		// only process steps where the step starts at a geometry boundary (i.e. when the particle just entered or crossed a volume boundary)
		if (prePoint->GetStepStatus() != fGeomBoundary)	return false; 
		if (step->GetTrack()->GetCurrentStepNumber() != 1) {} 

		const G4double kineticEnergy = prePoint->GetKineticEnergy(); // get KE at boundray 

		auto* analysisManager = G4AnalysisManager::Instance();
		analysisManager->FillH1(0, kineticEnergy); // fill histogram with KE

		return true;
	}

} 
