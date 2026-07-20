/* This is the start of the macro you will write to plot, analyze, and recreate
   the measurement of the Higgs boson from the CMS experiment. The necessary
   headers, physics constants, and formatting are included already; your job
   will be to figure out how to plot the relevant ROOT files, both the ones you
   generate and the ones given to you, to create a meaningful plot, then figure
   out how to fit the data to extract a useful measurement.

   Once you clone the GitHub repository, you'll have access to this file. Make a
   copy of it so you don't accidentally mess up anyone else's code. When you all
   have finished, we'll merge the code. Good luck! */

#include <vector>
#include <cstdlib>
#include <cstdio>
#include <iostream>
#include <iomanip>
#include <cmath>
#include <math.h>

#include "string.h"
#include "stdlib.h"

#include "TROOT.h"
#include "TTree.h"
#include "TFile.h"
#include "TRandom.h"
#include "TH1D.h"
#include "THStack.h"
#include "TCanvas.h"
#include "TLegend.h"
#include "TLatex.h"
#include "TF1.h"
#include "TStyle.h"
#include "TPad.h"
#include "TGraph.h"
#include "TAxis.h"
#include "TChain.h"
#include "TGaxis.h"
#include "TBufferFile.h"
#include "TLorentzVector.h"

using namespace std;
using std::vector;

void ParticleSignatures() {
  
  TH1::SetDefaultSumw2(kTRUE);
  gStyle->SetOptStat(0);

  // Luminosities (pb^-1)
  Double_t lumi_11 = 2330.0;   // 2011 (7 TeV)
  Double_t lumi_12 = 11580.0;  // 2012 (8 TeV)

  // MC cross sections for 2011 (pb)
  Double_t xsec_ZZ4_11 = 0.067;
  Double_t xsec_ZZ2mu2e_11 = 0.15;
  Double_t xsec_HZZ_11 = 0.0057;
  Double_t xsec_TTBar_11 = 177.31;
  Double_t xsec_DY10_11 = 9507.0;
  Double_t xsec_DY50_11 = 2475.0;

  // MC cross sections for 2012 (pb)
  Double_t xsec_ZZ4_12 = 0.077;
  Double_t xsec_ZZ2mu2e_12 = 0.18;
  Double_t xsec_HZZ_12 = 0.0065;
  Double_t xsec_TTBar_12 = 200.0;
  Double_t xsec_DY10_12 = 10.742;
  Double_t xsec_DY50_12 = 2955.0;

  // Scale factors
  Double_t sf_ZZ = 1.386;
  Double_t scalexsec_HZZ_11 = 0.0057;  // signal (scaled cross section)
  Double_t scalexsec_HZZ_12 = 0.0065;  // signal (scaled cross section)
  Double_t sf_TTBar_11 = 0.11;
  Double_t sf_DY = 1.12;

  /* You'll have to replace the following values with the total number of
     events generated for the corresponding dataset. Once cmsRun finishes,
     look at the end of the output for the dataset you chose and replace
     the corresponding number of events with the value given there. */
  
  // Number of MC events before selections (2011)
  Int_t nevt_ZZ4e_11 = 1493308;
  Int_t nevt_ZZ4mu_11 = 1447136;
  Int_t nevt_ZZ2mu2e_11 = 1479879;
  Int_t nevt_HZZ_11 = 299683;
  Int_t nevt_TTBar_11 = 9771205;
  Int_t nevt_DY10_11 = 39909640;
  Int_t nevt_DY50_11 = 36408225;

  // Number of MC events before selections (2011)
  Int_t nevt_ZZ4e_12 = 1499093;
  Int_t nevt_ZZ4mu_12 = 1499064;
  Int_t nevt_ZZ2mu2e_12 = 1497445;
  Int_t nevt_HZZ_12 = 299973;
  Int_t nevt_TTBar_12 = 6423106;
  Int_t nevt_DY10_12 = 6462290;
  Int_t nevt_DY50_12 = 29426492;

  // Title of the plot
  string title = "#sqrt{s} = 7 TeV, L = 2.3 fb^{-1}, #sqrt{s} = 8 TeV, L = 11.6 fb^{-1}";
  
  // Maximum on the y-axis
  Double_t yMax = 30.0;

  

  string infile_ZZ4e11 = "ZZ4e11.root";
  TFile *file = new TFile(infile_ZZ4e11.c_str());
  TH1D *hist_ZZ4e11 = (TH1D*)file->Get("demo/mass4e_8TeV_low")->Clone();
  hist_ZZ4e11->Scale((lumi_11 * xsec_ZZ4_11 * sf_ZZ) / nevt_ZZ4e_11);

  string infile_ZZ4e12 = "ZZ4e12.root";
  TFile *file = new TFile(infile_ZZ4e12.c_str());
  TH1D *hist_ZZ4e12 = (TH1D*)file->Get("demo/mass4e_8TeV_low")->Clone();
  hist_ZZ4e12->Scale((lumi_12 * xsec_ZZ4_12 * sf_ZZ) / nevt_ZZ4e_12);


  string infile_ZZ4mu11 = "ZZ4mu11.root";
  TFile *file = new TFile(infile_ZZ4mu11.c_str());
  TH1D *hist_ZZ4mu11 = (TH1D*)file->Get("demo/mass4mu_8TeV_low")->Clone();
  hist_ZZ4mu11->Scale((lumi_11 * xsec_ZZ4_11 * sf_ZZ) / nevt_ZZ4mu_11);

  string infile_ZZ4mu12 = "ZZ4mu12.root";
  TFile *file = new TFile(infile_ZZ4mu12.c_str());
  TH1D *hist_ZZ4mu12 = (TH1D*)file->Get("demo/mass4mu_8TeV_low")->Clone();
  hist_ZZ4mu12->Scale((lumi_12 * xsec_ZZ4_12 * sf_ZZ) / nevt_ZZ4mu_12);

  string infile_ZZ2mu2e11 = "ZZ2mu2e11.root";
  TFile *file = new TFile(infile_ZZ2mu2e11.c_str());
  TH1D *hist_ZZ2mu2e11 = (TH1D*)file->Get("demo/mass2mu2e_8TeV_low")->Clone();
  hist_ZZ2mu2e11->Scale((lumi_11 * xsec_ZZ2mu2e_11 * sf_ZZ) / nevt_ZZ2mu2e_11);

  string infile_ZZ2mu2e12 = "ZZ2mu2e12.root";
  TFile *file = new TFile(infile_ZZ2mu2e12.c_str());
  TH1D *hist_ZZ2mu2e12 = (TH1D*)file->Get("demo/mass2mu2e_8TeV_low")->Clone();
  hist_ZZ2mu2e12->Scale((lumi_12 * xsec_ZZ2mu2e_12 * sf_ZZ) / nevt_ZZ2mu2e_12);

  /*
  string infile_HZZ11 = "HZZ11.root";
  TFile *file = new TFile(infile_HZZ11.c_str());
  TH1D *hist_HZZ11 = (TH1D*)file->Get("demo/massH_8TeV_low")->Clone();
  hist_HZZ11->Scale((lumi_11 * xsec_HZZ_11 * sf_ZZ) / nevt_HZZ_11);

  string infile_HZZ12 = "HZZ12.root";
  TFile *file = new TFile(infile_HZZ12.c_str());
  TH1D *hist_HZZ12 = (TH1D*)file->Get("demo/massH_8TeV_low")->Clone();
  hist_HZZ12->Scale((lumi_12 * xsec_HZZ_12 * sf_ZZ) / nevt_HZZ_12);
  */

  string infile_doublee11 = "DoubleE11.root";
  TFile *file = new TFile(infile_doublee11.c_str());
  TH1D *hist_ZZ2xe11 = (TH1D*)file->Get("demo/mass4e_8TeV_low")->Clone();
  // hist_ZZ2xe11);
  
  string infile_doublee12 = "DoubleE12.root";
  TFile *file = new TFile(infile_doublee12.c_str());
  TH1D *hist_ZZ2xe12 = (TH1D*)file->Get("demo/mass4e_8TeV_low")->Clone();
  // hist_ZZ2xe12);

  string infile_doublemu11 = "DoubleMu11.root";
  TFile *file = new TFile(infile_doublemu11.c_str());
  TH1D *hist_ZZ2xmu11 = (TH1D*)file->Get("demo/mass4mu_8TeV_low")->Clone();
  // hist_ZZ2xmu11);

  string infile_doublemu12 = "DoubleMu12.root";
  TFile *file = new TFile(infile_doublemu12.c_str());
  TH1D *hist_ZZ2xmu12 = (TH1D*)file->Get("demo/mass4mu_8TeV_low")->Clone();
  // hist_ZZ2xmu12);









  TH1D *hist_ZZ4e = (TH1D*)hist_ZZ4e11->Clone();
  hist_ZZ4e->Add(hist_ZZ4e12);
  hist_ZZ4e->Add(hist_ZZ2xe11);
  hist_ZZ4e->Add(hist_ZZ2xe12);

  TH1D *hist_ZZ4mu = (TH1D*)hist_ZZ4mu11->Clone();
  hist_ZZ4mu->Add(hist_ZZ4mu12);
  hist_ZZ4mu->Add(hist_ZZ2xmu11);
  hist_ZZ4mu->Add(hist_ZZ2xmu12);

  TH1D *hist_ZZ2mu2e = (TH1D*)hist_ZZ2mu2e11->Clone();
  hist_ZZ2mu2e->Add(hist_ZZ2mu2e12);

  /*
  TH1D *hist_HZZ = (TH1D*)hist_HZZ11->Clone();
  hist_HZZ->Add(hist_HZZ12);
  */

  hist_ZZ4e->Add(hist_ZZ4mu);
  hist_ZZ4e->Add(hist_ZZ2mu2e);
  // hist_HZZ->Add(hist_HZZ);

  //  TCanvas *c1 = new TCanvas();
  //hist_ZZ4e ->Draw();

  // TCanvas *c2 = new TCanvas();
  // hist_ZZ4mu ->Draw();

  // TCanvas *c3 = new TCanvas();
  // hist_ZZ2mu2e ->Draw();
  /*
  TCanvas *c4 = new TCanvas();
  hist_HZ ->Draw();
  */
  /* Plotting Histograms */



































































































  string infile_HZZ11 = "HZZ11.root";
  TFile *file = new TFile(infile_HZZ11.c_str());
  TH1D *hist_HZZ11 = (TH1D*)file->Get("demo/mass4e_8TeV_low")->Clone();
  hist_HZZ11->Scale((lumi_11 * xsec_HZZ_11) / nevt_HZZ_11);

  string infile_HZZ12 = "HZZ12.root";
  TFile *file = new TFile(infile_HZZ12.c_str());
  TH1D *hist_HZZ12 = (TH1D*)file->Get("demo/mass4e_8TeV_low")->Clone();
  hist_HZZ12->Scale((lumi_12 * xsec_HZZ_12) / nevt_HZZ_12);

  TH1D * hist_HZZ = (TH1D*)hist_HZZ11->Clone();
  hist_HZZ->Add(hist_HZZ12);

>>>>>>> origin/SN_branch
}
