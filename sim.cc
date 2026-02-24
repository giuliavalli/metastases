#include <iostream>

#include "G4MTRunManager.hh"
#include "G4RunManager.hh"
#include "G4UImanager.hh"
#include "G4VisManager.hh"
#include "G4VisExecutive.hh"
#include "G4UIExecutive.hh"

#include "construction.hh"
#include "physics.hh"
#include "action.hh"

int main(int argc, char** argv)
{
    
    #ifdef G4MULTITHREADED
        G4MTRunManager *runManager = new G4MTRunManager();
        runManager->SetNumberOfThreads(16);
        //G4cout << "Multithreading" << endl;
    #else
        G4RunManager *runManager = new G4RunManager();
    #endif
    
	runManager->SetUserInitialization(new MyBoneConstruction());
	runManager->SetUserInitialization(new MyPhysicsList());
	runManager->SetUserInitialization(new MyActionInitialization());
    //runManager->GeometryHasBeenModified();
    //runManager->Initialize();

	G4UIExecutive *ui = 0;
	
	//Choose the random engine
	G4Random::setTheEngine(new CLHEP::RanecuEngine);
	
	//Initialize SEED using current time since epoch
	unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
	
	//Set HepRandom with time dependent seed --> Needed for Cloud Parallelization
	CLHEP::HepRandom::setTheSeed(seed);
	G4Random::setTheSeed(seed);
	
	if(argc == 1)
	{
	ui = new G4UIExecutive(argc, argv);
	}
	
	G4VisManager *visManager = new G4VisExecutive();
	visManager->Initialize();
	
	G4UImanager *UImanager = G4UImanager::GetUIpointer();
	
	if(ui)
	{
		UImanager->ApplyCommand("/control/execute vis.mac");
		ui->SessionStart();
	}
	else
	{
		G4String command = "/control/execute ";
		G4String fileName = argv[1];
		UImanager->ApplyCommand(command+fileName);
	}

	return 0;
}
