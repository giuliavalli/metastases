#include "generator.hh"
#include "G4UImanager.hh"

MyPrimaryGenerator::MyPrimaryGenerator()
{
	
	fParticleSource = new G4GeneralParticleSource();
	
	G4cout << "Primary Generator success" << G4endl;
}

MyPrimaryGenerator::~MyPrimaryGenerator()
{}

void MyPrimaryGenerator::GeneratePrimaries(G4Event *anEvent)
{
	//generate the primary vertex
	fParticleSource->GeneratePrimaryVertex(anEvent);

}
