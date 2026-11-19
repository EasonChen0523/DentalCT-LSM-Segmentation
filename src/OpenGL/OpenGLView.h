// OpenGLView.h : COpenGLView 類別的介面
//


#pragma once

#include "OpenGLDoc.h"
#include "gl/gl.h"
#include "gl/glu.h"
#include "gl/glut.h"
#include "gl/glaux.h"
#include "gl/glew.h"

#include <string>
#include <vector>
#include <fstream>
#include "ImageFilter.h"

#include "cv/cv.h"
#include "cv/highgui.h"

#include "Snake.h"
#include "ThresholdDlg.h"
#include "MyDlg2.h"

#include "LevelSetSegmentation.h"

using namespace std;

/* 8 bit, color or gray - deprecated, use CV_LOAD_IMAGE_ANYCOLOR */
#define CV_LOAD_IMAGE_UNCHANGED  -1
/* 8 bit, gray */
#define CV_LOAD_IMAGE_GRAYSCALE   0
/* 8 bit unless combined with CV_LOAD_IMAGE_ANYDEPTH, color */
#define CV_LOAD_IMAGE_COLOR       1
/* any depth, if specified on its own gray */
#define CV_LOAD_IMAGE_ANYDEPTH    2
/* by itself equivalent to CV_LOAD_IMAGE_UNCHANGED
but can be modified with CV_LOAD_IMAGE_ANYDEPTH */
#define CV_LOAD_IMAGE_ANYCOLOR    4

class Vertex
{
public:
	GLdouble x;
	GLdouble y;
	GLdouble z;
};

class COpenGLView : public CView
{
public:
	ImageFilter Test;  //ImageFilter 動態函式連結庫測試
	AUX_RGBImageRec* BMPsource;
	GrayScale* Grayimage;
	bool Status;
	bool GetBoundary;  //是否取得邊界
	unsigned char* Test_image;

	//========= 讀檔&寫檔的改良 =======//
	IplImage* cvImage;
	IplImage* cvThresholding;
	IplImage* cvEllipseFit;

	

	///////////////////////////
	//RGBimage* Testsource;
	GLuint testtex;

	//影像處理作業2
	int L;
	int* Original_Histogram;
	int* Processed_Histogram;
	GLfloat* buffer;

	//影像處理作業3
	Frequency_2DImage uv_Image;
	GS_Image Image;
	
	

protected: // 僅從序列化建立
	COpenGLView();
	DECLARE_DYNCREATE(COpenGLView)

// 屬性
public:
	COpenGLDoc* GetDocument() const;
	/************************************************************************/
	/* OpenGL                                                               */
	/************************************************************************/
public:
	GLdouble	aspect_ratio;
	GLfloat		n_Range;
	GLfloat		lightpos[4];
	GLfloat		ambientLight[4];
	GLfloat		diffuseLight[4];
	GLfloat		specular[4];
	GLfloat		specref[4];
	GLfloat		mat_shininess[1];

	Vertex Reference;
	Vertex Move;
	GLfloat scale;

	GLdouble x,y,z;
	GLint *viewport;
	GLdouble *modelview;
	GLdouble *projection;

	bool Selec;
	int X,Y;
	//區域成長門檻值
	unsigned int Threshold;

	vector<ImageCoord> Seeds;
	ImageRegion* GrowRegions;
	ImageRegion* RegionContours;
	vector<unsigned int> GrowThresholds;

	ImageCoord Histogram_start, Histogram_end;
	bool Enable_LineHisto;

	//將輪廓存為檔案
	int Idx;
	fstream Contourfile;
	//vector<vector<int>> Uni;
	//vector<int> U2;

	// Level Set Segmentation
	GrayScale* ZLSImage;
	double* Phi;
	double* Igra;
	double* EdgeMap;
	double* EdgeDxMap;
	double* EdgeDyMap;
	double mu, lamda, nu, tau;

	// 2011/05/10
	//ImageRegion NegativeLevelSet;
	ImageRegion N_LevelSetContour;
	bool Pen;
	double* InitialPhi;
	double* PrecedingPhi;
	vector<ImageFloatingCoord> ZeroLevel;
	vector<Vertex> ZeroLevel3d;
	Vertex RU, RL, LU, LL;

	// 2011/05/22
	// ShapePrior
	double* ShapePrior;
	double* ShapePriorDx;
	double* ShapePriorDy;
	bool Prior;

	// 2011/05/23
	// Intensity Prior
	unsigned char* PrecedingImage;
	int* BackgroundHistogram;
	int* ObjectHistogram;
	double* NormalizedBackgroundHist;
	double* NormalizedObjectHist;
	int BacArea;
	int ObjArea;
	int InnerArea;

	// 2011/05/25
	// Use Tool
	vector<ImageCoord> RegionCompensation;
	vector<ImageCoord> InitialZeroCurvePts;
	double BitMapSpacing;

	// 2011/05/31 Prior整合
	vector<ImageCoord> CurrentContour;
	ImageRegion FullRegion;
	double* CurrentPhi;
	double* LastPhi;
	int LSMtimes;

	// 2011/06/13
	vector<vector<Vertex>> ToothVertices;
	double Zspacing;

	// 2011/06/21 Coupled Level Set Method
	vector<vector<ImageCoord>> InitialBoundaryPhi_1;
	vector<vector<ImageCoord>> InitialBoundaryPhi_2;

	ImageRegion Coupled_Contour1;
	ImageRegion Coupled_Contour2;

		// Coupled Level Set 1 要使用的 Intensity prior
		double* N_C_1_B_Hist;
		double* N_C_1_O_Hist;
		int C_1_BacArea;
		int C_1_ObjArea;
		vector<ImageFloatingCoord> Coupled_ZeroCurve_1;
		vector<Vertex> Coupled_ZeroCurve3d_1;

		// Coupled Level Set 2 要使用的 Intensity prior
		double* N_C_2_B_Hist;
		double* N_C_2_O_Hist;
		int C_2_BacArea;
		int C_2_ObjArea;
		vector<ImageFloatingCoord> Coupled_ZeroCurve_2;
		vector<Vertex> Coupled_ZeroCurve3d_2;

	bool Branching;
	bool IsShow_contour;
	
	/************************************************************************/
	/* OpenGL End                                                           */
	/************************************************************************/
// 作業
public:

// 覆寫
public:
	virtual void OnDraw(CDC* pDC);  // 覆寫以描繪此檢視
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// 程式碼實作
public:
	virtual ~COpenGLView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 產生的訊息對應函式
protected:
	DECLARE_MESSAGE_MAP()
	/************************************************************************/
	/* OpenGL Message & Function                                            */
	/************************************************************************/
public:
	afx_msg int		OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg BOOL	OnEraseBkgnd(CDC* pDC);
	afx_msg void	OnDestroy();
	afx_msg void	OnSize(UINT nType, int cx, int cy);

	virtual	BOOL	SetupPixelFormat(void);
	virtual	BOOL	SetupViewport(int cx , int cy);
	virtual	BOOL	SetupViewingTransform(void);
	virtual	BOOL	PreRenderScene(void){return TRUE;}
	virtual void	RenderStockScene(void);
	virtual void    RenderDICOMimage(void);

	//==================ImageFilter測試==========
	void LoadBMPTextures_cv(IplImage*);
	void LoadBMPTextures(AUX_RGBImageRec*);
	void LoadGrayTextures(GrayScale*);
	void LoadDICOMTexture(unsigned char* Image, int sizeX, int sizeY, GLuint* tex);  // 用來設定 DICOM 影像為材質
	GLuint texture;
	GLuint graytexture;

	void ToothEllipseFit(IplImage* cvImage);

	//================= 換算成 3d 座標 =================
	void CalZeroLevelPt3d(vector<ImageFloatingCoord>* Zeros, vector<Vertex>* Zeros3d, Vertex RU, Vertex LU, Vertex RL, Vertex LL);
	void CalZeroLevelPt3d(vector<ImageFloatingCoord>* Zeros, vector<Vertex>* Zeros3d, Vertex RU, Vertex LU, Vertex RL, Vertex LL, int sizeX, int sizeY);
	void DrawSpheres(vector<Vertex>* Pts);
	void DrawColorfulSpheres(vector<Vertex>* Pts, float r, float g, float b);

/*	enum IP_Fcontroller
	{
		IP_WAIT,
		IP_GRAY_SCALE,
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
	}*/
	IP_Fcontroller IP;  //濾波函式的中繼站。

private:
	BOOL			InitializeOpenGL();
	void			SetError(int e);
	HGLRC			m_hRC;
	CDC*			m_pDC;
	static const char* const _ErrorStrings[];
	const char* m_ErrorString;
	/************************************************************************/
	/* OpenGL Message & Function End                                        */
	/************************************************************************/
	afx_msg void OnFileOpen();
	afx_msg void OnFilterPolar();
	afx_msg void OnFilter();
	afx_msg void OnFilterLaplacian();
	afx_msg void OnFilterOptimization();
	afx_msg void OnFilterBinarydilation();
	afx_msg void OnFilterBnaryerosion();
	afx_msg void OnFilterBinary_HaMT();
	afx_msg void OnFilterBinaryThicken();  //Thickening still has bug!!

	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnCombineImageboundary();
	afx_msg void OnFileSaveAs();
	afx_msg void OnFilterBinarythinning();

public:
	afx_msg void OnFilterHistogramequalization();
	afx_msg void OnFilterStandardlaplaciansharpening();
	afx_msg void OnFilterGradient();
	afx_msg void OnFilterMedian();
	afx_msg void OnFilterNegative();
	afx_msg void OnFilterPowerLaw();
	afx_msg void OnFilterHigher();

public:
	afx_msg void OnSpatialAdaptiveMedian();
public:
	afx_msg void OnFrequencyDFT();
public:
	afx_msg void OnFrequency_IDFT();
public:
	afx_msg void OnFrequencyBandreject();
public:
	afx_msg void OnTransformGrayscale();
public:
	afx_msg void OnUpdateTransformGrayscale(CCmdUI *pCmdUI);
public:
	afx_msg void OnFrequencyHighpass();
public:
	afx_msg void OnFrequencyLowpass();
public:
	afx_msg void OnFrequencyNotch();
public:
	afx_msg void OnEdgedetectionSobel();
public:
	afx_msg void OnEdgedetectionSobelDiagonal();
public:
	afx_msg void OnEdgedetectionSpatial_LOG();
public:
	afx_msg void OnEdgedetectionLog();
public:
	afx_msg void OnSpatialThresholding();
	afx_msg void OnDentalfuncionRegiongrowing();
	afx_msg void OnDentalfuncionRegiongrowingcombine();
	afx_msg void OnSelectiontest();  // Success!!
	afx_msg void OnUpdateSelectiontest(CCmdUI *pCmdUI);
	afx_msg void OnSelectiontestClear();
	afx_msg void OnUpdateSelectiontestClear(CCmdUI *pCmdUI);
	afx_msg void OnDentalfuncionRegiongrowing_8();
	afx_msg void OnDentalfuncionStddev();
	afx_msg void OnDentalfuncionRegiongrowingwithstddev();
	afx_msg void OnDentalfuncionStdDevStretch();
public:
	afx_msg void OnDentalfuncionAdaptiveregiongrowing();
public:
	afx_msg void OnDentalfuncionCombineadaptiveregiongrowing();
	afx_msg void OnSnakeGreedy();
	afx_msg void OnUpdateSnakeGreedy(CCmdUI *pCmdUI);
	afx_msg void OnSpatialFindmax();
	afx_msg void OnDentalfuncionThresholdvalue();
	afx_msg void OnInfoRegionsnum();
	afx_msg void OnDentalfuncionGetregioncontour();
	afx_msg void OnDentalfuncionSavecontour2file();
	afx_msg void OnDentalfuncionBlacttowhite();
	afx_msg void OnEdgedetectionLaplacian();
	afx_msg void OnSnakeLevelset();
	afx_msg void OnSnakeContour();
	afx_msg void OnUpdateSnakeContour(CCmdUI *pCmdUI);
	afx_msg void OnSelectiontestPen();
	afx_msg void OnSelectiontestSetlevelmap();
	afx_msg void OnUpdateSelectiontestSetlevelmap(CCmdUI *pCmdUI);
	afx_msg void OnMenu32886();
	afx_msg void OnUpdateMenu32886(CCmdUI *pCmdUI);
	afx_msg void OnSnakeImprovedlevelset();
	afx_msg void OnSnakeUseshapeprior();
	afx_msg void OnUpdateSnakeUseshapeprior(CCmdUI *pCmdUI);
	afx_msg void OnSnakeSetintensityprior();
	afx_msg void OnUpdateSnakeSetintensityprior(CCmdUI *pCmdUI);
	afx_msg void OnDentalfuncionRogioncompensation();
	afx_msg void OnSelectiontestSetinitiallevel();
	afx_msg void OnSelectiontestSetlevel();
	afx_msg void OnInfoShowcurrentcontour();
	afx_msg void OnSnakeLevelSetIprior()/*OnSnakeLevelset32894()*/;
	afx_msg void OnHistogramAroundcontour();
	afx_msg void OnSnakeSavezerocurve();
	afx_msg void On32898();
	afx_msg void OnInfoShowcontournumbers();
	afx_msg void OnInfoShowdicom();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnSnakeClearallcontour();
	afx_msg void OnInfoShowroiarea();
	afx_msg void OnResetROI();
	afx_msg void OnHistogramRoiphi();
	afx_msg void OnSnakeLevelsetsandiprior();
	afx_msg void OnSelectiontestSetphi1boundary();
	afx_msg void OnSelectiontestSetphi2boundary();
	afx_msg void OnSelectiontestSetcoupledlevelmap();
	afx_msg void OnSnakeCoupledlevelset();
	afx_msg void OnSnakeCoupledcontour();
	afx_msg void OnInfoChangecoe();
	afx_msg void OnInfoShowinterpolatingcontour();
	afx_msg void OnHistogramVolume();
};

#ifndef _DEBUG  // OpenGLView.cpp 中的偵錯版本
inline COpenGLDoc* COpenGLView::GetDocument() const
   { return reinterpret_cast<COpenGLDoc*>(m_pDocument); }
#endif

