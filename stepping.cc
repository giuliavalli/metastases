#include "stepping.hh"

MySteppingAction::MySteppingAction(MyEventAction *eventAction)
{
	fEventAction = eventAction;
}

MySteppingAction::~MySteppingAction()
{}

void MySteppingAction::UserSteppingAction(const G4Step *step)
{
    //G4cout << "Checkpoint: entra in BeginOfRunAction" << G4endl;
    // get volume of the current step
	G4LogicalVolume *volume = step->GetPreStepPoint()->GetTouchableHandle()->GetVolume()->GetLogicalVolume();
	
	const MyBoneConstruction *boneConstruction = static_cast<const MyBoneConstruction*> (G4RunManager::GetRunManager()->GetUserDetectorConstruction());
	
	fScoringVolume1 = boneConstruction->GetScoringVolume1();
	fScoringVolume2 = boneConstruction->GetScoringVolume2();

	
	if(volume != fScoringVolume1)
	{
        if(volume == fScoringVolume2)
		{
			G4double edepBM = step->GetTotalEnergyDeposit();
			fEventAction->AddEdepBM(edepBM);
		}
		else return;
	}
	else 
	{
		G4double edepM = step->GetTotalEnergyDeposit();
		fEventAction->AddEdepM(edepM);
	}
}
