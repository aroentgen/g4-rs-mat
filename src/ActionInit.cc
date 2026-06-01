#include "ActionInit.hh"
#include "PrimaryGeneratorAction.hh"
#include "RunAction.hh"

namespace rs_mat {

    ActionInit::ActionInit(DetectorConstruction* det) : detConstruction(det)
    {
    }

    void ActionInit::Build() const {
        SetUserAction(new PrimaryGeneratorAction());
        SetUserAction(new RunAction(detConstruction));
    }

    void ActionInit::BuildForMaster() const {
        SetUserAction(new RunAction(detConstruction));
    }

} 
