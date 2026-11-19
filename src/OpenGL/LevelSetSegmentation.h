#include <math.h>
#include <vector>

using namespace std;

#pragma once

double Delta(double Phi, double Epsilon);
double Heaviside(double Phi, double Epsilon);
double G_function(double gra_magnitude );
void EdgeIndicator(double* GM, double* EdgeMap, int sizeX, int sizeY);
void EdgeIndicator_dx(double* EdgeMap, double* EdgeDxMap, int sizeX, int sizeY);
void EdgeIndicator_dy(double* EdgeMap, double* EdgeDyMap, int sizeX, int sizeY);
void EdgeIndicator_dx(double* EdgeMap, double* EdgeDxMap, int sizeX, int sizeY, double DeltaX);
void EdgeIndicator_dy(double* EdgeMap, double* EdgeDxMap, int sizeX, int sizeY, double DeltaY);
void ImageGradientMagnitude(unsigned char* Image, double* GM, int sizeX, int sizeY);
void ImageGradientMagnitude(unsigned short* Image, double* GM, int sizeX, int sizeY);
void InitializeLevelSetFunc(double* Phi, int sizeX, int sizeY, int OffSet, double Rho);
void LevelSetMethod(double mu, double lamda, double nu, double tau, double* Phi, double* ImageGradient, int sizeX, int sizeY);
void LevelSetMethod_CenDiffer(double mu, double lamda, double nu, double tau, double* Phi, double* ImageGradient, int sizeX, int sizeY);
void LevelSetMethod_CenDiffer(double mu, double lamda, double nu, double tau, double* Phi, double* Edge, int sizeX, int sizeY, int nothing);  // 實用版本
void LevelSetMethod_CenDiffer(double mu, double lamda, double nu, double tau, double* Phi, double* Edge, double* EdgeDx, double*EdgeDy, int sizeX, int sizeY, double DeltaX, double DeltaY); // 經證實沒有幫助

// 改良 Level Set Method, 加入 Shape prior 與 Intensity Prior
//void LevelSetMethod_Iprior(double mu, double lamda, double nu, double tau, double* Phi, double* Edge, double* EdgeDx, double*EdgeDy, int sizeX, int sizeY, vector<int>* FlippedHist);  // 加入 Intensity Prior, 2011/05/23
void LevelSetMethod_Iprior(double mu, double lamda, double nu_s, double nu_e, double tau, double* Phi, double* Edge, double* EdgeDx, double*EdgeDy, int sizeX, int sizeY, double* Pa, double* Pb, int GrayRange, unsigned short* GrayImage);  // 2011/05/25
void LevelSetMethod_Iprior_2(double mu, double lamda, double nu_s, double nu_e, double tau, double* Phi, double* Edge, int sizeX, int sizeY, double* Pa, double* Pb, int GrayRange, unsigned short* GrayImage);  // 2011/06/10, 以效果改善的 Level Set 法為基礎
void LevelSetMethod_Iprior_Rcompetition(double mu, double lamda, double nu_s, double nu_e, double alpha, double tau, double* Phi1, double* Phi2, double* Edge, int sizeX, int sizeY, double* Pa, double* Pb, int GrayRange, unsigned short* GrayImage);
void CoupledLevelSetMethod_Iprior(double mu, double lamda, double nu_s, double nu_e, double alpha, double tau, double* Phi1, double* Phi2, double* Edge, int sizeX, int sizeY, double* Pa, double* Pb, int GrayRange, unsigned short* GrayImage);

void LevelSetMethod_IandSprior(double mu, double lamda, double nu_s, double nu_e, double beta, double tau, double* Phi, double* Edge, int sizeX, int sizeY, double* Pa, double* Pb, int GrayRange, unsigned short* GrayImage, double* ShapePrior);  // 2011/06/22 Shape prior 失敗

// Improved Level Set Method 的相關function
// 文獻中用來萃取牙齒輪廓的 Improved Level Set Method
void ImprovedLevelSetMethod_Singled(double mu, double lamda, double nu, double tau, double* Phi, double* Edge, double* EdgeDx, double*EdgeDy, double beta, double* ShapePrior, double* SPdx, double* SPdy, int sizeX, int sizeY);    // For CT tooth root segmentation
void ImprovedLevelSetMethod_Coupled();

void LevelSetMethod_Coupled(double mu, double lamda, double nu, double tau, double alpha, double* Phi_1, double* Phi_2, double* Edge, double* EdgeDx, double*EdgeDy, int sizeX, int sizeY);   // 未加入 Shape prior & Intensity prior 的版本

void ShapePrior_PartialX(double* ShapePrior, double* SPdx, int sizeX, int sizeY);
void ShapePrior_PartialY(double* ShapePrior, double* SPdy, int sizeX, int sizeY);

void InitializeLevelSetFunc_test(unsigned short* I, int sizeX, int sizeY, int Rho);

// 2011_06_03
// 為了徹底理解 Level Set Method, 必須逐步驗證理論的演進
void MovingFronts_Curvature(double* Phi, int sizeX, int sizeY, double Mu, double Tau); // Moving Fronts
void MovingFronts_Curvature2(double* Phi, double* EdgeMap, int sizeX, int sizeY, double Mu, double Tau); // Moving Front with Edges, 嘗試以 Input Image 的boundary為終止條件
void MovingFronts_Curvature2_2(double* Phi, double* EdgeMap, double* EdgeDx, double* EdgeDy, int sizeX, int sizeY, double Mu, double Tau); // 驗證公式-2, 散度項展開(效果較差)
void MovingFronts_Curvature2_3(double* Phi, double* EdgeMap, int sizeX, int sizeY, double Nu, double Tau);  // 俗稱 GAC , 加入 梯度絕對值 & 常速度(經實驗, 這2項不如不加)
void MovingFronts_Curvature3(double* Phi, double* EdgeMap, int sizeX, int sizeY, double Mu, double Nu, double Tau);   // Additional term : Constant speed force = Nu*Edge indicator
