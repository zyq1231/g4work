void plot4() {
    
   gStyle->SetFrameLineWidth(2);
    gStyle->SetLineWidth(2); 
    
    auto c = new TCanvas("c1", "Efficiency Data Comparison", 800, 600);
    gPad->SetRightMargin(0.08);
    gPad->SetLeftMargin(0.15);
    gPad->SetBottomMargin(0.15);
    gPad->SetTopMargin(0.08);

    // ==================== 原始三组参考数据点 ====================
    const Int_t refPoints1 = 5;
    Double_t refEnergy1[refPoints1] = {0.695, 0.55, 0.410, 0.265, 0.12};
    Double_t refEnergyErrors1[refPoints1] = {0.055, 0.05, 0.045, 0.035, 0.025};
    Double_t refEff1[refPoints1] = {16.3, 16.3, 16.3, 16.4, 16.4};
    Double_t refEffErrors1[refPoints1] = {0.2, 0.2, 0.2, 0.3, 0.3};

    const Int_t refPoints2 = 5;
    Double_t refEnergy2[refPoints2] = {0.695, 0.55, 0.410, 0.265, 0.12};
    Double_t refEnergyErrors2[refPoints2] = {0.055, 0.05, 0.045, 0.035, 0.025};
    Double_t refEff2[refPoints2] = {12.13, 12.69, 13.41, 13.98, 14.7};
    Double_t refEffErrors2[refPoints2] = {0.17, 0.18, 0.19, 0.27, 0.28};

    const Int_t refPoints3 = 5;
    Double_t refEnergy3[refPoints3] = {0.695, 0.55, 0.410, 0.265, 0.12};
    Double_t refEnergyErrors3[refPoints3] = {0.055, 0.05, 0.045, 0.035, 0.025};
    Double_t refEff3[refPoints3] = {4.17, 3.64, 2.96, 2.42, 1.8};
    Double_t refEffErrors3[refPoints3] = {0.06, 0.05, 0.04, 0.05, 0.03};

    TGraphErrors *grRef1 = new TGraphErrors(refPoints1, refEnergy1, refEff1, refEnergyErrors1, refEffErrors1);
    TGraphErrors *grRef2 = new TGraphErrors(refPoints2, refEnergy2, refEff2, refEnergyErrors2, refEffErrors2);
    TGraphErrors *grRef3 = new TGraphErrors(refPoints3, refEnergy3, refEff3, refEnergyErrors3, refEffErrors3);
    
    grRef1->SetMarkerColor(kRed);
    grRef1->SetMarkerStyle(20);
    grRef1->SetMarkerSize(2);
    grRef1->SetLineColor(kRed);
    grRef1->SetLineWidth(3);

    grRef2->SetMarkerColor(kBlue);
    grRef2->SetMarkerStyle(21);
    grRef2->SetMarkerSize(2);
    grRef2->SetLineColor(kBlue);
    grRef2->SetLineWidth(3);

    grRef3->SetMarkerColor(kGreen);
    grRef3->SetMarkerStyle(22);
    grRef3->SetMarkerSize(2);
    grRef3->SetLineColor(kGreen);
    grRef3->SetLineWidth(3);

    // ==================== 从第一个文件读取数据 ====================
    const Int_t nPoints = 116;
    Double_t energy[nPoints];
    Double_t originalEff1[nPoints], originalEff2[nPoints], originalEff3[nPoints];

    ifstream infile("LHENA_Sim_Eff.txt");
    if (!infile.is_open()) {
        cout << "Error: Cannot open file Eff.txt" << endl;
        return;
    }

    string line;
    int i = 0;
    while (getline(infile, line) && i < nPoints) {
        istringstream iss(line);
        string temp;
        
        iss >> temp;
        energy[i] = stod(temp);
        
        iss >> temp; iss >> temp;  // 跳过标签
        iss >> originalEff1[i];
        
        iss >> temp;  // 跳过标签
        iss >> originalEff2[i];
        
        iss >> temp;  // 跳过标签
        iss >> originalEff3[i];
        
        i++;
    }
    infile.close();

    // ==================== 处理第一个文件的数据 ====================
    Double_t eff1[nPoints], eff2[nPoints], eff3[nPoints];
    for(int i=0; i<nPoints; i++) {
        eff1[i] = originalEff1[i]*0.724;
        eff2[i] = originalEff2[i]*0.848;
        eff3[i] = eff1[i]-eff2[i];
    }

    // ==================== 从第二个文件读取数据 ====================
    Double_t originalEff4[nPoints], originalEff5[nPoints], originalEff6[nPoints];

    ifstream infile1("LHENA_Sim_pipe_Eff.txt");
    if (!infile1.is_open()) {
        cout << "Error: Cannot open file Eff_pipe.txt" << endl;
        return;
    }

    string line1;
    int j = 0;
    while (getline(infile1, line1) && j < nPoints) {
        istringstream iss(line1);
        string temp;
        
        iss >> temp;  // 读取第一列（可能是能量，但这里不使用）
        iss >> temp;  // 读取第二列
        
        iss >> temp;  // 跳过标签
        iss >> originalEff4[j];
        
        iss >> temp;  // 跳过标签
        iss >> originalEff5[j];
        
        iss >> temp;  // 跳过标签
        iss >> originalEff6[j];  // 修正：使用 j 而不是 i
        
        j++;
    }
    infile1.close();

    // ==================== 处理第二个文件的数据 ====================
    Double_t eff4[nPoints], eff5[nPoints], eff6[nPoints], eff7[nPoints];
    for(int i=0; i<nPoints; i++) {
        eff4[i] = originalEff4[i]*0.724;
        eff5[i] = originalEff5[i]*0.848;
        eff6[i] = eff4[i] - eff5[i];
        eff7[i] = originalEff4[i];
    }

    // ==================== 创建图形对象 ====================
    // TGraph *gr1 = new TGraph(nPoints, energy, eff1);
    // TGraph *gr2 = new TGraph(nPoints, energy, eff2);
    // TGraph *gr3 = new TGraph(nPoints, energy, eff3);
    TGraph *gr4 = new TGraph(nPoints, energy, eff4);
    TGraph *gr5 = new TGraph(nPoints, energy, eff5);
    TGraph *gr6 = new TGraph(nPoints, energy, eff6);
    TGraph *gr7 = new TGraph(nPoints, energy, eff7);

    // 设置曲线样式
    // gr1->SetLineColor(kRed); gr1->SetLineWidth(3); gr1->SetLineStyle(7);
    // gr2->SetLineColor(kBlue); gr2->SetLineWidth(3); gr2->SetLineStyle(7);
    // gr3->SetLineColor(kGreen); gr3->SetLineWidth(3); gr3->SetLineStyle(7);
    gr4->SetLineColor(kRed); gr4->SetLineWidth(3); gr4->SetLineStyle(7);  // 改为不同线型区分
    gr5->SetLineColor(kBlue); gr5->SetLineWidth(3); gr5->SetLineStyle(7);
    gr6->SetLineColor(kGreen); gr6->SetLineWidth(3); gr6->SetLineStyle(7);
    gr7->SetLineColor(kBlack); gr7->SetLineWidth(3); gr7->SetLineStyle(1);

    // ==================== 创建并绘制多图对象 ====================
    TMultiGraph *mg = new TMultiGraph();
    mg->SetTitle("");
    
    // 添加元素
    // mg->Add(gr1, "L");
    // mg->Add(gr2, "L");
    // mg->Add(gr3, "L");
    mg->Add(gr4, "L");
    mg->Add(gr5, "L");
    mg->Add(gr6, "L");
    mg->Add(gr7, "L");
    mg->Add(grRef1, "P");
    mg->Add(grRef2, "P");
    mg->Add(grRef3, "P");

    mg->Draw("A");
    
    // 设置坐标轴
    mg->GetXaxis()->SetLimits(0.05, 5);
    mg->SetMinimum(0);
    mg->SetMaximum(30);
    mg->GetXaxis()->SetTitle("Energy (MeV)");
    mg->GetYaxis()->SetTitle("Efficiency (%)");
    mg->GetXaxis()->CenterTitle();
    mg->GetYaxis()->CenterTitle();
    mg->GetXaxis()->SetTitleSize(0.06);
    mg->GetYaxis()->SetTitleSize(0.06);
    mg->GetXaxis()->SetLabelSize(0.05);
    mg->GetYaxis()->SetLabelSize(0.05);
    gPad->SetLogx(1);

    // 建议添加图例来区分不同的曲线
    TLegend *leg = new TLegend(0.15, 0.7, 0.4, 0.9);
    // leg->AddEntry(gr1, "Sim1 Total", "l");
    // leg->AddEntry(gr2, "Sim1 Inter", "l");
    // leg->AddEntry(gr3, "Sim1 Outer", "l");
    leg->AddEntry(gr4, "Sim2 Total", "l");
    leg->AddEntry(gr5, "Sim2 Inter", "l");
    leg->AddEntry(gr6, "Sim2 Outer", "l");
    leg->AddEntry(grRef1, "Exp Total", "p");
    leg->AddEntry(grRef2, "Exp Inter", "p");
    leg->AddEntry(grRef3, "Exp Outer", "p");
    leg->SetBorderSize(0);
    leg->SetFillStyle(0);
    leg->Draw();

    c->Update();
}