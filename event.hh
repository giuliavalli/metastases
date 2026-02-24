#ifndef EVENT_HH
#define EVENT_HH

#include "G4UserEventAction.hh"
#include "G4UserRunAction.hh"
#include "G4Event.hh"
#include "G4AnalysisManager.hh"
#include "construction.hh"
#include "run.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4AccumulableManager.hh"
#include "globals.hh"

#include <cmath>
#include <vector>

using namespace std;

class MyEventAction : public G4UserEventAction
{
public:
	MyEventAction(MyRunAction*);
	~MyEventAction();
	
	virtual void BeginOfEventAction(const G4Event*);
	virtual void EndOfEventAction(const G4Event* event);
	
	void AddEdepM(G4double edepM) {fEdepM += edepM; }
	void AddEdepBM(G4double edepBM) {fEdepBM += edepBM; }

private:	 
    MyRunAction* fRunAction = nullptr;
    G4double fEdepM = 0.;
	G4double fEdepBM = 0.;
};

#endif
