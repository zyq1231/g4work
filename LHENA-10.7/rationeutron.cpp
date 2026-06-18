#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include <stdlib.h>
#include <algorithm>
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

// ofstream file;
// file.open("ratio.txt");

Double_t intercout = 0.;
Double_t outercout = 0.;
Double_t total = 0.;


Double_t interratio = 0.;
Double_t outerratio = 0.;
Double_t totalratio = 0.;

Double_t interpeak = 0.;
Double_t outerpeak = 0.;
Double_t totalpeak = 0.;
Double_t peakratio = 0.;

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

 Long64_t nentries = ipt->GetEntries();
  for(Long64_t jentry = 0; jentry < nentries; jentry++) {
    
    ipt->GetEntry(jentry);

    if(inter0 > 0.19 && inter0 < 0.8) 
    {   
        intercout = intercout + 1;
    }

    if(outer0 > 0.19 && outer0 < 0.8) 
    {   
        outercout = outercout + 1;
    }
    if(inter0 > 0.762 && inter0 < 0.8) 
    {   
        interpeak = interpeak + 1;
    }
    if(outer0 > 0.762 && outer0 < 0.8) 
    {   
        outerpeak = outerpeak + 1;
    }
    
    // if(jentry % 10000 == 0) cout << "N0: " << jentry << endl;
  }

    

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
    
    total = intercout + outercout;
    totalpeak = interpeak + outerpeak;
    interratio = intercout/500000;
    outerratio = outercout/500000;
    totalratio = total/500000;
    peakratio = totalpeak/total;
    
    // file << "totalratio"  <<" "<< totalratio << " " << "interratio" << " " << interratio << " " << "outerratio" << " " << outerratio <<endl;
    cout << "totalratio"  <<" "<< totalratio << " " << "interratio" << " " << interratio << " " 
    << "outerratio" << " " << outerratio << " " << "peakratio" << " " << peakratio << endl;
    
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......    

    ipf->Close();
    // file.close();

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

    return 0;
}