#include <iostream>

#include "TFile.h"
#include "TTree.h"
#include "TTreeReader.h"
#include "TTreeReaderArray.h"
#include "TGraph.h"
#include "TH1.h"
#include "TH2.h"
#include "TCanvas.h"
#include "TStyle.h"

#include "rho_selector.h"

using namespace std;


int main() {

    gStyle->SetOptStat("nemrou");

    TFile* FSC_file = TFile::Open("/home/jarno/FSC-analysis/data/FSC_data_0.root");
    TFile* ZDC_file = TFile::Open("/home/jarno/FSC-analysis/data/ZDC_data_0.root");
    //TFile* HF_file = TFile::Open("/home/jarno/FSC-analysis/data/FSC_data_0.root");
    TFile* Tracker_file = TFile::Open("/home/jarno/FSC-analysis/data/Tracker_data_0.root");
    TFile* Calorimeter_file = TFile::Open("/home/jarno/FSC-analysis/data/Calorimeter_data_0.root");

    TTreeReader FSC_reader("FSCAnalyzerHC/fscdigi", FSC_file);
    TTreeReader ZDC_reader("zdcanalyzer/zdcdigi", ZDC_file);
    TTreeReader ZDC_rechit_reader("zdcanalyzer/zdcrechit", ZDC_file);
    TTreeReader Tracker_reader("trackAnalyzer/trackTree", Tracker_file);
    TTreeReader HF_reader("rechitanalyzer/hf", Calorimeter_file);
    TTreeReader EB_reader("rechitanalyzer/eb", Calorimeter_file);
    TTreeReader EE_reader("rechitanalyzer/ee", Calorimeter_file);
    TTreeReader HBHE_reader("rechitanalyzer/hbhe", Calorimeter_file);

    TTreeReaderValue<Float_t> FSC_sumPlus(FSC_reader, "sumPlus");
    TTreeReaderValue<Float_t> FSC_sumMinus(FSC_reader, "sumMinus");

    TTreeReaderArray<Float_t> FSC_charge(FSC_reader, "charge");

    TTreeReaderValue<Float_t> ZDC_sumMinus(ZDC_rechit_reader, "sumMinus");
    TTreeReaderValue<Float_t> ZDC_sumPlus(ZDC_rechit_reader, "sumPlus");

    TTreeReaderArray<Float_t> HF_energy(HF_reader, "e");
    TTreeReaderArray<Float_t> HF_eta(HF_reader, "eta");

    TTreeReaderArray<Float_t> HBHE_energy(HBHE_reader, "e");
    TTreeReaderArray<Float_t> HBHE_eta(HBHE_reader, "eta");

    TH1F* FSC_raw_plus = new TH1F("FSC_raw_plus", "FSC plus", 200, -2000, 2000);
    TH1F* FSC_raw_minus = new TH1F("FSC_raw_minus", "FSC minus", 200, -4000, 4000);


    while(FSC_reader.Next()) {
        int res = ZDC_rechit_reader.Next();
        if (res == 0) {
            throw exception();
        }
        res = HF_reader.Next();
        if (res == 0) {
            throw exception();
        }
        res = HBHE_reader.Next();
        if (res == 0) {
            throw exception();
        }
        cout << *FSC_sumPlus << ", " << FSC_charge[0] << endl;
        FSC_raw_plus->Fill(*FSC_sumPlus);
        FSC_raw_minus->Fill(*FSC_sumMinus);
    }

    TCanvas* FSC_raw_plus_canvas = new TCanvas("No bias FSC plus", "FSC_raw_plus", 1000, 800);
    FSC_raw_plus->GetXaxis()->SetTitle("charge");
    FSC_raw_plus->GetYaxis()->SetTitle("events");
    //FSC_raw_plus->SetTitle("reconstructed rho mass");
    FSC_raw_plus->Draw("");
    FSC_raw_plus_canvas->Print("figures/calorimeter_comparison/FSC_raw_plus.png");

    TCanvas* FSC_raw_minus_canvas = new TCanvas("No bias FSC minus", "FSC_raw_minus_canvas", 1000, 800);
    FSC_raw_minus->GetXaxis()->SetTitle("charge");
    FSC_raw_minus->GetYaxis()->SetTitle("events");
    //FSC_raw_plus->SetTitle("reconstructed rho mass");
    FSC_raw_minus->Draw("");
    FSC_raw_minus_canvas->Print("figures/calorimeter_comparison/FSC_raw_minus.png");

}
