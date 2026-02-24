#include "detector.hh"

MySensitiveMetastasis::MySensitiveMetastasis(G4String name) : G4VSensitiveDetector(name)
{}

MySensitiveMetastasis::~MySensitiveMetastasis()
{}

G4bool MySensitiveMetastasis::ProcessHits(G4Step *aStep, G4TouchableHistory *ROhist)
{
    return true;   
}
