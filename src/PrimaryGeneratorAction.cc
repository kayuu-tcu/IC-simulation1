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
/// \file B1/src/PrimaryGeneratorAction.cc
/// \brief Implementation of the B1::PrimaryGeneratorAction class

#include "PrimaryGeneratorAction.hh"
#include "G4IonTable.hh"
#include "G4Box.hh"
#include "G4LogicalVolume.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4ParticleGun.hh"
#include "G4ParticleTable.hh"
#include "G4SystemOfUnits.hh"
#include "Randomize.hh"
#include "G4ParticleDefinition.hh"


namespace B1
{

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

PrimaryGeneratorAction::PrimaryGeneratorAction()
{

  G4int n_particle = 1;
fParticleGun = new G4ParticleGun(n_particle);

   fParticleGun->SetParticleEnergy(13135.8 * MeV);  //13 GeV
  // fParticleGun->SetParticleEnergy(1000 * MeV);   //test
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

PrimaryGeneratorAction::~PrimaryGeneratorAction()
{
  delete fParticleGun;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void PrimaryGeneratorAction::GeneratePrimaries(G4Event* event)
{
  // this function is called at the begining of ecah event

  // definition of Fe particle
//  G4int Z = 26;
//   G4int A = 56;
//   G4double excitEnergy = 0.0 * keV;
//     G4ParticleDefinition* Fe = G4IonTable::GetIonTable()->GetIon(Z, A, excitEnergy);
//  fParticleGun->SetParticleDefinition(Fe);
// fParticleGun->SetParticleCharge(Z * eplus);
G4double excitEnergy = 0.0 * keV;
  fIons.push_back(G4IonTable::GetIonTable()->GetIon(26, 56, excitEnergy)); // Fe
  fIons.push_back(G4IonTable::GetIonTable()->GetIon(25, 55, excitEnergy)); // Mn
  fIons.push_back(G4IonTable::GetIonTable()->GetIon(27, 59, excitEnergy)); // Co
  fIons.push_back(G4IonTable::GetIonTable()->GetIon(28, 60, excitEnergy)); // Ni
  fIons.push_back(G4IonTable::GetIonTable()->GetIon(29, 63, excitEnergy)); // Cu

G4int idx = G4RandFlat::shootInt(fIons.size());
  G4ParticleDefinition* ion = fIons[idx];

  fParticleGun->SetParticleDefinition(ion);
  fParticleGun->SetParticleCharge(ion->GetPDGCharge());

  G4double envSizeXY = 0;
  G4double envSizeZ = 0;

  if (!fEnvelopeBox) {
    G4LogicalVolume* envLV = G4LogicalVolumeStore::GetInstance()->GetVolume("logicIC");
    if (envLV) fEnvelopeBox = dynamic_cast<G4Box*>(envLV->GetSolid());
  }

  if (fEnvelopeBox) {
    envSizeXY = fEnvelopeBox->GetXHalfLength() * 2.;
    envSizeZ = fEnvelopeBox->GetZHalfLength() * 2.;
  }
  else {
    G4ExceptionDescription msg;
    msg << "Envelope volume of box shape not found.\n";
    msg << "Perhaps you have changed geometry.\n";
    msg << "The gun will be place at the center.";
    G4Exception("PrimaryGeneratorAction::GeneratePrimaries()", "MyCode0002", JustWarning, msg);
  }

  G4double size = 0.1;
  // G4double x0 = size * envSizeXY * (G4UniformRand() - 0.5);
  // G4double y0 = size * envSizeXY * (G4UniformRand() - 0.5);
  G4double x0 = 0;
  G4double y0 = 0.;
  G4double z0 = -0.5 * envSizeZ - 0.1 * mm;

  fParticleGun->SetParticlePosition(G4ThreeVector(x0, y0, z0));
  fParticleGun->SetParticleMomentumDirection(G4ThreeVector(0., 0., 1.));

  fParticleGun->GeneratePrimaryVertex(event);
//    G4cout << "=== 粒子发射位置 ===" << G4endl;
// G4cout << "发射位置: (" << x0 << ", " << y0 << ", " << z0 << ") mm" << G4endl;
// G4cout << "探测器尺寸: " << "260" << " x " << "180" << " x " << envSizeZ << " mm" << G4endl;
// G4cout << "发射方向: (0, 0, 1)" << G4endl;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

}  // namespace B1
