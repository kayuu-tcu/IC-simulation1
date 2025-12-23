#include "DetectorConstruction.hh"
#include "G4Box.hh"
#include "G4Tubs.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4NistManager.hh"
#include "G4SystemOfUnits.hh"
#include "G4Colour.hh"
#include "G4VisAttributes.hh"

namespace B1
{

G4VPhysicalVolume* DetectorConstruction::Construct()
{
    G4NistManager* nist = G4NistManager::Instance();

     //envelope IC parameters
       G4double ICsizeZ= 552*mm, ICsizeX = 260*mm, ICsizeY = 180*mm;  //original size
     //  G4double ICsizeZ= 552*mm, ICsizeX = 20*mm, ICsizeY = 20*mm; 
     // G4double ICsizeZ= 552*mm, ICsizeX = 50*mm, ICsizeY = 50*mm; 
     // G4double ICsizeZ= 552*mm, ICsizeX = 100*mm, ICsizeY = 100*mm;
     // G4double ICsizeZ= 552*mm, ICsizeX = 200*mm, ICsizeY = 200*mm;
    //  G4double ICsizeZ= 552*mm, ICsizeX = 500*mm, ICsizeY = 500*mm;
     // G4double ICsizeZ= 552*mm, ICsizeX = 1000*mm, ICsizeY = 1000*mm;
    //  G4double ICsizeZ= 552*mm, ICsizeX = 5000*mm, ICsizeY = 5000*mm;

      G4double density = 1.5632*mg/cm3; // p-10 density
      G4double temperature = 293.15*kelvin;
      G4double pressure = 1.*atmosphere;  
        G4Material* P10 = new G4Material("p-10", density, 2, kStateGas, temperature, pressure);
        P10->AddMaterial(nist->FindOrBuildMaterial("G4_Ar"), 0.9);
        P10->AddMaterial(nist->FindOrBuildMaterial("G4_METHANE"), 0.1);

         G4Material* ICmat = nist->FindOrBuildMaterial("p-10");
 // Option to switch on/off checking of volumes overlaps
  //
  G4bool checkOverlaps = true;

    //the world
    G4Material* world_mat = nist->FindOrBuildMaterial("G4_AIR");
    G4double world_sizeXY = 1.2 * ICsizeZ;
    G4double world_sizeZ  = 1.2 * ICsizeZ;
   auto solidWorld =
    new G4Box("World",  // its name
              0.5 * world_sizeXY, 0.5 * world_sizeXY, 0.5 * world_sizeZ);  // its size

  auto logicWorld = new G4LogicalVolume(solidWorld,  // its solid
                                        world_mat,  // its material
                                        "World");  // its name

  auto physWorld = new G4PVPlacement(nullptr,  // no rotation
                                     G4ThreeVector(),  // at (0,0,0)
                                     logicWorld,  // its logical volume
                                     "World",  // its name
                                     nullptr,  // its mother  volume
                                     false,  // no boolean operation
                                     0,  // copy number
                                     checkOverlaps);  // overlaps checking

   //the ionization chamber
   auto solidIC =
    new G4Box("IonizationChamber",  // its name
              0.5 * ICsizeX, 0.5 * ICsizeY, 0.5 * ICsizeZ);  // its size    
    auto logicIC = new G4LogicalVolume(solidIC,  // its solid
                                            ICmat,  // its material
                                            "logicIC");  // its name
    auto physIC = new G4PVPlacement(nullptr,  // no rotation
                                     G4ThreeVector(),  // at (0,0,0)
                                     logicIC,  // its logical volume
                                     "physIC",  // its name
                                     logicWorld,  // its mother  volume
                                     false,  // no boolean operation
                                     0,  // copy number
                                     checkOverlaps);  // overlaps checking


                                     
// G4double electrodeRadius = 40.0 * mm;     // φ80 → R = 40 mm
// G4double electrodeThickness = 2.5 * um;   // 
// G4Material* electrodeMat = nist->FindOrBuildMaterial("G4_MYLAR");

// auto solidElectrode =
//     new G4Tubs("Electrode",
//                0.0,                     // inner radius
//                electrodeRadius,         // outer radius
//                0.5 * electrodeThickness, // half thickness
//                0.0, 360.0*deg);         // full circle
// auto logicElectrode =
//     new G4LogicalVolume(solidElectrode,
//                         electrodeMat,
//                         "logicElectrode");

// // Place electrode at the center of the ionization chamber
// new G4PVPlacement(nullptr,
//                   G4ThreeVector(0.,0.,0.),   // center of IC
//                   logicElectrode,
//                   "physElectrode",
//                   logicIC,                   // 
//                   false,
//                   0,
//                   checkOverlaps);

   fScoringVolume = logicIC;
   world = logicWorld;
    return physWorld;
}

}  // namespace B1

