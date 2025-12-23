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
/// \file B1/src/SteppingAction.cc
/// \brief Implementation of the B1::SteppingAction class

#include "SteppingAction.hh"

#include "DetectorConstruction.hh"
#include "EventAction.hh"
#include "G4Electron.hh"
#include "G4Event.hh"
#include "G4LogicalVolume.hh"
#include "G4RunManager.hh"
#include "G4Step.hh"
#include "G4AnalysisManager.hh"
using namespace CLHEP;
namespace B1
{

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

SteppingAction::SteppingAction(EventAction* eventAction) : fEventAction(eventAction) {}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void SteppingAction::UserSteppingAction(const G4Step* step)
{
   if (!fScoringVolume) {
    const auto detConstruction = static_cast<const DetectorConstruction*>(
      G4RunManager::GetRunManager()->GetUserDetectorConstruction());
    fScoringVolume = detConstruction->GetScoringVolume();
  }
    TrackBoundaryEnergy(step); 

  // get volume of the current step
  G4LogicalVolume* volume =
    step->GetPreStepPoint()->GetTouchableHandle()->GetVolume()->GetLogicalVolume();
  
  // check if we are in scoring volume
  if (volume != fScoringVolume) return;
  G4Track* track = step->GetTrack();
  G4ParticleDefinition* particle = track->GetDefinition();
// if (particle->GetAtomicNumber() == 26 && particle->GetAtomicMass() == 56)
//     {
//         G4double edep = step->GetTotalEnergyDeposit();
//         fEventAction->AddEdep(edep);
//     }//only for Fe56

//initial energy
  // collect energy deposited in this step
    //  if (particle->GetAtomicNumber() != 26 || particle->GetAtomicMass() != 56) return;
  G4double edepStep = step->GetTotalEnergyDeposit();
  fEventAction->AddEdep(edepStep);
//edep for electron
 if (particle == G4Electron::ElectronDefinition()) {
  G4double edep = step->GetTotalEnergyDeposit();
  if (edep > 0.) {
    fEventAction->AddElectronEdep(edep);
  }
}

}
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

// ========== 新增方法开始：TrackBoundaryEnergy ==========
void SteppingAction::TrackBoundaryEnergy(const G4Step* step)
{

  G4Track* track = step->GetTrack();
  G4StepPoint* preStep = step->GetPreStepPoint();
  G4StepPoint* postStep = step->GetPostStepPoint();
  G4ParticleDefinition* particle = track->GetDefinition();
  // Record the initial energy of electrons
if (particle == G4Electron::ElectronDefinition()
    && track->GetCurrentStepNumber() == 1)
{
  auto analysisManager = G4AnalysisManager::Instance();
  G4double eInit = step->GetPreStepPoint()->GetKineticEnergy();
analysisManager->FillNtupleDColumn(1, 0, eInit);  //
analysisManager->AddNtupleRow(1);
}
///oooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooo

  // Get pre-step and post-step volumes
  G4VPhysicalVolume* preVolume = preStep->GetPhysicalVolume();
  G4VPhysicalVolume* postVolume = postStep->GetPhysicalVolume();
  
  if (!preVolume || !postVolume) return;
  
  G4LogicalVolume* preLogical = preVolume->GetLogicalVolume();
  G4LogicalVolume* postLogical = postVolume->GetLogicalVolume();

// initial energy
      if (track->GetTrackID() == 1 && track->GetCurrentStepNumber() == 1) {
        G4double InitialEnergy = preStep->GetKineticEnergy(); 
        fEventAction->SetInitialEnergy(InitialEnergy);
                G4int Z = particle->GetAtomicNumber();
     G4int A = particle->GetAtomicMass();
     fEventAction->SetParticleZ(Z);
     fEventAction->SetParticleA(A);
    // std::cout << "EventID="
    //       << G4RunManager::GetRunManager()
    //            ->GetCurrentEvent()->GetEventID()
    //       << "TrackID=" << track->GetTrackID()
    //       << "  StepID=" << track->GetCurrentStepNumber()
    //       << "  Z=" << Z
    //       << "  Name=" << particle->GetParticleName()
    //       << std::endl;
        //         G4cout << "=== 粒子第一步 ===" << G4endl;
        // G4cout << "事件ID: " << G4RunManager::GetRunManager()->GetCurrentEvent()->GetEventID() << G4endl;
        // G4cout << "步数: " << track->GetCurrentStepNumber() << G4endl;
        // G4cout << "初始动能: " << InitialEnergy/MeV << " MeV" << G4endl;
        // G4cout << "期望值: 13135.8 MeV" << G4endl;
      
      }
    // Entering the ionization chamber
    if (preLogical != fScoringVolume && postLogical == fScoringVolume && track->GetTrackID() == 1) {
        G4double EnterEnergy = postStep->GetKineticEnergy();
        G4ThreeVector EnterPos = postStep->GetPosition();
        G4double EnterTime = postStep->GetGlobalTime();
        fEventAction->SetEnterTime(EnterTime);

        fEventAction->SetEnterEnergy(EnterEnergy); // ✅ 传给 EventAction
    }
  // Leaving the ionization chamber
  if (preLogical == fScoringVolume && postLogical != fScoringVolume && track->GetTrackID() == 1) {
    G4double ExitEnergy = preStep->GetKineticEnergy();
    G4ThreeVector ExitPos = preStep->GetPosition(); 
    G4double ExitTime = preStep->GetGlobalTime();
    fEventAction->SetExitTime(ExitTime);
   fEventAction->SetExitEnergy(ExitEnergy); 
 
  }
}



}



  // namespace B1
