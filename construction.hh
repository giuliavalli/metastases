#ifndef CONSTRUCTION_HH
#define CONSTRUCTION_HH

#include "G4SystemOfUnits.hh"
#include "G4LogicalVolume.hh"
#include "G4VPhysicalVolume.hh"
#include "G4VUserDetectorConstruction.hh"
#include "G4Region.hh"
#include "G4Box.hh"
#include "G4Sphere.hh"
#include "G4Orb.hh"
#include "G4Tubs.hh"
#include "G4SubtractionSolid.hh"
#include "G4PVPlacement.hh"
#include "G4NistManager.hh"
#include "G4GenericMessenger.hh"
#include "G4RotationMatrix.hh"
#include "G4Transform3D.hh"

#include "detector.hh"

class MyBoneConstruction : public G4VUserDetectorConstruction
{
public:
    MyBoneConstruction();
    ~MyBoneConstruction();
    
    G4LogicalVolume *GetScoringVolume1() const {return fScoringVolume1;}
    G4LogicalVolume *GetScoringVolume2() const {return fScoringVolume2;}
    
    virtual G4VPhysicalVolume *Construct();
    
private:
    virtual void ConstructSDandField();
    
    G4double side;
    G4double bone_radius, bone_height, marrow_height, marrow_radius, metastasis_radius;
    G4double density, densityMar, densityMet;
    
    G4bool boneExist, marrowExist, worldExist;
    
    G4Box *solidWorld;
    
    G4Sphere *solidMetastasis;
    
    G4Tubs *solidBone, *solidMarrow;
    
    G4LogicalVolume *logicWorld, *logicBone, *logicMarrow, *logicMetastasis, *fScoringVolume1, *fScoringVolume2;
    
    G4VPhysicalVolume *physWorld, *physBone, *physMarrow, *physMetastasis;
    
    G4GenericMessenger *fMessengerWorld, *fMessengerBone, *fMessengerMarrow, *fMessengerMetastasis;
    
    G4Material *H2O, *worldMat, *bone, *H2OMet, *H2OMar;
    G4Element *elH, *elO, *elC;
    
    void DefineMaterials();
    void ConstructBone();
    void ConstructMarrow();
    void ConstructMetastasis();
    
};



#endif
