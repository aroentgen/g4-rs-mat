#include "G4UImanager.hh"
#include "G4UIExecutive.hh"
#include "G4RunManagerFactory.hh"
#include "G4VisExecutive.hh"

#include "PhysicsList.hh"
#include "ActionInit.hh"
#include "DetectorConstruction.hh"

using namespace rs_mat;

int main(int argc, char** argv)
{
	G4UIExecutive* ui = nullptr;
	if (argc == 1) {
		ui = new G4UIExecutive(argc, argv);
	}

	auto runManager = G4RunManagerFactory::CreateRunManager(G4RunManagerType::Default);
	auto* detector = new DetectorConstruction();

	runManager->SetUserInitialization(detector);           
	runManager->SetUserInitialization(new PhysicsList());
	runManager->SetUserInitialization(new ActionInit(detector));

	G4VisManager* visManager = new G4VisExecutive;
	G4UImanager* UImanager = G4UImanager::GetUIpointer();
	visManager->Initialize();

	if (!ui) {
		G4String command = "/control/execute ";
		G4String fileName = argv[1];
		UImanager->ApplyCommand(command + fileName);
	}
	else {
		UImanager->ApplyCommand("/control/execute _vis.mac");
		UImanager->ApplyCommand("/vis/verbose errors"); 
		UImanager->ApplyCommand("/process/em/verbose 0"); 
		ui->SessionStart();
		delete ui;
	}

	return 0;
}
