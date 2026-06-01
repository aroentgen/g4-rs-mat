#pragma once

#include "G4VModularPhysicsList.hh"
#include "G4DecayPhysics.hh"
#include "G4RadioactiveDecayPhysics.hh"
#include "G4EmStandardPhysics_option4.hh"

namespace rs_mat {

	class PhysicsList : public G4VModularPhysicsList {
	public:
		PhysicsList() : G4VModularPhysicsList() {
			RegisterPhysics(new G4EmStandardPhysics_option4());

			// try these out if you wnat a radioactive source (ex. Cs-137, Co-60) 
			
			// for Cs-137: 
			// /gps/particle/ion 
			// /gps/ion 55 137 0 0 for Cs-137 

			// RegisterPhysics(new G4DecayPhysics());
			// RegisterPhysics(new G4RadioactiveDecayPhysics());
		}
		~PhysicsList() = default;
	};

} 
