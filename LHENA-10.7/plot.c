void plot()
{
    TString FN = "R7.6R18";
    TString FT = FN + "Eff.txt";
    auto c=new TCanvas();
    c->SetGrid();
    TGraph *grt = new TGraph(FT,"%lg %*s %*s %lg");
    TGraph *gri = new TGraph(FT,"%lg %*s %*s %*lg %*s %lg");
    TGraph *gro = new TGraph(FT,"%lg %*s %*s %*lg %*s %*lg %*s %lg");
    
    TMultiGraph *mg = new TMultiGraph();
    mg->Add(grt);
    mg->Add(gri);
    mg->Add(gro);
    mg->SetTitle(FN);
    
    
    grt->SetMarkerColor(2);
    grt->SetMarkerStyle(20);
    grt->SetMarkerSize(1.5);
    grt->SetLineWidth(2);
    grt->SetLineColor(2);

    gri->SetMarkerColor(4);
    gri->SetMarkerStyle(20);
    gri->SetMarkerSize(1.5);
    gri->SetLineWidth(2);
    gri->SetLineColor(4);

    gro->SetMarkerColor(1);
    gro->SetMarkerStyle(20);
    gro->SetMarkerSize(1.5);
    gro->SetLineWidth(2);
    gro->SetLineColor(1);

    mg->GetXaxis()->SetTitle("Energy(MeV)");
    mg->GetXaxis()->CenterTitle();
    mg->GetYaxis()->SetTitle("Efficiency(%)");
    mg->GetYaxis()->CenterTitle();
    
    mg->Draw("ALP");

   
}
