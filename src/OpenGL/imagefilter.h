
#include <stdlib.h>
#include <math.h>
#include <vector>


using namespace std;

#pragma once

enum IP_Fcontroller
{
	IP_WAIT,
	//IP_GRAY_SCALE,
	IP_POWER_LAW,
	IP_HE,
	IP_MEAN1,
	IP_MEAN2,
	IP_AR_MEAN,
	IP_HAR_MEAN,
	IP_CTHAR_MEAN,
	IP_MEDIAN,
	IP_ADP_MEDIAN,
	IP_HBOOST,
	IP_GRD,
	IP_NEG,
	IP_DFT,
	IP_SHIFT,
	IP_IDTF,
	IP_BNDRJT,
};

struct FloatingImage // 用來存 Phi 的資訊
{
	int width;      // 影像寬
	int height;     // 影像高
	double *data;   // Level set function Phi 的值
	bool status;
};

struct GrayScale    //存灰階圖的資料結構
{
	int width;      //影像寬
	int height;     //影像高
	unsigned short *data;   //影像的像素資料
	bool status;
};

struct Kernel
{
	int size;        //kernel capcity = size*size
	float *element;  //kernel element
};

class GS_Image       //合併灰階影像的空間域與頻率域資料結構
{
private:
	int width;
	int height;

	bool Spatial_status;
	short* Spatial_Data;

	bool Frequency_status;
	double* Real;
	double* Imaginary;
	short* Spectrum;
	
public:
	GS_Image(void);
	~GS_Image(void);

	bool Init_Spatial(int , int);
	bool Init_Frequency(int , int);
	bool Release_Spatial(void);
	bool Release_Frequency(void);

	short* GetSpatialData(void);
	double* GetFrequencyReal(void);
	double* GetFrequencyImaginary(void);
	short* GetFrequencySpectrum(void);
};

class Frequency_2DImage  //定義 2D 的頻率域影像
{
private:
	double *Real;   
	double *Imaginary;
	short* Spectrum;
	int width;
	int height;
	bool status;

public:
	Frequency_2DImage(void);
	~Frequency_2DImage(void);

	Frequency_2DImage(int ,int );
	bool Initialize(int, int );
	bool Release(void);
	bool NotEmpty(void);
	int Size_X(void);
	int Size_Y(void);
	double* GetRealPart(void);
	double* GetImaginaryPart(void);
	short* GetSpectrum(void);
	bool CalSpectrum(void);
};

class ImageFloatingCoord
{
public:
	double x, y;
};

class ImageCoord
{
public:
	unsigned int x, y;
};

class RegionElement
{
public:
	ImageCoord Coord;
	bool Up, Low, Right, Left;

public:
	RegionElement();
	~RegionElement();
};

class ImageRegion
{
public:
	//vector<RegionElement> Tests;
	vector<ImageCoord> Elements; 
	int Ele_Num;

public:
	ImageRegion();
	~ImageRegion();

	void AddElement(ImageCoord);
	bool IsMember(ImageCoord);
};

class /*__declspec(dllimport) */ImageFilter  
{
public:
	//===========================影像處理作業3================================//

	//double* My_Cos;   //為了減少計算時間而自訂的 Cosine look up table
	//double* My_Sin;   //為了減少計算時間而自訂的 Sine   look up table
	//int Precision;   //Lookup table 的精確度

	Frequency_2DImage uv_Image;  //測試用

public:
	void WORK(enum IP_Fcontroller, GrayScale* Image);  //改造計畫的重要腳色!!

	void FilterGrayscale(unsigned char*, unsigned short*, int, int);
	void FilterGrayscale(int*, unsigned short*, int, int);  //input為 int type 的 RGB image
	//void FilterGrayscale_cv(char*, unsigned short*, int, int); 
	unsigned short RGB_GrayScale(int ,int ,int);         //將RGB轉成0~255間的灰階值

	void FilterMeanmethod(unsigned short*,int ,int);         //影像均值化處理
	void FilterMeanmethod_2(unsigned short*,int ,int);       //影像均值化處理2
	void FilterArithmeticMean(unsigned short*,int ,int, int ,int);     //可決定 m&n 的均值化
	void FilterGeometricMean(unsigned short*,int ,int, int ,int);      //幾何平滑化 , m&n 可決定
	void FilterHarmonicMean(unsigned short*,int ,int, int ,int);       //簡諧平滑化 , m&n 可決定
	void FilterContraHarmonicMean(unsigned short*,int ,int, int ,int, double); 
	void FilterMedian(unsigned short*,int ,int);             //中值化
	void FilterAdaptiveMedian(unsigned short*,int ,int, int);     //適應性中值化

	void FilterPolar(unsigned short*, int, int, int);        //影像二值化處理
	void FilterLaplacian(unsigned short*, int, int);         //find boundary in binary image(0 for black & 255 for white)
	void FilterOptimization(unsigned short*, int ,int);      //一次處理:平滑化 + 二值化(門檻值50) + Laplacian 
	void FilterKernel(unsigned short*, int, int, float*, int);  //對灰階影像做2D kernel運算

	void FilterBinaryDilation(unsigned short*, int ,int);    //二元影像，物體擴張測試
	void FilterBinaryErosion(unsigned short*, int ,int);     //二元影像，物體侵蝕測試

	void FilterBinary_HaMT(unsigned short*, int ,int , float*, int, unsigned short*);    //二元影像，Hit and Miss Transform 演算法  
	void FilterBinary_ORing(CArray<unsigned short*, unsigned short*>, unsigned short*, int, int);    //二元影像，粗線化 演算法

	void FilterHistogramEqualization(unsigned short* ,int ,int);   //灰階影像直方圖均化
	void FilterHistogramEqualization_f(double* ,int ,int);   //灰階影像直方圖均化, 強化梯度影像

	void FilterHigh_boost(unsigned short* ,int ,int, float);       //High-boosting 濾波
	void FilterGradient(unsigned short*,int ,int);                 //影像梯度 = 一階微分
	void FilterGradient_CenDiff(unsigned short*,int ,int);        // 用中央差分法
	void FilterNegative(unsigned short*,int ,int);                 //負片濾波
	void FilterPower_Law_Transform(unsigned short*,int ,int, double, double);   //Power-Law Transform    

	void Filter_2D_DFT(short*, double*, double*, int, int);      //將影像從 Spatial Domain 轉換到 Frequency Domain
	//void Filter_2D_DFT(short*, short, short);  //試圖加速的 DFT ....
	void Filter_2D_Center(short*, int, int);   //將頻率域之影像原點平移到影像中心
	void Filter_2D_IDFT(short*, double*, double*, int, int);       //將影像從 Frequency Domain 轉換到 Spatial Domain
	void FilterFreq_BrjFilter(double*, double*, float, float, int, int);     //頻率域的頻寬濾波
	void FilterFreq_HpFilter(double*, double*, float, int, int);             //頻率域的高通濾波
	void FilterFreq_LpFilter(double*, double*, float, int, int);             //頻率域的低通濾波
	void FilterNotchFilter(double*, double*, float, int, int, int, int);    //Notch Filter

	void FilterED_Sobel(unsigned short*, int ,int);               //Sobel邊界偵測
	void FilterED_Sobel_Diagonal(unsigned short*, int ,int);      //Sobel斜方向邊界偵測
	void FilterED_LoG_Approxi(unsigned short*, int ,int);                //Laplacian of Gaussian function
	void FilterED_LoG(unsigned short*, int ,int, int);
	void FilterED_Laplace(unsigned short*, int ,int);

	void RegionGrowing(unsigned short* Image, int w, int h, ImageCoord* Seeds, int seednum, int threshold);
	void RegionGrowing_8(unsigned short* Image, int w, int h, ImageCoord* Seeds, int seednum, int threshold);

	void CorrectRegionGrowing(unsigned short* Image, int w, int h, ImageCoord* Seeds, int seednum, int threshold);
	void CorrectRegionGrowing(unsigned short* Image, int w, int h, ImageCoord* Seeds, int seednum, int threshold, ImageRegion* GrowRegions);
	void CorrectRegionGrowing(unsigned short* Image, int w, int h, ImageCoord* Seeds, int seednum, unsigned int* thresholds, ImageRegion* GrowRegions); // 實用版
	void CorrectRegionGrowing_withoutFlowing(unsigned short* Image, int w, int h, ImageCoord* Seeds, int seednum, int T_i, int T_t);

	//void SearchRegionContour(unsigned short* image, int width, int height, ImageRegion* Region, ImageRegion* Contour, unsigned short threshold);
	//void SearchRegionContour_2(unsigned short* image, int width, int height, ImageRegion* Region, ImageRegion* Contour, unsigned short threshold);
	void SearchRegionContour_3(unsigned short* image, int width, int height, ImageRegion* Region, ImageRegion* Contour, unsigned short threshold);
	void SearchRegionContour_4(unsigned short* image, int width, int height, ImageRegion* Contour);

	void DeleteRegionPole(int width, int height, int seednum, ImageRegion* GrowRegions);  // 失敗...
	void SetImageBoundary(unsigned short* Image, int w, int h);  // 將影像的邊界像素灰階質設為0, 防止四近鄰邊產生意外終止
	void SetImageBoundary(unsigned char* Image, int w, int h);

	void StdDeviationTransform(unsigned short* Image, int w, int h, int f_size);       
	void StdDeviationStretch(unsigned short* Image, int w, int h, int f_size);
	void RegionGrowingWithDev(unsigned short* Image, int w, int h, ImageCoord* Seeds, int seednum, int threshold, int f_size);
	void AdaptiveRegionGrowing(unsigned short* Image, int w, int h, ImageCoord* Seeds, int seednum);

	void ImageHistogram(unsigned char*, int, int, int*, int);      //計算影像的Histogram
	void ImageHistogram(unsigned short*, int, int, int*, int);     //計算影像的Histogram
	int FindHistogramMin(int*, int);   // 找出 直方圖分布 中的最小灰階值
	int CalHistogramDistriNum(int*, int);  // 找出分布率 >0 的灰階值
	void ShiftHistogramMin2Zero(unsigned short*, int, int, int);    // 梯度影像在直方圖均化後, 將背景色歸0

	double SC_Interpolate(double f_a, double f_b, double a, double b, double x );   //簡單的線性內插
	double Abs(double); //絕對值

	bool IsOutside(unsigned int width, unsigned int height, int x, int y);

	//void CalZeroLevelInnerContour(double* Phi, int w, int h, ImageRegion* InnerContour);  // 計算 Level Map 中 Zero curve 的內側輪廓, 真正的 Zero curve 要內插計算
	void CalZeroLevelInnerContour_Random(double* Phi, int w, int h, ImageRegion* InnerContour);  // 簡單的輪廓尋邊法, 無順序
	void SetInitialLevelSetMap(double* Phi, int w, int h);
	void CalInitialLevelSetMap(double* Phi, int w, int h, double Rho);
	int InterpolateFloatingContour(double* Phi, int w, int h, vector<ImageFloatingCoord>* Contour);

	void CalContinuousPts2D(vector<ImageCoord>* Source, vector<ImageCoord>* Target);
	void DefineInnerRegionofPhi( ImageCoord Seed, int size_X, int size_Y, double* Phi, double Rho); // 前提是Boundary為封閉線
	void DefineInnerRegionofROIphi(ImageCoord Seed, int size_X, int size_Y, double* Phi, double Rho, ImageCoord Origin);
	void DefineInitialLevelSet(vector<ImageCoord>* Boundary, ImageCoord Seed, int size_X, int size_Y, double* Phi, double Rho);  // 依據封閉輪廓, 定義完整的 initial level set map, 有缺點, 不完全有效

	//================= 搜尋指定寬度的範圍 ==================
	void SearchDiscs(vector<ImageCoord>* Pts, vector<int>* Discs_X, vector<int>* Discs_Y, int Radius, int w, int h);     // 計算帶狀區域(無濾點)
	void CreateDiscinImage(unsigned short* Image, int w, int h, int radius);       // 測試用而已
	void CreateRangeMap(vector<int>* Discs_X, vector<int>* Discs_Y, bool* Map, int w, int h);  // 帶狀區域濾點
	void CalLocalHistogram(unsigned short* Image, bool* Map, int w, int h, int* Hist);   // 計算帶狀區域的 Histogram
	void HistogramPostProcess(int* Hist, int n);   // 濾除極端值
	void HistogramPostProcess2(int* Hist, int n);
	void HistogramPostProcess3(double* back, double* obj, int factor, int L);
	void HistogramRemoveMin(double* Hist, int L);
	int FlippedHistogram(int* Hist, int n);        // Histogram鏡射
	void FlippedHistogram(double* Histogram, int n);
	void HistogramNormalization(int* Hist, int Factor, int Num, double* NormalizedHist);     // Histogram 單位化
	

	//================= 將區域成長的空洞補滿 ====================
	void RegionCompensation(int n, ImageRegion* Regions, vector<ImageCoord>* Compensation, unsigned short* Image, int w, int h);

	//================= 更新 Shape prior & Intensity prior 的 函式 ====================
	void UpdateIntensityPrior(unsigned short* image, double* Phi, int sizeX, int sizeY, int radius, vector<ImageCoord>* Contour, int* obj, int* bac, int* objarea, int* bacarea);
	void UpdateIntensityPrior_Coupled(unsigned short* image, double* Phi1, double* Phi2, int sizeX, int sizeY, int radius, vector<ImageCoord>* Contour, int* obj, int* bac, int* objarea, int* bacarea);

	//================= 201106417, 以下的每一招都是希望... =================
	void Thresholding(unsigned short* Image, int sizeX, int sizeY, int threshold);
	void Thresholding(unsigned char* Volume, int sizeX, int sizeY, int sizeZ, int threshold);

public:
	ImageFilter(void);
public:
	~ImageFilter(void);
};
