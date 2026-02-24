#include "event.hh"

using namespace std;

MyEventAction::MyEventAction(MyRunAction* runAction): fRunAction(runAction)
{}

MyEventAction::~MyEventAction()
{}

void MyEventAction::BeginOfEventAction(const G4Event*)
{
    //G4cout << "Checkpoint: entra in BeginOfEventAction" << G4endl;
	fEdepM = 0.;
    fEdepBM = 0.;
}


void MyEventAction::EndOfEventAction(const G4Event* event)
{
    //G4cout << "Checkpoint: entra in EndOfEventAction" << G4endl;
    
    // accumulate statistics in run action
    fRunAction->AddTotEdepM(fEdepM);
    fRunAction->AddTotEdepBM(fEdepBM);
}

