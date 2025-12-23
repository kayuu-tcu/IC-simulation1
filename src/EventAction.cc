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
/// \file B1/src/EventAction.cc
/// \brief Implementation of the B1::EventAction class
#include "G4AnalysisManager.hh"
#include "EventAction.hh"
#include "G4RunManager.hh"
#include "RunAction.hh"
#include "G4PrimaryVertex.hh"
namespace B1
{

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

EventAction::EventAction(RunAction* runAction) : fRunAction(runAction) {}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void EventAction::BeginOfEventAction(const G4Event* event)
{
  fEdep = 0.;
  e_fEdep = 0.;
  EnterEnergy = 0.;
  ExitEnergy = 0.;
    //   G4int eventID = event->GetEventID();
    // G4cout << "Event #" << eventID << G4endl;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void EventAction::EndOfEventAction(const G4Event* event)
{
  G4AnalysisManager* analysisManager = G4AnalysisManager::Instance();
  // accumulate statistics in run action
  fRunAction->AddEdep(fEdep);
 
  const G4PrimaryVertex* vertex = G4RunManager::GetRunManager()->GetCurrentEvent()->GetPrimaryVertex();
if (vertex) {
  // G4double x0 = vertex->GetX0();


// 获取 EventID
    G4int eventID = event->GetEventID();
    // 获取 primary particle 的 X 位置
    const G4PrimaryVertex* vertex = event->GetPrimaryVertex();
    G4double x0 = 0.;
    if (vertex) x0 = vertex->GetX0();
    // 填充 Ntuple
    analysisManager->FillNtupleIColumn(0, 0, eventID);  // EventID
    analysisManager->FillNtupleDColumn(0, 1, Z);    // atomic number
    analysisManager->FillNtupleDColumn(0, 2, A);    // atomic mass
    analysisManager->FillNtupleDColumn(0, 3, fEdep);    // energy deposit
    analysisManager->FillNtupleDColumn(0, 4, x0);       // X position
    analysisManager->FillNtupleDColumn(0, 5, EnterEnergy); // Enter energy
    analysisManager->FillNtupleDColumn(0, 6, ExitEnergy);  // Exit energy
    analysisManager->FillNtupleDColumn(0, 7, InitialEnergy);
    analysisManager->FillNtupleDColumn(0, 8, e_fEdep);
    analysisManager->FillNtupleDColumn(0, 9, fEnterTime);
    analysisManager->FillNtupleDColumn(0, 10, fExitTime);
    analysisManager->AddNtupleRow();

}
}
}
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

  // namespace B1
