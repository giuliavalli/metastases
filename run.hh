#ifndef RUN_HH
#define RUN_HH

#include "construction.hh"

#include "G4UserRunAction.hh"
#include "G4Run.hh"
#include "G4Event.hh"
#include "G4AnalysisManager.hh"
#include "G4AccumulableManager.hh"
#include "G4RunManager.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4LogicalVolume.hh"
#include "G4UnitsTable.hh"
#include "G4SystemOfUnits.hh"

class MyRunAction : public G4UserRunAction
{
public:
	MyRunAction();
	~MyRunAction();
	
	virtual void BeginOfRunAction(const G4Run*);
    virtual void EndOfRunAction(const G4Run*);
    
    void AddTotEdepM (G4double fEdepM);
    void AddTotEdepBM (G4double fEdepBM);
    
private:
    G4AccValue<G4double> fTotEdepM=0.;
    G4AccValue<G4double> fTotEdepM2=0.;
    G4AccValue<G4double> fTotEdepBM=0.;
    G4AccValue<G4double> fTotEdepBM2=0.;
};

#endif
