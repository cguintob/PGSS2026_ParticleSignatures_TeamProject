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


   // Drell-Yan
   string infile_DY1011 = "DY1011.root";
   TFile *file_DY1011 = new TFile(infile_DY1011.c_str());

   TH1D *hist_DY1011_4mu = (TH1D*)file_DY1011->Get("demo/mass4mu_8TeV_low")->Clone();
   TH1D *hist_DY1011_4e = (TH1D*)file_DY1011->Get("demo/mass4e_8TeV_low")->Clone();
   TH1D *hist_DY1011_2e2mu = (TH1D*)file_DY1011->Get("demo/mass2mu2e_8TeV_low")->Clone();

   hist_DY1011_4mu->Scale((lumi_11 * xsec_DY10_11 * sf_DY) / nevt_DY10_11);
   hist_DY1011_4e->Scale((lumi_11 * xsec_DY10_11 * sf_DY) / nevt_DY10_11);
   hist_DY1011_2e2mu->Scale((lumi_11 * xsec_DY10_11 * sf_DY) / nevt_DY10_11);

   TH1D *hist_DY1011 = (TH1D*)hist_DY1011_4mu->Clone();
   hist_DY1011->SetName("hist_DY1011"); // Avoids ROOT name conflicts
   hist_DY1011->Add(hist_DY1011_4e);
   hist_DY1011->Add(hist_DY1011_2e2mu);

   string infile_DY1012 = "DY1012.root";
   TFile *file_DY1012 = new TFile(infile_DY1012.c_str());

   TH1D *hist_DY1012_4mu = (TH1D*)file_DY1012->Get("demo/mass4mu_8TeV_low")->Clone();
   TH1D *hist_DY1012_4e = (TH1D*)file_DY1012->Get("demo/mass4e_8TeV_low")->Clone();
   TH1D *hist_DY1012_2e2mu = (TH1D*)file_DY1012->Get("demo/mass2mu2e_8TeV_low")->Clone();

   hist_DY1012_4mu->Scale((lumi_12 * xsec_DY10_12 * sf_DY) / nevt_DY10_12);
   hist_DY1012_4e->Scale((lumi_12 * xsec_DY10_12 * sf_DY) / nevt_DY10_12);
   hist_DY1012_2e2mu->Scale((lumi_12 * xsec_DY10_12 * sf_DY) / nevt_DY10_12);

   TH1D *hist_DY1012 = (TH1D*)hist_DY1012_4mu->Clone();
   hist_DY1012->SetName("hist_DY1012");
   hist_DY1012->Add(hist_DY1012_4e);
   hist_DY1012->Add(hist_DY1012_2e2mu);

   string infile_DY5011 = "DY50TuneZ11.root";
   TFile *file_DY5011 = new TFile(infile_DY5011.c_str());

   TH1D *hist_DY5011_4mu = (TH1D*)file_DY5011->Get("demo/mass4mu_8TeV_low")->Clone();
   TH1D *hist_DY5011_4e = (TH1D*)file_DY5011->Get("demo/mass4e_8TeV_low")->Clone();
   TH1D *hist_DY5011_2e2mu = (TH1D*)file_DY5011->Get("demo/mass2mu2e_8TeV_low")->Clone();

   hist_DY5011_4mu->Scale((lumi_11 * xsec_DY50_11 * sf_DY) / nevt_DY50_11);
   hist_DY5011_4e->Scale((lumi_11 * xsec_DY50_11 * sf_DY) / nevt_DY50_11);
   hist_DY5011_2e2mu->Scale((lumi_11 * xsec_DY50_11 * sf_DY) / nevt_DY50_11);

   TH1D *hist_DY5011 = (TH1D*)hist_DY5011_4mu->Clone();
   hist_DY5011->SetName("hist_DY5011");
   hist_DY5011->Add(hist_DY5011_4e);
   hist_DY5011->Add(hist_DY5011_2e2mu);

   string infile_DY5012 = "DY50TuneZ12.root";
   TFile *file_DY5012 = new TFile(infile_DY5012.c_str());

   TH1D *hist_DY5012_4mu = (TH1D*)file_DY5012->Get("demo/mass4mu_8TeV_low")->Clone();
   TH1D *hist_DY5012_4e = (TH1D*)file_DY5012->Get("demo/mass4e_8TeV_low")->Clone();
   TH1D *hist_DY5012_2e2mu = (TH1D*)file_DY5012->Get("demo/mass2mu2e_8TeV_low")->Clone();

   hist_DY5012_4mu->Scale((lumi_12 * xsec_DY50_12 * sf_DY) / nevt_DY50_12);
   hist_DY5012_4e->Scale((lumi_12 * xsec_DY50_12 * sf_DY) / nevt_DY50_12);
   hist_DY5012_2e2mu->Scale((lumi_12 * xsec_DY50_12 * sf_DY) / nevt_DY50_12);

   TH1D *hist_DY5012 = (TH1D*)hist_DY5012_4mu->Clone();
   hist_DY5012->SetName("hist_DY5012");
   hist_DY5012->Add(hist_DY5012_4e);
   hist_DY5012->Add(hist_DY5012_2e2mu);

   TH1D *hist_DY = (TH1D*)hist_DY1011->Clone();
   hist_DY->Add(hist_DY1012);
   hist_DY->Add(hist_DY5011);
   hist_DY->Add(hist_DY5012);

   hist_DY->SetLineColor(kBlack);
   hist_DY->SetFillColor(kGreen -5);
   hist_DY->SetLineWidth(2);
   hist_DY->SetLineStyle(1);

   // ZZ->4l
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

   TH1D *hist_ZZ4e = (TH1D*)hist_ZZ4e11->Clone();
   hist_ZZ4e->Add(hist_ZZ4e12);
   //hist_ZZ4e->Add(hist_ZZ2xe11);
   //hist_ZZ4e->Add(hist_ZZ2xe12);
   
   TH1D *hist_ZZ4mu = (TH1D*)hist_ZZ4mu11->Clone();
   hist_ZZ4mu->Add(hist_ZZ4mu12);
   //hist_ZZ4mu->Add(hist_ZZ2xmu11);
   //hist_ZZ4mu->Add(hist_ZZ2xmu12);
   
   TH1D *hist_ZZ2mu2e = (TH1D*)hist_ZZ2mu2e11->Clone();
   hist_ZZ2mu2e->Add(hist_ZZ2mu2e12);

   TH1D *hist_ZZ4 = (TH1D*)hist_ZZ4e->Clone();
   hist_ZZ4->Add(hist_ZZ4mu);
   hist_ZZ4->Add(hist_ZZ2mu2e);

   hist_ZZ4->SetLineColor(kBlack);
   hist_ZZ4->SetFillColor(kAzure -9);
   hist_ZZ4->SetLineWidth(2);
   hist_ZZ4->SetLineStyle(1);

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

   // Data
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

   TFile *file = new TFile(infile_doublemu11.c_str());
   TH1D *hist_ZZ2mu2e11 = (TH1D*)file->Get("demo/mass2mu2e_8TeV_low")->Clone();
   
   string infile_doublemu12 = "DoubleMu12.root";
   TFile *file = new TFile(infile_doublemu12.c_str());
   TH1D *hist_ZZ2xmu12 = (TH1D*)file->Get("demo/mass4mu_8TeV_low")->Clone();
   // hist_ZZ2xmu12);

   TFile *file = new TFile(infile_doublemu12.c_str());
   TH1D *hist_ZZ2mu2e12 = (TH1D*)file->Get("demo/mass2mu2e_8TeV_low")->Clone();
   
   TH1D *hist_data = (TH1D*)hist_ZZ2xe11->Clone();
   hist_data->Add(hist_ZZ2xe12);
   hist_data->Add(hist_ZZ2xmu11);
   hist_data->Add(hist_ZZ2xmu12);
   hist_data->Add(hist_ZZ2mu2e11);
   hist_data->Add(hist_ZZ2mu2e12);

   hist_data->SetMarkerColor(kBlack);
   hist_data->SetMarkerStyle(20);
   hist_data->SetMarkerSize(1.7);
   hist_data->SetLineColor(kBlack);
   hist_data->SetLineWidth(1);
   
   /*
     TH1D *hist_HZZ = (TH1D*)hist_HZZ11->Clone();
     hist_HZZ->Add(hist_HZZ12);
   */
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
   
   // Signal
   string infile_HZZ11 = "HZZ11.root";
   TFile *file = new TFile(infile_HZZ11.c_str());
   TH1D *hist_HZZ11e = (TH1D*)file->Get("demo/mass4e_8TeV_low")->Clone();
   hist_HZZ11e->Scale((lumi_11 * xsec_HZZ_11) / nevt_HZZ_11);

   TFile *file = new TFile(infile_HZZ11.c_str());
   TH1D *hist_HZZ11mu = (TH1D*)file->Get("demo/mass4mu_8TeV_low")->Clone();
   hist_HZZ11mu->Scale((lumi_11 * xsec_HZZ_11) / nevt_HZZ_11);

   TFile *file = new TFile(infile_HZZ11.c_str());
   TH1D *hist_HZZ112mu2e = (TH1D*)file->Get("demo/mass2mu2e_8TeV_low")->Clone();
   hist_HZZ112mu2e->Scale((lumi_11 * xsec_HZZ_11) / nevt_HZZ_11);
   
   string infile_HZZ12 = "HZZ12.root";
   TFile *file = new TFile(infile_HZZ12.c_str());
   TH1D *hist_HZZ12e = (TH1D*)file->Get("demo/mass4e_8TeV_low")->Clone();
   hist_HZZ12e->Scale((lumi_12 * xsec_HZZ_12) / nevt_HZZ_12);

   TFile *file = new TFile(infile_HZZ12.c_str());
   TH1D *hist_HZZ12mu = (TH1D*)file->Get("demo/mass4mu_8TeV_low")->Clone();
   hist_HZZ12mu->Scale((lumi_12 * xsec_HZZ_12) / nevt_HZZ_12);

   TFile *file = new TFile(infile_HZZ12.c_str());
   TH1D *hist_HZZ122mu2e = (TH1D*)file->Get("demo/mass2mu2e_8TeV_low")->Clone();
   hist_HZZ122mu2e->Scale((lumi_12 * xsec_HZZ_12) / nevt_HZZ_12);
   
   TH1D * hist_HZZ = (TH1D*)hist_HZZ11e->Clone();
   hist_HZZ->Add(hist_HZZ12e);
   hist_HZZ->Add(hist_HZZ11mu);
   hist_HZZ->Add(hist_HZZ12mu);
   hist_HZZ->Add(hist_HZZ112mu2e);
   hist_HZZ->Add(hist_HZZ122mu2e);

   hist_HZZ->SetLineColor(kRed);
   hist_HZZ->SetLineWidth(2);
   hist_HZZ->SetLineStyle(1);
   
   // TTBar histogram
   // 2011
   string infile_TTBar11 = "TTBar11.root";
   TFile * file = new TFile(infile_TTBar11.c_str());
   TH1D * hist_TTBar11_4e = (TH1D*)file->Get("demo/mass4e_8TeV_low")->Clone();
   TH1D * hist_TTBar11_4mu = (TH1D*)file->Get("demo/mass4mu_8TeV_low")->Clone();
   TH1D * hist_TTBar11_2mu2e = (TH1D*)file->Get("demo/mass2mu2e_8TeV_low")->Clone();
   hist_TTBar11_4e->Scale((lumi_11 * xsec_TTBar_11 * sf_TTBar_11) / nevt_TTBar_11);
   hist_TTBar11_4mu->Scale((lumi_11 * xsec_TTBar_11 * sf_TTBar_11) / nevt_TTBar_11);
   hist_TTBar11_2mu2e->Scale((lumi_11 * xsec_TTBar_11 * sf_TTBar_11) / nevt_TTBar_11);
   
   TH1D * hist_TTBar11 = (TH1D*)hist_TTBar11_4e->Clone();
   hist_TTBar11->Add(hist_TTBar11_4mu);
   hist_TTBar11->Add(hist_TTBar11_2mu2e);
   
   // 2012
   string infile_TTBar12 = "TTBar12.root";
   TFile * file = new TFile(infile_TTBar12.c_str());
   TH1D * hist_TTBar12_4e = (TH1D*)file->Get("demo/mass4e_8TeV_low")->Clone();
   TH1D * hist_TTBar12_4mu = (TH1D*)file->Get("demo/mass4mu_8TeV_low")->Clone();
   TH1D * hist_TTBar12_2mu2e = (TH1D*)file->Get("demo/mass2mu2e_8TeV_low")->Clone();
   hist_TTBar12_4e->Scale((lumi_12 * xsec_TTBar_12) / nevt_TTBar_12);
   hist_TTBar12_4mu->Scale((lumi_12 * xsec_TTBar_12) / nevt_TTBar_12);
   hist_TTBar12_2mu2e->Scale((lumi_12 * xsec_TTBar_12) / nevt_TTBar_12);
   
   TH1D * hist_TTBar12 = (TH1D*)hist_TTBar12_4e->Clone();
   hist_TTBar12->Add(hist_TTBar12_4mu);
   hist_TTBar12->Add(hist_TTBar12_2mu2e);
   
   TH1D * hist_TTBar = (TH1D*)hist_TTBar11->Clone();
   hist_TTBar->Add(hist_TTBar12);
  
   hist_TTBar->SetLineColor(kBlack);
   hist_TTBar->SetFillColor(kGray);
   hist_TTBar->SetLineWidth(2);
   hist_TTBar->SetLineStyle(1);
   
   // Plotting the histogram
   THStack *plot = new THStack("plot", "");
   plot->Add(hist_DY);
   plot->Add(hist_TTBar);
   plot->Add(hist_ZZ4);
   plot->Add(hist_HZZ);
   
   TLegend *legend = new TLegend(0.62, 0.65, 0.82, 0.88);
   legend->SetFillColor(0);
   legend->SetBorderSize(0);
   legend->SetTextFont(42);
   legend->SetTextSize(0.038);
   
   legend->AddEntry(hist_data, "Data", "PE1");
   legend->AddEntry(hist_DY, "Z/#gamma* + X", "f");
   legend->AddEntry(hist_TTBar, "TTBar", "f");
   legend->AddEntry(hist_ZZ4, "ZZ #rightarrow 4l", "f");
   legend->AddEntry(hist_HZZ, "m_{H} = 125 GeV", "f");
   
   TCanvas *c1 = new TCanvas("c1", "", 200, 10, 700, 700);
   hist_data->Draw("PE1");
   plot->Draw("hist");
   hist_data->Draw("PE1 same");
   
   plot->GetXaxis()->SetTitle("m_{4l} [GeV]");
   plot->GetYaxis()->SetTitle("Events / 3 GeV");
   plot->GetYaxis()->SetTitleOffset(1.2);
   plot->SetMaximum(yMax);
   
   TLatex *txt1 = new TLatex();
   txt1->DrawTextNDC(0.15, 0.84, "CMS Open Data");
   TLatex *txt2 = new TLatex();
   txt2->SetTextSize(0.03);
   txt2->SetNDC();
   txt2->SetTextFont(42);
   txt2->DrawLatex(0.14, 0.91, title.c_str());
   
   // Peak fit and statistics
   TF1 *fit = new TF1("fit", "[0] * exp(-0.5*((x - [1])/[2])^2) + [3]*exp(-x/[4])", 110, 150);
   fit->SetParameters(10, 125, 2, 5, 50);
   fit->SetParNames("num_signal_events", "higgs_mass", "peak_width", "num_bkg_events", "decay_constant");
   fit->SetParLimits(0, 0, 1000);
   fit->SetParLimits(2, 0.1, 20);
   fit->SetParLimits(3, 0, 1000);
   fit->SetParLimits(4, 1, 500);
   hist_data->Fit(fit, "R0");
   
   Double_t num_signal_events = fit->GetParameter(0);
   Double_t higgs_mass = fit->GetParameter(1);
   Double_t peak_width = fit->GetParameter(2);
   Double_t num_bkg_events = fit->GetParameter(3);
   Double_t decay_constant = fit->GetParameter(4);
   
   TF1 *bkg = new TF1("bkg", "[0]*exp(-x/[1])", higgs_mass - (2*peak_width), higgs_mass + (2*peak_width));
   bkg->SetParameters(num_bkg_events, decay_constant);
   Double_t B = bkg->Integral(higgs_mass - (2*peak_width), higgs_mass + (2*peak_width));
   Double_t significance = (B > 0) ? (num_signal_events/sqrt(B)) : 0;
   
   cout << fixed << setprecision(2);
   cout << "Measured Higgs Mass: " << higgs_mass << " +/- " << fit->GetParError(1) << " GeV" << endl;
   cout << "Signal Width: " << peak_width << " +/- " << fit->GetParError(2) << " GeV" << endl;
   cout << "Signal Yield: " << num_signal_events << " +/- " << fit->GetParError(0) << " Events" << endl;
   cout << "Significance (S/sqrtB): " << significance << " sigma" << endl;
   cout << "PDG Higgs Mass: 125.25 GeV" << endl;
   cout << "Percent Error: " << ((higgs_mass - 125.25)/125.25)*100 << "%" << endl;
   
   fit->SetLineColor(kBlue);
   fit->SetLineWidth(2);
   fit->Draw("same");
   
   bkg->SetLineColor(kBlue);
   bkg->SetLineStyle(2);
   bkg->Draw("same");
   
   legend->AddEntry(fit, "Signal Fit", "l");
   legend->AddEntry(bkg, "Bkg Fit", "l");
   legend->Draw();
   
   string outfile = "HiggsDiscovery.png";
   c1->SaveAs(outfile.c_str());

}
