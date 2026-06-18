void plot3() {
    
    gStyle->SetFrameLineWidth(2);  // 设置坐标轴框架的线宽
    gStyle->SetLineWidth(2); 
    // 创建画布
    auto c = new TCanvas("c1", "Efficiency Data Comparison", 800, 600);
    gPad->SetRightMargin(0.08);
    gPad->SetLeftMargin(0.15);
    gPad->SetBottomMargin(0.15);
    gPad->SetTopMargin(0.08);

    // ==================== 原始三组参考数据点（带误差棒）====================
    // 第一组参考数据点 (蓝色圆形)
    const Int_t refPoints1 = 5;
    Double_t refEnergy1[refPoints1] = {0.695, 0.55, 0.410, 0.265, 0.12};
    Double_t refEnergyErrors1[refPoints1] = {0.055, 0.05, 0.045, 0.035, 0.025};
    Double_t refEff1[refPoints1] = {16.3, 16.3, 16.3, 16.4, 16.4};
    Double_t refEffErrors1[refPoints1] = {0.2, 0.2, 0.2, 0.3, 0.3};

    // 第二组参考数据点 (红色方形)
    const Int_t refPoints2 = 5;
    Double_t refEnergy2[refPoints2] = {0.695, 0.55, 0.410, 0.265, 0.12};
    Double_t refEnergyErrors2[refPoints2] = {0.055, 0.05, 0.045, 0.035, 0.025};
    Double_t refEff2[refPoints2] = {12.13, 12.69, 13.41, 13.98, 14.7};
    Double_t refEffErrors2[refPoints2] = {0.17, 0.18, 0.19, 0.27, 0.28};

    // 第三组参考数据点 (绿色三角形)
    const Int_t refPoints3 = 5;
    Double_t refEnergy3[refPoints3] = {0.695, 0.55, 0.410, 0.265, 0.12};
    Double_t refEnergyErrors3[refPoints3] = {0.055, 0.05, 0.045, 0.035, 0.025};
    Double_t refEff3[refPoints3] = {4.17, 3.64, 2.96, 2.42, 1.8};
    Double_t refEffErrors3[refPoints3] = {0.06, 0.05, 0.04, 0.05, 0.03};

    // 创建带误差的TGraphErrors对象（确保变量在后续可访问）
    TGraphErrors *grRef1 = new TGraphErrors(refPoints1, refEnergy1, refEff1, refEnergyErrors1, refEffErrors1);
    TGraphErrors *grRef2 = new TGraphErrors(refPoints2, refEnergy2, refEff2, refEnergyErrors2, refEffErrors2);
    TGraphErrors *grRef3 = new TGraphErrors(refPoints3, refEnergy3, refEff3, refEnergyErrors3, refEffErrors3);
    
    // 设置样式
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

    // ==================== 从文件读取数据 ====================
    const Int_t nPoints = 8;
    Double_t energy[nPoints];
    Double_t originalEff1[nPoints];  // 第四列数据 (totalratio)
    Double_t originalEff2[nPoints];  // 第六列数据 (interratio)  
    Double_t originalEff3[nPoints];  // 第八列数据 (outerratio)

    // 读取数据文件
    ifstream infile("Eff.txt");
    if (!infile.is_open()) {
        cout << "Error: Cannot open file Eff.txt" << endl;
        return;
    }

    string line;
    int i = 0;
    while (getline(infile, line) && i < nPoints) {
        // 使用字符串流解析每行数据
        istringstream iss(line);
        string temp;
        double value;
        
        // 读取第一列 (energy)
        iss >> temp;
        energy[i] = stod(temp);
        
        // 读取并跳过第二、三列 (totalratio标签)
        iss >> temp;
        iss >> temp;
        
        // 读取第四列 (totalratio值)
        iss >> originalEff1[i];
        
        // 读取并跳过第五列 (interratio标签)
        iss >> temp;
        
        // 读取第六列 (interratio值)
        iss >> originalEff2[i];
        
        // 读取并跳过第七列 (outerratio标签)
        iss >> temp;
        
        // 读取第八列 (outerratio值)
        iss >> originalEff3[i];
        
        i++;
    }
    infile.close();

    // 打印读取的数据用于验证
    cout << "Read data from file:" << endl;
    for (int i = 0; i < nPoints; i++) {
        cout << "Energy: " << energy[i] 
             << ", Total: " << originalEff1[i]
             << ", Inter: " << originalEff2[i] 
             << ", Outer: " << originalEff3[i] << endl;
    }

    // ==================== 处理效率数据 ====================
    // 第一组数据
    Double_t eff0[nPoints];
    Double_t eff1[nPoints];
    for(int i=0; i<nPoints; i++) {
        eff1[i] = originalEff1[i];
    }

     // 第二组数据
    Double_t eff2[nPoints];
    for(int i=0; i<nPoints; i++) {
        eff2[i] = originalEff2[i];
    }

    // 第三组数据
    Double_t eff3[nPoints];
    for(int i=0; i< nPoints; i++) {
        eff3[i] = originalEff3[i];
        // eff0[i] = originalEff3[i] * 0.4318;
    }

    // 创建图形对象
    // TGraph *gr0 = new TGraph(nPoints, energy, eff0);
    TGraph *gr1 = new TGraph(nPoints, energy, eff1);
    TGraph *gr2 = new TGraph(nPoints, energy, eff2);
    TGraph *gr3 = new TGraph(nPoints, energy, eff3);

    // 设置曲线样式
    // gr0->SetLineColor(kBlack);
    // gr0->SetLineWidth(3);
    // gr0->SetLineStyle(1);

    gr1->SetLineColor(kRed);
    gr1->SetLineWidth(3);
    gr1->SetLineStyle(7);

    gr2->SetLineColor(kBlue);
    gr2->SetLineWidth(3);
    gr2->SetLineStyle(7);

    gr3->SetLineColor(kGreen);
    gr3->SetLineWidth(3);
    gr3->SetLineStyle(7);

    // ==================== 创建并绘制多图对象 ====================
    TMultiGraph *mg = new TMultiGraph();
    mg->SetTitle("");
    
    // 添加元素（注意顺序影响显示层次）
    // mg->Add(gr0, "L");
    mg->Add(gr1, "L");
    mg->Add(gr2, "L");
    mg->Add(gr3, "L");
    mg->Add(grRef1, "P");
    mg->Add(grRef2, "P");
    mg->Add(grRef3, "P");

    mg->Draw("A");
    
    // 设置坐标范围
    mg->GetXaxis()->SetLimits(0.05, 5);
    mg->GetXaxis()->SetTitleOffset(1.2);
    gPad->SetLogx(1);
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
    mg->GetXaxis()->SetTitleOffset(1);  // 默认约1.0，增大值增加距离
    mg->GetYaxis()->SetTitleOffset(1); 

    // // 添加图例
    // TLegend *leg = new TLegend(0.7, 0.55, 0.95, 0.9);
    // leg->AddEntry(gr0, "Sim_Total", "l");
    // leg->AddEntry(gr1, "Sim_Scale_Total", "l");
    // leg->AddEntry(gr2, "Sim_Scale_Inter", "l");
    // leg->AddEntry(gr3, "Sim_Scale_Outer", "l");
    // leg->AddEntry(grRef1, "Exp_Total", "p");
    // leg->AddEntry(grRef2, "Exp_Inter", "p");
    // leg->AddEntry(grRef3, "Exp_Outer", "p");
    // leg->SetBorderSize(0);
    // leg->SetFillStyle(0);
    // leg->Draw();

    c->Update();
}