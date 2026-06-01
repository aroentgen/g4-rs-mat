#pragma once 

#include "G4UImessenger.hh"
#include "G4UIdirectory.hh"
#include "G4UIcmdWithADouble.hh"
#include "G4UIcmdWithADoubleAndUnit.hh"

namespace rs_mat
{

    class DetectorConstruction;

    class DetectorMessenger : public G4UImessenger
    {
    public:
        DetectorMessenger(DetectorConstruction* det);
        ~DetectorMessenger() override;

        void SetNewValue(G4UIcommand* command, G4String newValue) override;

    private:
        DetectorConstruction* detConstruction = nullptr;
        G4UIdirectory* dir = nullptr;
        G4UIcmdWithADouble* cmdFrac = nullptr;
        G4UIcmdWithADoubleAndUnit* cmdThickness = nullptr;
    };

} 
