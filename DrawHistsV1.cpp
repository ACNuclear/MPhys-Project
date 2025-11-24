#include <iostream>
#include <array>
#include <tuple>
#include <string>
#include <algorithm>
#include "TFile.h"
#include "TH2.h"
#include "TCanvas.h"

void DrawHists(void) {
	using HistoPlot = std::tuple<std::string>;
	std::array<HistoPlot, 2> ArrayHists = {std::make_tuple("hPixelEfficiency"),std::make_tuple("hPixelEfficiencyMatrix")};

	TFile file("testbeam-analysis/march2022/output/march2022/202204082012_udp_beamonallquad_Vminus90_6Gev_kit_0_decode/align_1_2.root", "READ");
	TCanvas canvas("canvas", "Histograms", 800, 500);
	std::for_each(ArrayHists.cbegin(), ArrayHists.cend(), [&file, &canvas](const HistoPlot &thisPlot) {
		auto [name] = thisPlot;
		std::string fileloc = "AnalysisEfficiency/ATLASPix3_1/" + name;
		TH1* h = (TH1*)file.Get(fileloc.c_str());
		canvas.Clear();
		h->Draw("HIST");
		canvas.Update();
		canvas.SaveAs((name + ".png").c_str());
	});
};
