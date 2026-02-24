#include "physics.hh"

MyPhysicsList::MyPhysicsList()
{
	RegisterPhysics (new G4EmStandardPhysics_option3());
	RegisterPhysics (new G4OpticalPhysics());
	RegisterPhysics (new G4DecayPhysics());
	RegisterPhysics (new G4RadioactiveDecayPhysics());
    //RegisterPhysics (new G4EmDNAPhysics_option2());
}

MyPhysicsList::~MyPhysicsList()
{}

void MyPhysicsList::SetCuts()
{
	G4Region* region;
	G4String regName;
	G4ProductionCuts* cuts;
	
	regName = "metastasisRegion";
	region = G4RegionStore::GetInstance()->GetRegion(regName);
	cuts = new G4ProductionCuts;
	cuts->SetProductionCut(0.1*um, G4ProductionCuts::GetIndex("e-"));
	cuts->SetProductionCut(1*mm, G4ProductionCuts::GetIndex("gamma"));
	region->SetProductionCuts(cuts);
}
