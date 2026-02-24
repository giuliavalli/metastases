
#include "run.hh"

#include "G4VSolid.hh"
#include "G4Sphere.hh"

#include <fstream>
#include <iomanip>

MyRunAction::MyRunAction()
{
    //G4cout << "Checkpoint: entra in RunAction" << G4endl;
    // add new units for dose
    const G4double mGy = 1.e-3*gray;
    const G4double uGy = 1.e-6*gray;
    const G4double nGy  = 1.e-9*gray;
    const G4double pGy  = 1.e-12*gray;
	//G4cout << "3" << G4endl;
    
    new G4UnitDefinition("milligray", "mGy" , "Dose", mGy);
    new G4UnitDefinition("microgray", "uGy" , "Dose", uGy);
    new G4UnitDefinition("nanogray" , "nGy"  , "Dose", nGy);
    new G4UnitDefinition("picogray" , "pGy"  , "Dose", pGy);
   
// Register accumulable to the accumulable manager
    G4AccumulableManager* accumulableManager = G4AccumulableManager::Instance();
    accumulableManager->Register(fTotEdepM);
    accumulableManager->Register(fTotEdepM2);
    accumulableManager->Register(fTotEdepBM);
    accumulableManager->Register(fTotEdepBM2);
}

MyRunAction::~MyRunAction()
{}

void MyRunAction::BeginOfRunAction(const G4Run* run)
{
    // reset accumulables to their initial values
    G4AccumulableManager* accumulableManager = G4AccumulableManager::Instance();
    accumulableManager->Reset();
}

void MyRunAction::EndOfRunAction(const G4Run* run)
{
    //G4cout << "Checkpoint: entra in EndOfRunAction" << G4endl;
    G4int nofEvents = run->GetNumberOfEvent();
    if (nofEvents == 0) return;

    // Merge accumulables
    G4AccumulableManager* accumulableManager = G4AccumulableManager::Instance();
    accumulableManager->Merge();
    
    // Compute dose = total energy deposit in a run and its variance
    G4double edeptotM  = fTotEdepM.GetValue();
    G4double edeptotM2 = fTotEdepM2.GetValue();

    G4double edeptotBM = fTotEdepBM.GetValue();
    G4double edeptotBM2 = fTotEdepBM2.GetValue();

    G4double rmsM = edeptotM2 - edeptotM*edeptotM/nofEvents;
    if (rmsM > 0.) rmsM = std::sqrt(rmsM); else rmsM = 0.;

    G4double rmsBM = edeptotBM2 - edeptotBM*edeptotBM/nofEvents;
    if (rmsBM > 0.) rmsBM = std::sqrt(rmsBM); else rmsBM = 0.;
    
    const auto boneConstruction = static_cast<const MyBoneConstruction*>(
      G4RunManager::GetRunManager()->GetUserDetectorConstruction());
    
    G4double massMetastasis = boneConstruction->GetScoringVolume1()->GetMass(false);
    G4cout << "massMetastasis " << massMetastasis/g << G4endl;

    G4double massMarrow = boneConstruction->GetScoringVolume2()->GetMass(false);
    G4cout << "massMarrow " << massMarrow/g << G4endl;
    
    G4int events = G4RunManager::GetRunManager()->GetNumberOfEventsToBeProcessed();
   
    G4double doseM = (edeptotM)/(massMetastasis*events);
    G4double rmsDoseM = rmsM/(massMetastasis*events);

    G4double doseBM = (edeptotBM)/(massMarrow*events);
    G4double rmsDoseBM = rmsBM/(massMarrow*events);
    
    if (IsMaster()) {
        std::ofstream outfile, outfile1;
        outfile.open("metastasi.txt", std::ios::out | std::ios::app);
        outfile1.open("dati.txt", std::ios::out | std::ios::app);

        outfile << "# End of Run" << G4endl;
        outfile << "Numero eventi        : " << events << G4endl;
        outfile << "Massa metastasi [g]  : " << massMetastasis / g << G4endl;
        outfile << std::setprecision(6);
        outfile << "Dose nella metastasi [Gy]            : "
                << doseM / gray << " +- "
                << rmsDoseM / gray << G4endl;
        outfile << "Dose nel midollo osseo [Gy]            : "
                << doseBM / gray << " +- "
                << rmsDoseBM / gray << G4endl;
        outfile << "----------------------------------------" << G4endl;

        outfile1 << std::setprecision(6);
        outfile1 << doseM / gray << " "
                 << rmsDoseM / gray << " "
                 << doseBM / gray << " "
                 << rmsDoseBM / gray << G4endl;

        outfile.close();
        outfile1.close();

        G4cout
        << G4endl
        << "--------------------End of Global Run-----------------------"
        << G4endl;
    }
    else {
      G4cout
       << G4endl
       << "--------------------End of Local Run------------------------"
       << G4endl;
    }

    G4cout
        << " Cumulated dose per run, in the metastasis : "
        << G4BestUnit(doseM,"Dose") << "+- " << G4BestUnit(rmsDoseM,"Dose")
        << G4endl
        << "------------------------------------------------------------"
        << G4endl
        << " Cumulated dose per run, in the bone marrow : "
        << G4BestUnit(doseBM,"Dose") << "+- " << G4BestUnit(rmsDoseBM,"Dose")
        << G4endl
        << "------------------------------------------------------------"
        << G4endl;
    }

void MyRunAction::AddTotEdepM(G4double fEdepM)
{
  fTotEdepM  += fEdepM;
  fTotEdepM2 += fEdepM*fEdepM;
}

void MyRunAction::AddTotEdepBM(G4double fEdepBM)
{
  fTotEdepBM  += fEdepBM;
  fTotEdepBM2 += fEdepBM*fEdepBM;
}
