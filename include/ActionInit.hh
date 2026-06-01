#pragma once

#include "G4VUserActionInitialization.hh"
#include "DetectorConstruction.hh" 

namespace rs_mat {
    class ActionInit : public G4VUserActionInitialization {
    public:
        ActionInit(DetectorConstruction* det); 
        ~ActionInit() = default;

        void Build() const override;
        void BuildForMaster() const override;

    private:
        DetectorConstruction* detConstruction; 
    };
}