#include <iostream>
#include<string>
#include<sstream>
#include <fstream>
#include <stdlib.h>
#include<algorithm>
#include <TFile.h>
#include <TTree.h>
#include <TString.h>
#include <TH2.h>
#include <TStyle.h>
#include <TCanvas.h>
#include <TH2.h>
#include <TF1.h>
#include <TROOT.h>
#include <TChain.h>

using namespace std;

int main()
{

TFile *ipf = new TFile("WQ.root");
if (ipf->IsZombie()) {
   cout << "Error opening file!" << endl;
   exit(-1);
  }

ipf->cd();
TDirectoryFile *ntuple = (TDirectoryFile*)ipf->Get("ntuple");
ntuple->cd();

TTree *ipt=(TTree*)ntuple->Get("tree");

double inter0;
double outer0;

ipt->SetBranchAddress("gasint", &inter0);
ipt->SetBranchAddress("gasout", &outer0);

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
double gamma;
TFile* opf = new TFile("gamma.root", "recreate");
TTree* opt = new TTree("tree", "tree");
opt->Branch("gamma", &gamma, "gamma/D");
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

// ofstream file;
// file.open("ratio.txt");

// Double_t intercout = 0.;
// Double_t outercout = 0.;
// Double_t total = 0.;

// Double_t interratio = 0.;
// Double_t outerratio = 0.;
// Double_t totalratio = 0.;

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

 Long64_t nentries = ipt->GetEntries();
  for(Long64_t jentry = 0; jentry < nentries; jentry++) {
    
    ipt->GetEntry(jentry);
        if(inter0==0) inter0 = -10;
        if(outer0==0) outer0 = -10;
        gamma = inter0;
        opt->Fill();
        gamma = outer0;
        opt->Fill();
    }
    
    // if(jentry % 10000 == 0) cout << "N0: " << jentry << endl;
  // }

    

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
    
    // total = intercout + outercout;
    // interratio = intercout/500000;
    // outerratio = outercout/500000;
    // totalratio = total/500000;
    
    // // file << "totalratio"  <<" "<< totalratio << " " << "interratio" << " " << interratio << " " << "outerratio" << " " << outerratio <<endl;
    // cout << "totalratio"  <<" "<< totalratio << " " << "interratio" << " " << interratio << " " << "outerratio" << " " << outerratio <<endl;
    
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......    
    opt->Write();
    ipf->Close();
    opf->Close();
    // file.close();

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

    return 0;
}