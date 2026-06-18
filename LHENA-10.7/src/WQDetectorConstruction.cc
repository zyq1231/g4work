//
// ********************************************************************
// * License and Disclaimer                                           *
// *                                                                  *
// * The  Geant4 software  is  copyright of the Copyright Holders  of *
// * the Geant4 Collaboration.  It is provided  under  the terms  and *
// * conditions of the Geant4 Software License,  included in the file *
// * LICENSE and available at  http://cern.ch/geant4/license .  These *
// * include a list of copyright holders.                             *
// *                                                                  *
// * Neither the authors of this software system, nor their employing *
// * institutes,nor the agencies providing financial support for this *
// * work  make  any representation or  warranty, express or implied, *
// * regarding  this  software system or assume any liability for its *
// * use.  Please see the license in the file  LICENSE  and URL above *
// * for the full disclaimer and the limitation of liability.         *
// *                                                                  *
// * This  code  implementation is the result of  the  scientific and *
// * technical work of the GEANT4 collaboration.                      *
// * By using,  copying,  modifying or  distributing the software (or *
// * any work based  on the software)  you  agree  to acknowledge its *
// * use  in  resulting  scientific  publications,  and indicate your *
// * acceptance of all terms of the Geant4 Software license.          *
// ********************************************************************
//
// 
/// \file WQDetectorConstruction.cc
/// \brief Implementation of the WQDetectorConstruction class

#include "WQDetectorConstruction.hh"

#include "G4Material.hh"
#include "G4NistManager.hh"
#include "G4Box.hh"
#include "G4Tubs.hh"
#include "G4SubtractionSolid.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4PVReplica.hh"
#include "G4GlobalMagFieldMessenger.hh"
#include "G4AutoDelete.hh"
#include "G4GeometryManager.hh"
#include "G4PhysicalVolumeStore.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4SolidStore.hh"
#include "G4VisAttributes.hh"
#include "G4Colour.hh"
#include "G4PhysicalConstants.hh"
#include "G4SystemOfUnits.hh"


//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4ThreadLocal 
G4GlobalMagFieldMessenger* WQDetectorConstruction::fMagFieldMessenger = nullptr; 

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

WQDetectorConstruction::WQDetectorConstruction()
 : G4VUserDetectorConstruction(),
   fgasintPV(nullptr),
   fgasoutPV(nullptr),
   fCheckOverlaps(true)
{
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

WQDetectorConstruction::~WQDetectorConstruction()
{ 
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4VPhysicalVolume* WQDetectorConstruction::Construct()
{
  // Define materials 
  DefineMaterials();
  
  // Define volumes
  return DefineVolumes();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void WQDetectorConstruction::DefineMaterials()
{ 
  // Lead material defined using NIST Manager
  auto nistManager = G4NistManager::Instance();
  nistManager->FindOrBuildMaterial("G4_AIR");
  // nistManager->FindOrBuildMaterial("G4_B");
  // nistManager->FindOrBuildMaterial("G4_POLYETHYLENE");
  nistManager->FindOrBuildMaterial("G4_STAINLESS-STEEL");
  nistManager->FindOrBuildMaterial("G4_Ta");
  nistManager->FindOrBuildMaterial("G4_Cu");
 
G4int ncomponents;
G4String name, symbole;   
G4double a, z, n;
G4double abundance,fractionmass;            
G4double density;    //from PhysicalConstants.h
G4double pressure;
G4double temperature;

//3He
G4Isotope* isoHe3 = new G4Isotope(name="He3", z=2.0, n=3.0, a=3.016*g/mole);
G4Element* elHe3 = new G4Element(name="Helium3", symbole="He3", ncomponents=1);
elHe3->AddIsotope(isoHe3, abundance = 100.0*perCent);

G4Element* elAr = new G4Element(name="Argon", symbole="Ar" , z=18.0, a=39.95*g/mole);
G4Material* WorkGas = new G4Material("workgas", density=2.99*mg/cm3, ncomponents=2, kStateGas, temperature=293*kelvin, pressure=5.5*atmosphere);
WorkGas->AddElement(elHe3,16.76*perCent);
WorkGas->AddElement(elAr,83.24*perCent);
// G4Material* WorkGas = new G4Material("workgas", density=2.6783*mg/cm3, ncomponents=2, kStateGas, temperature=293*kelvin, pressure=3*atmosphere);
// WorkGas->AddElement(elHe3,6.81*perCent);
// WorkGas->AddElement(elAr,93.19*perCent);

//BPE
// G4Material* PE = nistManager->BuildMaterialWithNewDensity("Polyethylene_2", "G4_POLYETHYLENE", 2*g/cm3);
// G4Material *PE  = nistManager->FindOrBuildMaterial("G4_POLYETHYLENE");

G4Element* H = nistManager->FindOrBuildElement("H");
G4Element* C = nistManager->FindOrBuildElement("C");


G4Material* PE = new G4Material("HighDensityPolyethylene", 
                                0.96 * g/cm3,               
                                2);                        
PE->AddElement(C, 2); // 添加元素： 2个碳原子
PE->AddElement(H, 4); // 添加元素： 4个氢原子 (C2H4)

G4Element* B = nistManager->FindOrBuildElement("B");
G4Material* B4C = new G4Material("BC", 
                                2.33 * g/cm3,               
                                2);                        
B4C->AddElement(C, 1); // 添加元素： 2个碳原子
B4C->AddElement(B, 4); // 添加元素： 4个氢原子 (B4C)

// G4Material *B  = nistManager->FindOrBuildMaterial("G4_B");
// G4Isotope* isoB10 = new G4Isotope(name="B-10", z=5.0, n=10.0, a=10*g/mole);
// G4Element* elB10 = new G4Element(name="B_10", symbole="B10", ncomponents=1);
// elB10->AddIsotope(isoB10, abundance = 100.0*perCent);
// G4Material* B10 = new G4Material("B10", 
//                                 2.35 * g/cm3,               
//                                 1);                        
// B10->AddElement(elB10, 1);

G4Material* BPEmaterial = new G4Material("BPE",density=1.10*g/cm3, ncomponents=2);
BPEmaterial ->AddMaterial(PE,fractionmass= 58.86*perCent);
BPEmaterial ->AddMaterial(B4C,fractionmass= 41.14*perCent);
// BPEmaterial ->AddMaterial(PE,fractionmass= 30*perCent);
// BPEmaterial ->AddMaterial(B10,fractionmass= 70*perCent);

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......



}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4VPhysicalVolume* WQDetectorConstruction::DefineVolumes()
{

//Variable definition

  G4double BPEsizeXY = 70*cm, BPEsizeZ = 100*cm;
  G4double rMin0 = 0.;
  G4double rMax0 = 5.0*cm;
  G4double PEsizeXY = 60*cm, PEsizeZ = 90*cm;
  

  // He tube parameters  thickness 
 G4double he_tube_up_thickness  = 0.05*cm; 
 G4double he_tube_down_thickness  = 0.05*cm; 
 G4double he_tube_wall_thickness = 0.05*cm;
 G4double he_tube_radius = 1.27*cm;
 G4double tube_hole_radius = 1.3*cm;
 G4double he_gas_length = 80.01*cm;
 G4double he_gas_radius = he_tube_radius - he_tube_wall_thickness;
 G4double he_gas_length_left = 2.06*cm;
 G4double he_gas_length_right = 3.14*cm;
 G4double he_tube_length = he_gas_length + he_gas_length_left + he_gas_length_right + he_tube_down_thickness + he_tube_up_thickness;
 G4double tube_hole_length = he_tube_down_thickness + 0.5*he_gas_length + he_gas_length_left + 0.5*BPEsizeZ;


  
  //....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
  // World
  auto wordMaterial = G4Material::GetMaterial("G4_AIR");
  G4double world_sizeXY = 2.0*m;
  G4double world_sizeZ  = 2.0*m;
  
  
  G4Box* solidWorld =  new G4Box("World",                                    //its name
                                    0.5*world_sizeXY, 
                                    0.5*world_sizeXY, 
                                    0.5*world_sizeZ);                        //its size
    
      
  G4LogicalVolume* World_LV =   new G4LogicalVolume(solidWorld,              //its solid
                                                    wordMaterial,            //its material
                                                    "World_LV");             //its name                      
                                  
                                   
  G4VPhysicalVolume* World_PV = new G4PVPlacement(0,                         //no rotation
                                                    G4ThreeVector(),         //at (0,0,0)
                                                    World_LV ,               //its logical volume
                                                    "World",                 //its name
                                                    0,                       //its mother  volume
                                                    false,                   //no boolean operation
                                                    0,                       //copy number
                                                    fCheckOverlaps);         //overlaps checking

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo...... 
// //pipe + target + water cooling 
// G4double target_Z = -250 * mm;

auto tubematerial = G4Material::GetMaterial("G4_STAINLESS-STEEL");
// auto Cumaterial = G4Material::GetMaterial("G4_Cu");
// auto Tamaterial = G4Material::GetMaterial("G4_Ta");
 
//     G4Tubs* Pipe_SD = new G4Tubs("Pipe_SD",
//                                   42 * mm,
//                                   45 * mm,
//                                   450 *mm,
//                                   0,
//                                   360.*deg);

//    G4LogicalVolume* Pipe_LV = new G4LogicalVolume(Pipe_SD,
//                                                   tubematerial,
//                                                   "Pipe_LV");

//     new G4PVPlacement(0,                     // 无旋转
//                      G4ThreeVector(0, 0, target_Z - 454 * mm),
//                      Pipe_LV,
//                      "PipePhysical",
//                      World_LV,             // 父逻辑体积
//                      false,
//                      0,
//                      true);                  // 检查重叠

//   G4VisAttributes* Pipe_colour= new G4VisAttributes(G4Colour(1, 1, 1, 1));
//   Pipe_LV ->SetVisAttributes(Pipe_colour);

//   G4Tubs* Pipetap_SD = new G4Tubs("Pipetap_SD",
//                                   7.5 * mm,
//                                   45 * mm,
//                                   5 *mm,
//                                   0,
//                                   360.*deg);
//    G4LogicalVolume* Pipetap_LV = new G4LogicalVolume(Pipetap_SD,
//                                                     tubematerial,
//                                                     "Pipetap_LV");

//     new G4PVPlacement(0,                     // 无旋转
//                      G4ThreeVector(0, 0, target_Z - 4 * mm),
//                      Pipetap_LV,
//                      "PipetapPhysical",
//                      World_LV,             // 父逻辑体积
//                      false,
//                      0,
//                      true);                  // 检查重叠

//   G4VisAttributes* Pipetap_colour= new G4VisAttributes(G4Colour(1, 1, 1, 1));
//   Pipetap_LV ->SetVisAttributes(Pipetap_colour);

  

//   G4Tubs* Ta_SD = new G4Tubs("Ta_SD",
//                               0 * mm,
//                               7.5 * mm,
//                               0.5 *mm,
//                               0,
//                               360.*deg);
//   G4LogicalVolume* Ta_LV = new G4LogicalVolume(Ta_SD,
//                                                 Tamaterial,
//                                                 "Ta_LV");

//     new G4PVPlacement(0,                     // 无旋转
//                      G4ThreeVector(0, 0, target_Z + 0.5 * mm),
//                      Ta_LV,
//                      "TaPhysical",
//                      World_LV,             // 父逻辑体积
//                      false,
//                      0,
//                      true);                  // 检查重叠

//   G4VisAttributes* Ta_colour= new G4VisAttributes(G4Colour(1, 1, 0, 1));
//   Ta_LV ->SetVisAttributes(Ta_colour);

//    G4Tubs* pipetapwater_SD = new G4Tubs("pipetapwater_SD",
//                                   0 * mm,
//                                   26 * mm,
//                                   5.5 *mm,
//                                   0,
//                                   360.*deg);

//     // 创建逻辑体积
//    G4LogicalVolume* pipetapwater_LV = new G4LogicalVolume(pipetapwater_SD,
//                                                     tubematerial,
//                                                     "pipetapwater_LV");

//     new G4PVPlacement(0,                     // 无旋转
//                      G4ThreeVector(0, 0, target_Z + 6.5 * mm),
//                      pipetapwater_LV,
//                      "pipetapwaterPhysical",
//                      World_LV,             // 父逻辑体积
//                      false,
//                      0,
//                      true);                  // 检查重叠

//   G4VisAttributes* pipetapwater_colour= new G4VisAttributes(G4Colour(1, 1, 1, 1));
//   pipetapwater_LV ->SetVisAttributes(pipetapwater_colour);



//   G4Tubs* Cupipe_SD = new G4Tubs("Cupipe_SD",
//                                   28 * mm,
//                                   30 * mm,
//                                   450 *mm,
//                                   0,
//                                   360.*deg);
//   G4LogicalVolume* Cupipe_LV = new G4LogicalVolume(Cupipe_SD,
//                                                     Cumaterial,
//                                                     "Cupipe_LV");

//     new G4PVPlacement(0,                     // 无旋转
//                      G4ThreeVector(0, 0, target_Z - 495 * mm),
//                      Cupipe_LV,
//                      "CupipePhysical",
//                      World_LV,             // 父逻辑体积
//                      false,
//                      0,
//                      true);                  // 检查重叠

//   G4VisAttributes* Cupipe_colour= new G4VisAttributes(G4Colour(1, 0, 0, 1));
//   Cupipe_LV ->SetVisAttributes(Cupipe_colour);

//   G4Tubs* collimator_SD = new G4Tubs("collimator_SD",
//                                   2.5 * mm,
//                                   28 * mm,
//                                   1 *mm,
//                                   0,
//                                   360.*deg);
//   G4LogicalVolume* collimator_LV = new G4LogicalVolume(collimator_SD,
//                                                     Tamaterial,
//                                                     "collimator_LV");

//     new G4PVPlacement(0,                     // 无旋转
//                      G4ThreeVector(0, 0, target_Z - 46 * mm),
//                      collimator_LV,
//                      "collimatorePhysical",
//                      World_LV,             // 父逻辑体积
//                      false,
//                      0,
//                      true);                  // 检查重叠

//   G4VisAttributes* collimator_colour= new G4VisAttributes(G4Colour(1, 1, 1, 1));
//   collimator_LV ->SetVisAttributes(collimator_colour);

//   G4Tubs* collimator1_SD = new G4Tubs("collimator1_SD",
//                                   25 * mm,
//                                   28 * mm,
//                                   1.5 *mm,
//                                   0,
//                                   360.*deg);
//   G4LogicalVolume* collimator1_LV = new G4LogicalVolume(collimator1_SD,
//                                                     Tamaterial,
//                                                     "collimator1_LV");

//     new G4PVPlacement(0,                     // 无旋转
//                      G4ThreeVector(0, 0, target_Z - 48.5 * mm),
//                      collimator1_LV,
//                      "collimator1Physical",
//                      World_LV,             // 父逻辑体积
//                      false,
//                      0,
//                      true);                  // 检查重叠

//   G4VisAttributes* collimator1_colour= new G4VisAttributes(G4Colour(1, 1, 1, 1));
//   collimator1_LV ->SetVisAttributes(collimator1_colour);

//   G4Tubs*  negative_SD = new G4Tubs("negative_SD",
//                                   7.5 * mm,
//                                   30 * mm,
//                                   1.25 *mm,
//                                   0,
//                                   360.*deg);
//   G4LogicalVolume* negative_LV = new G4LogicalVolume(negative_SD,
//                                                     Cumaterial,
//                                                     "negative_LV");

//     new G4PVPlacement(0,                     // 无旋转
//                      G4ThreeVector(0, 0, target_Z - 41.25 * mm),
//                      negative_LV,
//                      "negativePhysical",
//                      World_LV,             // 父逻辑体积
//                      false,
//                      0,
//                      true);                  // 检查重叠

//   G4VisAttributes* negative_colour= new G4VisAttributes(G4Colour(1, 0, 0, 1));
//   negative_LV ->SetVisAttributes(negative_colour);
                                                     
     
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo...... 
//BPE
  auto BPEMaterial = G4Material::GetMaterial("BPE");

  G4Box* solidBPE =    new G4Box("BPE",                                      //its name
                                0.5*BPEsizeXY,
                                0.5*BPEsizeXY, 
                                0.5*BPEsizeZ);                               //its size

  G4Tubs* BPE_hole = new G4Tubs( "BPE_hole", rMin0, rMax0, 0.5001*BPEsizeZ, 0, 360.*deg ); 

  G4SubtractionSolid* BPE= new G4SubtractionSolid("BPE", solidBPE, BPE_hole);
  G4LogicalVolume* BPE_LV =  new G4LogicalVolume(BPE,                       //its solid
                                                 BPEMaterial,               //its material
                                                "BPE_LV");                  //its name  

                                  new G4PVPlacement(0,                       //no rotation
                                                    G4ThreeVector(),         //at (0,0,0)
                                                    BPE_LV,                  //its logical volume
                                                    "BPE_LV",                //its name
                                                    World_LV,                //its mother  volume
                                                    false,                   //no boolean operation
                                                      0,                     //copy number
                                                    fCheckOverlaps);         //overlaps checking

  G4VisAttributes* BPEcolour= new G4VisAttributes(G4Colour(0.85, 0.85, 0.85, 0.3));
  BPE_LV ->SetVisAttributes(BPEcolour);

//PE + Beam hole

  // auto PEMaterial = G4Material::GetMaterial("G4_POLYETHYLENE");
  auto PEMaterial = G4Material::GetMaterial("HighDensityPolyethylene");
  
  G4Box* solidPE =    new G4Box("Polyethylene",                            //its name
                                 0.5*PEsizeXY,
                                 0.5*PEsizeXY, 
                                 0.5*PEsizeZ);                            //its size

   //Beam hole
  G4Tubs* PE_hole = new G4Tubs( "PE_hole", rMin0, rMax0, 0.5001*PEsizeZ, 0, 360.*deg );                              
    
  G4SubtractionSolid* soild_PE= new G4SubtractionSolid("soild_PE",solidPE,PE_hole);

  G4LogicalVolume* PE_LV =  new G4LogicalVolume(soild_PE,                  //its solid
                                                PEMaterial,                //its material
                                                "PE_LV");                  //its name                       
    

                                new G4PVPlacement(0,                       //no rotation
                                                  G4ThreeVector(),         //at (0,0,0)
                                                  PE_LV,                   //its logical volume
                                                  "PE_PV",                 //its name
                                                  BPE_LV,                  //its mother  volume
                                                  false,                   //no boolean operation
                                                    0,                     //copy number
                                                  fCheckOverlaps);         //overlaps checking
 

 G4VisAttributes* PEcolour= new G4VisAttributes(G4Colour(1, 1, 1, 0.3));
 PE_LV ->SetVisAttributes(PEcolour);




//he tube hole

  G4Tubs* tube_hole= new G4Tubs( "tube_hole", 0, tube_hole_radius, 0.5*tube_hole_length, 0, 360.*deg );
  G4LogicalVolume* tube_holeinter_LV= new G4LogicalVolume(tube_hole,                            //its solid
                                                          wordMaterial,                            //its material
                                                          "tube_holeinter_LV");                 //its name    
  G4LogicalVolume* tube_holeouter_LV= new G4LogicalVolume(tube_hole,                            //its solid
                                                          wordMaterial,                            //its material
                                                          "tube_holeouter_LV");                 //its name    

// He tube material

// auto tubematerial = G4Material::GetMaterial("G4_STAINLESS-STEEL");
G4Tubs* He_tube = new G4Tubs( "He_tube", 0, he_tube_radius, 0.5*he_tube_length, 0, 360.*deg );

       G4LogicalVolume* He3tubeinter_LV= new G4LogicalVolume(He_tube,                                  //its solid
                                                             tubematerial,                             //its material
                                                             "He3tubeinter_LV");                       //its name     
       G4LogicalVolume* He3tubeouter_LV= new G4LogicalVolume(He_tube,                                  //its solid
                                                            tubematerial,                              //its material
                                                            "He3tubeouter_LV");                        //its name     

// He3 gas material

auto workgasMaterial = G4Material::GetMaterial("workgas");


G4Tubs* Solid_He3gas = new G4Tubs( "Solid_He3gas", 0, he_gas_radius, 0.5*he_gas_length, 0, 360.*deg );

G4LogicalVolume* He3gasinter_LV= new G4LogicalVolume(Solid_He3gas,                                //its solid
                                                        workgasMaterial,                          //its material
                                                        "He3gasinter_LV");                        //its name                      
G4LogicalVolume* He3gasouter_LV= new G4LogicalVolume(Solid_He3gas,                                //its solid
                                                        workgasMaterial,                          //its material
                                                        "He3gasouter_LV");                        //its name   

G4Tubs* Solid_non_sensitive_He3gas_left = new G4Tubs( "Solid_non_sensitive_He3gas_left", 0, he_gas_radius, 0.5*he_gas_length_left, 0, 360.*deg );

G4LogicalVolume* non_sensitive_He3gasinter_left_LV= new G4LogicalVolume(Solid_non_sensitive_He3gas_left,                                //its solid
                                                        workgasMaterial,                          //its material
                                                        "non_sensitive_He3gasinter_left_LV");                        //its name                      

G4LogicalVolume* non_sensitive_He3gasouter_left_LV= new G4LogicalVolume(Solid_non_sensitive_He3gas_left,                                //its solid
                                                        workgasMaterial,                          //its material
                                                        "non_sensitive_He3gasouter_left_LV");                        //its name   


G4Tubs* Solid_non_sensitive_He3gas_right = new G4Tubs( "Solid_non_sensitive_He3gas_right", 0, he_gas_radius, 0.5*he_gas_length_right, 0, 360.*deg );

G4LogicalVolume* non_sensitive_He3gasinter_right_LV = new G4LogicalVolume(Solid_non_sensitive_He3gas_right,                                //its solid
                                                        workgasMaterial,                          //its material
                                                        "non_sensitive_He3gasinter_right_LV");                        //its name                      

G4LogicalVolume* non_sensitive_He3gasouter_right_LV= new G4LogicalVolume(Solid_non_sensitive_He3gas_right,                                //its solid
                                                        workgasMaterial,                          //its material
                                                        "non_sensitive_He3gasouter_right_LV");                        //its name   


// inter
int fnumber_inter = 3;
G4double move1 = 0.5*BPEsizeZ - 0.5*tube_hole_length;
G4double move2 = 0.5*tube_hole_length - 0.5*he_tube_length;
G4double move3 = 0.5*he_tube_length - he_tube_down_thickness - 0.5*he_gas_length_left;
G4double move4 = 0.5*he_tube_length - he_tube_up_thickness - 0.5*he_gas_length_right;
G4double move5 = he_tube_down_thickness + he_gas_length_left + 0.5*he_gas_length - 0.5*he_tube_length;
for(G4int i=0;i<fnumber_inter;i++){
      
      G4double posx, posy;
      posx = 7.6*cm*std::cos(i*120.0*deg-10*deg);
      posy = 7.6*cm*std::sin(i*120.0*deg-10*deg); 
                        
                                 
                                  new G4PVPlacement(0,                                         //no rotation
                                                    G4ThreeVector( posx, posy, move1),          //at (0,0,0)
                                                    tube_holeinter_LV,                         //its logical volume
                                                    "tube_holeinter_PV",                       //its name
                                                    PE_LV,                                     //its mother  volume
                                                    false,                                     //no boolean operation
                                                    i,                                         //copy number
                                                    fCheckOverlaps);                           //overlaps checking  
                                   
}
                                  new G4PVPlacement(0,                                         //no rotation
                                                    G4ThreeVector( 0.*cm, 0.*cm, -move2),       //at (0,0,0)
                                                    He3tubeinter_LV,                           //its logical volume
                                                    "He3tubeinter_PV",                         //its name
                                                    tube_holeinter_LV,                         //its mother  volume
                                                    false,                                     //no boolean operation
                                                    0,                                         //copy number
                                                    fCheckOverlaps);                           //overlaps checking  

                                  new G4PVPlacement(0,                                         //no rotation
                                                    G4ThreeVector( 0*cm, 0.*cm, -move3),        //at (0,0,0)
                                                    non_sensitive_He3gasinter_left_LV,                            //its logical volume
                                                    "non_sensitive_He3gasinter_left_PV",                          //its name
                                                    He3tubeinter_LV,                           //its mother  volume
                                                    false,                                     //no boolean operation
                                                    0,                                         //copy number
                                                    fCheckOverlaps);                           //overlaps checking
                                  
                                  new G4PVPlacement(0,                                         //no rotation
                                                    G4ThreeVector( 0*cm, 0.*cm, move4),        //at (0,0,0)
                                                    non_sensitive_He3gasinter_right_LV,                            //its logical volume
                                                    "non_sensitive_He3gasinter_right_PV",                          //its name
                                                    He3tubeinter_LV,                           //its mother  volume
                                                    false,                                     //no boolean operation
                                                    0,                                         //copy number
                                                    fCheckOverlaps);                           //overlaps checking
                     
                     fgasintPV = new G4PVPlacement(0,                                         //no rotation
                                                    G4ThreeVector( 0.*cm, 0.*cm, move5),        //at (0,0,0)
                                                    He3gasinter_LV,                            //its logical volume
                                                    "He3gasinter_PV",                          //its name
                                                    He3tubeinter_LV,                           //its mother  volume
                                                    false,                                     //no boolean operation
                                                    0,                                         //copy number
                                                    fCheckOverlaps);                           //overlaps checking


                        
                                 
 
//outer
int fnumber_outer = 21;
for(G4int i=3;i<fnumber_outer;i++){     
      G4double posx, posy;
       posx = 18*cm*std::cos(i*20.0*deg);
       posy = 18*cm*std::sin(i*20.0*deg); 
                         
                                 
                                  new G4PVPlacement(0,                                         //no rotation
                                                    G4ThreeVector( posx, posy, move1),          //at (0,0,0)
                                                    tube_holeouter_LV,                         //its logical volume
                                                    "tube_holeouter_PV",                       //its name
                                                    PE_LV,                                     //its mother  volume
                                                    false,                                     //no boolean operation
                                                    i,                                         //copy number
                                                    fCheckOverlaps);                           //overlaps checking  
                      

}
                                  new G4PVPlacement(0,                                         //no rotation
                                                    G4ThreeVector( 0.*cm, 0.*cm, -move2),     //at (0,0,0)
                                                    He3tubeouter_LV,                           //its logical volume
                                                    "He3tubeouter_PV",                         //its name
                                                    tube_holeouter_LV,                         //its mother  volume
                                                    false,                                     //no boolean operation
                                                    0,                                         //copy number
                                                    fCheckOverlaps);                           //overlaps checking  

                                  new G4PVPlacement(0,                                         //no rotation
                                                    G4ThreeVector( 0*cm, 0.*cm, -move3),        //at (0,0,0)
                                                    non_sensitive_He3gasouter_left_LV,                            //its logical volume
                                                    "non_sensitive_He3gasouter_left_PV",                          //its name
                                                    He3tubeouter_LV,                           //its mother  volume
                                                    false,                                     //no boolean operation
                                                    0,                                         //copy number
                                                    fCheckOverlaps);                           //overlaps checking
                                  
                                  new G4PVPlacement(0,                                         //no rotation
                                                    G4ThreeVector( 0*cm, 0.*cm, move4),        //at (0,0,0)
                                                    non_sensitive_He3gasouter_right_LV,                            //its logical volume
                                                    "non_sensitive_He3gasouter_right_PV",                          //its name
                                                    He3tubeouter_LV,                           //its mother  volume
                                                    false,                                     //no boolean operation
                                                    0,                                         //copy number
                                                    fCheckOverlaps);                           //overlaps checking
                    
                    
                    
                    
                    fgasoutPV  =  new G4PVPlacement(0,                                         //no rotation
                                                    G4ThreeVector( 0.*cm, 0.*cm, move5),        //at (0,0,0)
                                                    He3gasouter_LV,                            //its logical volume
                                                    "He3gasouter_PV",                          //its name
                                                    He3tubeouter_LV,                           //its mother  volume
                                                    false,                                     //no boolean operation
                                                    0,                                         //copy number
                                                    fCheckOverlaps);                           //overlaps checking


  // // Visualization attributes
  G4VisAttributes* tube_holecolour= new G4VisAttributes(G4Colour(0.0, 0.0, 1.0, 0.4));
  tube_holeinter_LV ->SetVisAttributes(tube_holecolour);  
  tube_holeouter_LV ->SetVisAttributes(tube_holecolour);  
  G4VisAttributes* He3_tube_intercolour= new G4VisAttributes(G4Colour(1.0, 0.0, 0.0, 0.4));
  He3tubeinter_LV ->SetVisAttributes(He3_tube_intercolour);   
  He3tubeouter_LV ->SetVisAttributes(He3_tube_intercolour);  
  G4VisAttributes* He3gas_intercolour= new G4VisAttributes(G4Colour(1.0, 0.0, 0.0, 1));
  He3gasinter_LV ->SetVisAttributes(He3gas_intercolour);   
  He3gasouter_LV ->SetVisAttributes(He3gas_intercolour); 
  // G4VisAttributes* non_sensitive_He3gas_colour= new G4VisAttributes(G4Colour(1.0, 1.0, 0.0, 1));
  // non_sensitive_He3gasinter_left_LV ->SetVisAttributes(non_sensitive_He3gas_colour);   
  // non_sensitive_He3gasouter_left_LV ->SetVisAttributes(non_sensitive_He3gas_colour); 
  
  //
  // Always return the physical World
  //
  return World_PV;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void WQDetectorConstruction::ConstructSDandField()
{ 
  // Create global magnetic field messenger.
  // Uniform magnetic field is then created automatically if
  // the field value is not zero.
  G4ThreeVector fieldValue;
  fMagFieldMessenger = new G4GlobalMagFieldMessenger(fieldValue);
  fMagFieldMessenger->SetVerboseLevel(1);
  
  // Register the field messenger for deleting
  G4AutoDelete::Register(fMagFieldMessenger);
 }

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
