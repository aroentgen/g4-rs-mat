#include "RunAction.hh"
#include "DetectorConstruction.hh"
#include "PrimaryGeneratorAction.hh"

#include "G4GeneralParticleSource.hh"
#include "G4AnalysisManager.hh"
#include "G4Material.hh"
#include "G4ParticleTable.hh"
#include "G4SystemOfUnits.hh"
#include "G4Run.hh"
#include "G4EmCalculator.hh"
#include "G4Gamma.hh"
#include "G4NistManager.hh"

#include <fstream>
#include <sstream>
#include <iomanip>
#include <cmath>

namespace rs_mat {

    RunAction::RunAction(DetectorConstruction* det) : detConstruction(det)
    {
        auto analysisManager = G4AnalysisManager::Instance();
        analysisManager->SetDefaultFileType("root");
        analysisManager->SetVerboseLevel(0);
        analysisManager->SetFileName("hist");

        analysisManager->CreateH1("TransmittedEnergy", "Particles reaching the detector", 1000, 0, 5.0 * MeV);
        analysisManager->SetH1XAxisTitle(0, "Energy (MeV)");
        analysisManager->SetH1YAxisTitle(0, "Counts");

        analysisManager->CreateH1("PrimaryEnergy", "Primary particles generated", 1000, 0, 5.0 * MeV);
        analysisManager->SetH1XAxisTitle(1, "Energy (MeV)");
        analysisManager->SetH1YAxisTitle(1, "Counts");
    }

    void RunAction::BeginOfRunAction(const G4Run* run)
    {
        auto analysisManager = G4AnalysisManager::Instance();
        analysisManager->OpenFile();
    }

    void RunAction::EndOfRunAction(const G4Run* run)
    {

        auto analysisManager = G4AnalysisManager::Instance();
        const G4double nPrimaries = analysisManager->GetH1(1)->all_entries();
        const G4double nDetected = analysisManager->GetH1(0)->all_entries();
        analysisManager->Write();
        analysisManager->CloseFile();

        if (G4Threading::IsMasterThread()) {
            const G4Material* mat = detConstruction->GetShieldMaterial(); // shield material getter 
            G4int nElements = mat->GetNumberOfElements();                 // get number of elements  
            const G4ElementVector* elements = mat->GetElementVector();    // get constituent elements
            const G4double* massFractions = mat->GetFractionVector();     // get mass fractions of constituent elements 
            G4double beamEnergy = PrimaryGeneratorAction::GetEnergy();    // beam energy getter 

            G4double totalMoles = 0.0;
            for (G4int i = 0; i < nElements; i++) {
                G4double A = (*elements)[i]->GetA() / (g / mole); // get atomic mass of element i 
                totalMoles += massFractions[i] / A;               // mole fraction 
            }

            // initialize calculation for Zeff 
            G4double numerator = 0.0;
            G4double denominator = 0.0;
            G4EmCalculator emCalc;

            // loop through all elements of the shield 
            for (G4int i = 0; i < nElements; i++) {
                G4double Z = (*elements)[i]->GetZ(); // get element i's atomic number  
                G4double A = (*elements)[i]->GetA() / (g / mole); // get element i's mass number 
                G4double fi = (massFractions[i] / A) / totalMoles; 
                G4Material* elMat = G4NistManager::Instance()->FindOrBuildSimpleMaterial((G4int)Z); // tell G4 to find or build element i 

                G4double mu = emCalc.ComputeCrossSectionPerVolume(beamEnergy, G4Gamma::Gamma(), "Rayl", elMat, 0.) // coherent 
                    + emCalc.ComputeCrossSectionPerVolume(beamEnergy, G4Gamma::Gamma(), "phot", elMat, 0.)         // photoelectric
                    + emCalc.ComputeCrossSectionPerVolume(beamEnergy, G4Gamma::Gamma(), "compt", elMat, 0.)        // compton
                    + emCalc.ComputeCrossSectionPerVolume(beamEnergy, G4Gamma::Gamma(), "conv", elMat, 0.);        // pair production

                G4double mac_i = mu / elMat->GetDensity(); // element i mac   
                numerator += fi * A * mac_i;         
                denominator += (fi * A / Z) * mac_i; 
            }

            // output  
            G4double wtFiller = detConstruction->GetFillerFraction() * 100;  // filler frac getter 
            G4double matDensity = detConstruction->GetMaterialDensity();     // material density getter 
            G4double matThickness = detConstruction->GetShieldThickness();   // shield thickness getter

            G4double T = nDetected / nPrimaries;            // transmission
            G4double lac = -log(T) / (matThickness / cm);   // linear attenuation coefficient
            G4double mac = lac / (matDensity / (g/cm3));    // mass attenuation coefficient
            G4double mfp = 1.0 / lac;                       // mean free path
            G4double Zeff = numerator / denominator;        // effective atomic number from the for loop above
            G4double hvl = log(2.0) / lac;                  // half-value layer
            G4double tvl = log(10.0) / lac;                 // tenth-value layer 

            // print values 
            G4cout << "\n============================================\n\n"
                << "Filler wt%: " << wtFiller << " %\n"
                << "Final destiny: " << matDensity / (g / cm3) << " g/cm^3\n"
                << "Thickness: " << matThickness / cm << " cm\n"
                << "Particle energy:  " << beamEnergy / keV << " keV\n\n"

                << "Primaries fired: " << nPrimaries << "\n"
                << "Detected: " << nDetected << "\n"
                << "Transmission: " << T * 100 << " %\n\n"

                << "Linear Attenuation Coefficient: " << lac << " cm^-1\n"
                << "Mass Attenuation Coefficient: " << mac << " cm^2/g\n"
                << "Mean Free Path: " << mfp << " cm\n"
                << "Effective Atomic Number (Zeff): " << Zeff << "\n"

                << "Half Value Layer: " << hvl << " cm\n"
                << "Tenth Value Layer: " << tvl << " cm\n\n" << G4endl;

            G4cout << "Elemental Composition (NIST XCOM / EpiXS format):\n";
            // print element with their wt% 
            for (G4int i = 0; i < nElements; i++) {
                G4cout << (*elements)[i]->GetSymbol()
                    << " " << massFractions[i] * 100.0 << "\n";
            }
            G4cout << "\n============================================\n" << G4endl;

            // .csv output naming  
            std::ostringstream fnStream;
            fnStream << "shield_wt" << std::fixed << std::setprecision(0) << wtFiller << ".csv";
            std::string fname = fnStream.str();

            // create or append to .csv file 
            std::ifstream checkFile(fname);
            bool fileExists = checkFile.good();
            checkFile.close();

            std::ofstream csvFile(fname, std::ios::app);
            if (csvFile.is_open()) {
                if (!fileExists) {
                    // headers 
                    csvFile
                        << "Energy (keV),"
                        << "Thickness (cm),"
                        << "Density (g/cm3),"
                        << "Primaries,"
                        << "Detected,"
                        << "T,"
                        << "LAC (cm-1),"
                        << "MAC (cm2/g),"
                        << "MFP (cm),"
                        << "Zeff,"
                        << "HVL (cm),"
                        << "TVL (cm)\n";
                }

                // write/append output 
                csvFile << std::fixed << std::setprecision(6)
                    << beamEnergy / keV << ","
                    << matThickness / cm << ","
                    << matDensity / (g / cm3) << ","
                    << nPrimaries << ","
                    << nDetected << ","
                    << T * 100.0 << ","
                    << lac << ","
                    << mac << ","
                    << mfp << ","
                    << Zeff << ","
                    << hvl << ","
                    << tvl << "\n";

                csvFile.close();
                G4cout << "[CSV] Data appended to: " << fname << G4endl;

            }

            else {
                G4cerr << "[CSV] ERROR: Could not open file: " << fname << G4endl;
            }
        }

    }
}