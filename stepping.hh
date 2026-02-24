#ifndef STEPPING_HH
#define STEPPING_HH

#include "G4UserSteppingAction.hh"
#include "G4Step.hh"
#include "G4Event.hh"
#include "G4LogicalVolume.hh"
#include "G4RunManager.hh"

#include "construction.hh"
#include "event.hh"
#include "run.hh"
#include "G4LogicalVolume.hh"
#include "G4RunManager.hh"

class MySteppingAction : public G4UserSteppingAction
{
public:
	MySteppingAction(MyEventAction* eventAction);
	~MySteppingAction();
	
	virtual void UserSteppingAction(const G4Step*);

private:
    MyEventAction* fEventAction;
    G4LogicalVolume* fScoringVolume1, *fScoringVolume2;
};

#endif
