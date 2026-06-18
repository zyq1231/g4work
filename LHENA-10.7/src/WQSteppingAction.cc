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
/// \file WQSteppingAction.cc
/// \brief Implementation of the WQSteppingAction class

#include "WQSteppingAction.hh"
#include "WQEventAction.hh"
#include "WQDetectorConstruction.hh"

#include "G4Step.hh"
#include "G4RunManager.hh"

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

WQSteppingAction::WQSteppingAction(
                      const WQDetectorConstruction* detectorConstruction,
                      WQEventAction* eventAction)
  : G4UserSteppingAction(),
    fDetConstruction(detectorConstruction),
    fEventAction(eventAction)
{}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

WQSteppingAction::~WQSteppingAction()
{}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void WQSteppingAction::UserSteppingAction(const G4Step* step)
{

// 获取当前步骤的体积
auto volume = step->GetPreStepPoint()->GetTouchableHandle()->GetVolume();

// 能量沉积
auto edep = step->GetTotalEnergyDeposit();

// 粒子名称
auto particlename = step->GetTrack()->GetParticleDefinition()->GetParticleName();

// 获取粒子创建过程
auto process = step->GetTrack()->GetCreatorProcess();

// 检测中子是否发生捕获
auto processName = process ? process->GetProcessName() : "";

// 全局时间
auto gabaltime = step->GetTrack()->GetGlobalTime();

// 定义时间变量
auto fTimeint = -100000.0;
auto fTimeout = -100000.0;

if (volume == fDetConstruction->GetgasintPV()) {
    if (processName == "neutronInelastic") {
        fTimeint = gabaltime; // 捕获的全局时间
    }

    // 将能量沉积和捕获时间添加到事件操作中
    fEventAction->AddGasint(edep, fTimeint);
}

if (volume == fDetConstruction->GetgasoutPV()) {
    if (processName == "neutronInelastic") {
        fTimeout = gabaltime; // 捕获的全局时间
    }

    // 将能量沉积和捕获时间添加到事件操作中
    fEventAction->AddGasout(edep, fTimeout);
}



}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
