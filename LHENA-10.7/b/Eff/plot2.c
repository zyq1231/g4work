void plot2() {
    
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

    // ==================== 新的三组完整效率曲线 ====================
    const Int_t nPoints = 8;
    Double_t energy[nPoints] = {
       0.12, 0.265, 0.41, 0.55, 0.695, 1.0, 1.5, 2.0
    };

     // 第一组数据
    Double_t eff0[nPoints];
    Double_t eff1[nPoints];
    Double_t originalEff1[nPoints] = {
        24.9729, 24.6806, 24.5843, 24.537, 24.6184, 24.6723, 24.8919, 24.8824
    };

    for(int i=0; i<nPoints; i++) {
        
        eff1[i] = originalEff1[i]*0.6643;
    }

     // 第二组数据
    Double_t eff2[nPoints];
    Double_t originalEff2[nPoints] = {
        19.3885, 18.2621, 17.3008, 16.5246, 15.8613, 14.6575, 13.0937, 11.8452
    };
    for(int i=0; i<nPoints; i++) {
        eff2[i] = originalEff2[i]*0.7679;
    }

    // 第三组数据
    Double_t eff3[nPoints];
    Double_t originalEff3[nPoints] = {
        5.5844, 6.4185, 7.2835, 8.0124, 8.7571, 10.0148, 11.7982, 13.0372
    };
    for(int i=0; i< nPoints; i++) {
        eff3[i] = originalEff3[i]-4.5524;
        eff0[i] = originalEff3[i] * 0.4318;
    }

    // 创建图形对象
    TGraph *gr0 = new TGraph(nPoints, energy, eff0);
    TGraph *gr1 = new TGraph(nPoints, energy, eff1);
    TGraph *gr2 = new TGraph(nPoints, energy, eff2);
    TGraph *gr3 = new TGraph(nPoints, energy, eff3);

    // 设置曲线样式
    gr0->SetLineColor(kBlack);
    gr0->SetLineWidth(3);
    gr0->SetLineStyle(1);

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
    mg->Add(gr0, "L");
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

    // //添加图例（确保所有变量都在当前作用域内）
    // TLegend *leg = new TLegend(0.7, 0.55, 0.95, 0.9);
    // // leg->SetHeader("Data Sets","C");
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

    // ==================== 创建两列图例 ====================
    // 创建主图例框架
    // TLegend *leg = new TLegend(0.6, 0.55, 0.95, 0.9);
    // leg->SetTextSize(0.035);
    // leg->SetTextFont(42);
    // leg->SetBorderSize(0);
    // leg->SetFillStyle(0);
    // leg->SetFillColor(0);
    
    // // 创建两个子图例（模拟数据和实验数据）
    // TLegend *leg_sim = new TLegend(0.6, 0.7, 0.8, 0.9);
    // TLegend *leg_exp = new TLegend(0.8, 0.7, 0.95, 0.9);
    
    // // 设置子图例样式
    // leg_sim->SetTextSize(0.035);
    // leg_sim->SetTextFont(42);
    // leg_sim->SetBorderSize(0);
    // leg_sim->SetFillStyle(0);
    // leg_sim->SetFillColor(0);
    
    // leg_exp->SetTextSize(0.035);
    // leg_exp->SetTextFont(42);
    // leg_exp->SetBorderSize(0);
    // leg_exp->SetFillStyle(0);
    // leg_exp->SetFillColor(0);
    
    // // 添加模拟数据到左列
    // leg_sim->SetHeader("Simulation", "C");
    // leg_sim->AddEntry(gr0, "Total", "l");
    // leg_sim->AddEntry(gr1, "Scaled Total", "l");
    // leg_sim->AddEntry(gr2, "Scaled Inter", "l");
    // leg_sim->AddEntry(gr3, "Scaled Outer", "l");
    
    // // 添加实验数据到右列
    // leg_exp->SetHeader("Experiment", "C");
    // leg_exp->AddEntry(grRef1, "Total", "p");
    // leg_exp->AddEntry(grRef2, "Inter", "p");
    // leg_exp->AddEntry(grRef3, "Outer", "p");
    
    // // 绘制两个图例
    // leg_sim->Draw();
    // leg_exp->Draw();

    c->Update();
}