#include "DetectorMessenger.hh"
#include "DetectorConstruction.hh"

#include "G4RunManager.hh"
#include "G4UImanager.hh"
#include "G4StateManager.hh"
#include "G4SystemOfUnits.hh"

namespace rs_mat
{

    DetectorMessenger::DetectorMessenger(DetectorConstruction* det):detConstruction(det)
    {
        // create /shield directory for shield commands 
        dir = new G4UIdirectory("/shield/");
        dir->SetGuidance("Commands for shield parameters.");

        // /filler command 
        cmdFrac = new G4UIcmdWithADouble("/shield/filler", this);
        cmdFrac->SetGuidance("Set fraction of filler in shielding material (0 to 1).");
        cmdFrac->SetParameterName("fraction", false);
        cmdFrac->SetRange("fraction >= 0.0 && fraction <= 1.0");
        cmdFrac->AvailableForStates(G4State_PreInit, G4State_Idle);

        // /thickness command 
        cmdThickness = new G4UIcmdWithADoubleAndUnit("/shield/thickness", this);
        cmdThickness->SetGuidance("Set shield thickness.");
        cmdThickness->SetParameterName("thickness", false);
        cmdThickness->SetUnitCategory("Length");
        cmdThickness->SetDefaultUnit("cm");
        cmdThickness->SetRange("thickness > 0");
        cmdThickness->AvailableForStates(G4State_PreInit, G4State_Idle);
    }

    DetectorMessenger::~DetectorMessenger()
    {
        delete cmdFrac;
        delete cmdThickness;
        delete dir;
    }

    void DetectorMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
    {

    // apply /run/initialize whenever commands are called for better UX 
    G4UImanager* UI = G4UImanager::GetUIpointer();

        if (command == cmdFrac) {
            detConstruction->SetFillerFraction(cmdFrac->GetNewDoubleValue(newValue));
        }
        else if (command == cmdThickness) {
            detConstruction->SetShieldThickness(cmdThickness->GetNewDoubleValue(newValue));
        };

    UI->ApplyCommand("/run/initialize");

    }
}