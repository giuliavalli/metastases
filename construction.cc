#include "construction.hh"
#include "G4RotationMatrix.hh"
#include "G4Transform3D.hh"
#include "G4RegionStore.hh"
#include "G4PhysicalVolumeStore.hh"
#include "G4GeometryManager.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4SolidStore.hh"
#include "G4Threading.hh"
#include "G4VisAttributes.hh"


#include <cmath>


MyBoneConstruction::MyBoneConstruction()
{
    G4cout << "Checkpoint: Entra nel costruttore" << G4endl;

    
    fMessengerWorld = new G4GenericMessenger(this, "/world/", "world construction");
    fMessengerBone = new G4GenericMessenger(this, "/bone/", "bone construction");
    fMessengerMarrow = new G4GenericMessenger(this, "/marrow/", "marrow construction");
    fMessengerMetastasis = new G4GenericMessenger(this, "/metastasis/", "metastasis construction");
    
    // first argument is the object to which it refers, this class
        // the slashes in the folder argument are mandatory
        // third argument is help text
    fMessengerWorld->DeclareProperty("exist", worldExist, "true or false");
    fMessengerBone->DeclareProperty("exist", boneExist, "true or false");
    fMessengerMarrow->DeclareProperty("exist", marrowExist, "true or false");
    
    // define our command
        // first argument is the name of the command
        // second argument is a variable
        // third argument is help text
    fMessengerWorld->DeclarePropertyWithUnit("side", "cm", side, "side of the world's box");
    fMessengerBone->DeclarePropertyWithUnit("radius", "cm", bone_radius, "radius of the bone");
    fMessengerBone->DeclarePropertyWithUnit("height", "cm", bone_height, "height of the bone");
    fMessengerMarrow->DeclarePropertyWithUnit("radius", "cm", marrow_radius, "radius of the marrow");
    fMessengerMarrow->DeclarePropertyWithUnit("height", "cm", marrow_height, "radius of the marrow");
    fMessengerMetastasis->DeclarePropertyWithUnit("radius", "cm", metastasis_radius, "radius of the metastasis");
        
    DefineMaterials();
}

MyBoneConstruction::~MyBoneConstruction()
{
    delete fMessengerWorld;
    delete fMessengerBone;
    delete fMessengerMarrow;
    delete fMessengerMetastasis;
}

void MyBoneConstruction::DefineMaterials()
{
    G4NistManager *nist = G4NistManager::Instance();
    
    // compact bone
    bone = nist->FindOrBuildMaterial("G4_BONE_COMPACT_ICRU");

    G4double z, a, densityWater;
    G4String name, symbol;
    G4int ncomponents, natoms;
    
    //Water
    a = 1.01*g/mole;
    elH  = new G4Element(name="Hydrogen", symbol="H", z= 1., a);

    a = 16.00*g/mole;
    elO  = new G4Element(name="Oxygen"  , symbol="O", z= 8., a);
    
    a = 12.01*g/mole;
    elC  = new G4Element(name="Carbon"  , symbol="C", z= 6., a);

    densityWater = 1.000*g/cm3;
    H2O = new G4Material(name="Water",densityWater,ncomponents=2);
    H2O->AddElement(elH, natoms=2);
    H2O->AddElement(elO, natoms=1);
    
    densityMar = 1.100*g/cm3;
    H2OMar = new G4Material(name="WaterMarrow",densityMar,ncomponents=2);
    H2OMar->AddElement(elH, natoms=2);
    H2OMar->AddElement(elO, natoms=1);

    densityMet = 1.500*g/cm3;
    H2OMet = new G4Material(name="WaterMetastasis",densityMet,ncomponents=2);
    H2OMet->AddElement(elH, natoms=2);
    H2OMet->AddElement(elO, natoms=1);

    worldMat = H2O;
    
    G4double energy[2] = {1.239841939*eV/0.9, 1.239841939*eV/0.2};
    G4double rindexWorld[2]={1.0, 1.0};
    
    G4MaterialPropertiesTable *mptWorld = new G4MaterialPropertiesTable();
    
    mptWorld->AddProperty("RINDEX", energy, rindexWorld, 2);
    
    worldMat->SetMaterialPropertiesTable(mptWorld);
}

void MyBoneConstruction::ConstructBone()
{
    solidBone = new G4Tubs("solidBone", 0*mm, bone_radius, bone_height, 0*degree, 360*degree);
    
    logicBone = new G4LogicalVolume(solidBone, bone, "logicBone");
    
    physBone = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.), logicBone, "physBone", logicWorld, false, 0, true);
}

void MyBoneConstruction::ConstructMarrow()
{
    solidMarrow = new G4Tubs("solidMarrow", 0*mm, marrow_radius, marrow_height, 0*degree, 360*degree);
    
    logicMarrow = new G4LogicalVolume(solidMarrow, H2OMar, "logicMarrow");

    fScoringVolume2 = logicMarrow;
    
    physMarrow = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.), logicMarrow, "physMarrow", logicBone, false, 0, true);
}

void MyBoneConstruction::ConstructMetastasis()
{
    solidMetastasis = new G4Sphere("solidMetastasis", 0*cm, metastasis_radius, 0*degree, 360*degree, 0*degree, 360*degree);
    
    G4ThreeVector MetPosition(0,marrow_radius-metastasis_radius,0);

    //G4cout << "Checkpoint: Creazione logicWedge" << G4endl;
    logicMetastasis = new G4LogicalVolume(solidMetastasis, H2OMet, "logicMetastasis");
    
    //G4Region* cellRegion = new G4Region("cellRegion");
    //cellRegion -> AddRootLogicalVolume(logicWedge);
    G4RegionStore* regionStore = G4RegionStore::GetInstance();
    G4Region* metastasisRegion = regionStore->GetRegion("metastasisRegion");

    if (!metastasisRegion) {
            // Se la regione non esiste, crea la nuova regione
            metastasisRegion = new G4Region("metastasisRegion");
    }

    // Aggiungi il volume logico alla regione
    metastasisRegion->AddRootLogicalVolume(logicMetastasis);
    
    fScoringVolume1 = logicMetastasis;
    
    physMetastasis = new G4PVPlacement(0, MetPosition, logicMetastasis, "physMetastasis", logicMarrow, false, 0, true);
}



G4VPhysicalVolume *MyBoneConstruction::Construct()
{
    solidWorld = new G4Box("solidWorld", side, side, side);
    
    logicWorld = new G4LogicalVolume(solidWorld, worldMat, "logicWorld");
    
    physWorld = new G4PVPlacement(0,G4ThreeVector(0.,0.,0.), logicWorld, "physWorld", 0, false, 0, true);
    
    ConstructBone();
    G4cout << "Checkpoint: Costruzione Bone" << G4endl;
    ConstructMarrow();
    G4cout << "Checkpoint: Costruzione Marrow" << G4endl;
    ConstructMetastasis();
    G4cout << "Checkpoint: uscita da Construct()" << G4endl;

    // WORLD invisibile
    logicWorld->SetVisAttributes(G4VisAttributes::GetInvisible());

    // BONE: bianco semi-trasparente
    auto visBone = new G4VisAttributes(G4Colour(1.0, 1.0, 1.0, 0.2));
    visBone->SetForceSolid(true);
    logicBone->SetVisAttributes(visBone);

    // MARROW: rosso
    auto visMarrow = new G4VisAttributes(G4Colour(1.0, 0.0, 0.0, 0.1));
    visMarrow->SetForceSolid(true);
    logicMarrow->SetVisAttributes(visMarrow);

    // METASTASIS: verde acceso
    auto visMet = new G4VisAttributes(G4Colour::Green());
    visMet->SetForceSolid(true);
    logicMetastasis->SetVisAttributes(visMet);

    
    return physWorld;
}


void MyBoneConstruction::ConstructSDandField()
{
    //G4cout << "Checkpoint: Entra in ConstructSDandField()" << G4endl;
    MySensitiveMetastasis *sensMet = new MySensitiveMetastasis("SensitiveMetastasis");
    MySensitiveMetastasis *sensMar = new MySensitiveMetastasis("SensitiveMarrow");

    logicMetastasis->SetSensitiveDetector(sensMet);
    logicMarrow->SetSensitiveDetector(sensMar);
}
