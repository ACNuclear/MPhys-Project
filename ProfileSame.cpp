#include "TCanvas.h"
#include "TFile.h"
#include <iostream>
#include "TH2.h"
#include "TH1.h"
#include "TGraph.h"
#include <vector>
#include "TProfile.h"
void ProfileSame() {
	TCanvas canvas("canvas", "Graphs", 800, 500);
	int index = 1;
	std::vector<TGraph*> graphs;
	std::vector<int> colours = {kRed, kBlue, kGreen, kMagenta};
	std::vector<std::string> corrplots = {"align_2_1.root", "align_2_2.root", "align_2_3.root", "align_2_4.root"};
	std::for_each(corrplots.cbegin(), corrplots.cend(), [&colours, &graphs, &index, &canvas](const std::string& rootf) {
		std::string fileloc;
		fileloc = "testbeam-analysis/march2022/output/march2022/202204082012_udp_beamonallquad_Vminus90_6Gev_kit_0_decode/" + rootf;
		TFile file(fileloc.c_str());
		TH2* h = (TH2*)file.Get("Correlations/ATLASPix3_0/correlationX_2D");
		int nbinsx = h->GetNbinsX();
		int nbinsy = h->GetNbinsY();
		auto axis = h->GetYaxis();
		std::vector<double> sddevs;
		TProfile profile("profile3", "Profile plot", nbinsx, 0.0, double(nbinsx));
		for (int i = 1; i <= nbinsx; i++) {
			TProfile prof("profile", "Profile", 1, 0.0, 1.0);
			for (int o = 1; o <= nbinsy; o++) {
				double value = h->GetBinContent(i, o);
				double center = axis->GetBinCenter(o);
				prof.Fill(0.5, center, value);
				profile.Fill(i, center, value);
			}
			double stv = prof.GetBinError(1);
			sddevs.push_back(stv);
		}
		canvas.Clear();
		profile.SetTitle("Profile of the Correlation in X;x [mm]; x_ref [mm]");
		profile.Draw();
		canvas.Update();
		canvas.SaveAs(Form("ProfileLayer0_%d.png", index));

		int n = sddevs.size();
		std::vector<double> x(n);
		for (int z = 0; z < n; z++) {
			x[z] = z + 1;
		}
		TGraph* g = new TGraph(n, &x[0], &sddevs[0]);
		g->SetLineColor(colours[index-1]);
		g->SetTitle("Alignment Error (Layer 0);Xbin Number;Standard Deviation");
		graphs.push_back(g);
		index++;
	});
	canvas.Clear();
	bool first = true;
	std::for_each(graphs.cbegin(), graphs.cend(), [&graphs, &first, &canvas] (TGraph* g2) {
		if (first) {
			g2->Draw("ALP");
			first = false;
		} else {
			g2->Draw("LP SAME");
		}
		canvas.Update();
		graphs.clear();
	});
	canvas.SaveAs("SDDEVS_SAMELAYER0.png");
}

