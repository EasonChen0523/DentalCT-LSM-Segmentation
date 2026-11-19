// OpenGLView.cpp : COpenGLView 類別的實作
//

#include "stdafx.h"
#include "stdlib.h"
#include "OpenGL.h"

#include "OpenGLDoc.h"
#include "OpenGLView.h"
#include <fstream>
#include <vector>

using namespace std;

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

/************************************************************************/
/* OpenGL                                                               */
/************************************************************************/
const char* const COpenGLView::_ErrorStrings[]=
{
	("No Error"),
	("Unable to get a DC"),
	("ChoosePixelFormat failed"),
	("SelectPixelFormat failed"),
	("wglCreateContext failed"),
	("wglMakeCurrent failed"),
	("wglDeleteContext failed"),
	("SwapBuffers failed"),
};
/************************************************************************/
/* OpenGL End                                                           */
/************************************************************************/

// COpenGLView

IMPLEMENT_DYNCREATE(COpenGLView, CView)

BEGIN_MESSAGE_MAP(COpenGLView, CView)
	// 標準列印命令
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
	/************************************************************************/
	/* OpenGL                                                               */
	/************************************************************************/
	ON_WM_SIZE()
	ON_WM_CREATE()
	ON_WM_ERASEBKGND()
	ON_WM_DESTROY()
	/************************************************************************/
	/* OpenGL End                                                           */
	/************************************************************************/
	ON_COMMAND(ID_FILE_OPEN, &COpenGLView::OnFileOpen)
	ON_COMMAND(ID_FILTER_POLAR, &COpenGLView::OnFilterPolar)
	ON_COMMAND(ID_FILTER_, &COpenGLView::OnFilter)
	ON_COMMAND(ID_FILTER_LAPLACIAN, &COpenGLView::OnFilterLaplacian)
	ON_COMMAND(ID_FILTER_OPTIMIZATION, &COpenGLView::OnFilterOptimization)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSEWHEEL()
	ON_COMMAND(ID_COMBINE_IMAGEBOUNDARY, &COpenGLView::OnCombineImageboundary)
	ON_COMMAND(ID_FILE_SAVE_AS, &COpenGLView::OnFileSaveAs)
	ON_COMMAND(ID_FILTER_BINARYDILATION, &COpenGLView::OnFilterBinarydilation)
	ON_COMMAND(ID_FILTER_BNARYEROSION, &COpenGLView::OnFilterBnaryerosion)
	ON_COMMAND(ID_FILTER_BINARY, &COpenGLView::OnFilterBinary_HaMT)
	ON_COMMAND(ID_FILTER_BINARY32782, &COpenGLView::OnFilterBinaryThicken)
	ON_COMMAND(ID_FILTER_BINARYTHINNING, &COpenGLView::OnFilterBinarythinning)
	ON_COMMAND(ID_FILTER_HISTOGRAMEQUALIZATION, &COpenGLView::OnFilterHistogramequalization)
	ON_COMMAND(ID_FILTER_STANDARDLAPLACIANSHARPENING, &COpenGLView::OnFilterStandardlaplaciansharpening)
	ON_COMMAND(ID_FILTER_GRADIENT, &COpenGLView::OnFilterGradient)
	ON_COMMAND(ID_FILTER_MEDIAN, &COpenGLView::OnFilterMedian)
	ON_COMMAND(ID_FILTER_NEGATIVE, &COpenGLView::OnFilterNegative)
	ON_COMMAND(ID_FILTER_POWER, &COpenGLView::OnFilterPowerLaw)
	ON_COMMAND(ID_FILTER_HIGHER, &COpenGLView::OnFilterHigher)
	ON_COMMAND(ID_Menu32832, &COpenGLView::OnSpatialAdaptiveMedian)
	ON_COMMAND(ID_FREQUENCY_DFT, &COpenGLView::OnFrequencyDFT)
	ON_COMMAND(ID_FREQUENCY_IDFT, &COpenGLView::OnFrequency_IDFT)
	ON_COMMAND(ID_FREQUENCY_BANDREJECT, &COpenGLView::OnFrequencyBandreject)
	ON_COMMAND(ID_TRANSFORM_GRAYSCALE, &COpenGLView::OnTransformGrayscale)
	ON_UPDATE_COMMAND_UI(ID_TRANSFORM_GRAYSCALE, &COpenGLView::OnUpdateTransformGrayscale)
	ON_COMMAND(ID_FREQUENCY_HIGHPASS, &COpenGLView::OnFrequencyHighpass)
	ON_COMMAND(ID_FREQUENCY_LOWPASS, &COpenGLView::OnFrequencyLowpass)
	ON_COMMAND(ID_FREQUENCY_NOTCH, &COpenGLView::OnFrequencyNotch)
	ON_COMMAND(ID_EDGEDETECTION_SOBEL, &COpenGLView::OnEdgedetectionSobel)
	ON_COMMAND(ID_EDGEDETECTION_SOBEL32854, &COpenGLView::OnEdgedetectionSobelDiagonal)
	ON_COMMAND(ID_EDGEDETECTION_SPATIAL, &COpenGLView::OnEdgedetectionSpatial_LOG)
	ON_COMMAND(ID_EDGEDETECTION_LOG, &COpenGLView::OnEdgedetectionLog)
	ON_COMMAND(ID_SPATIAL_THRESHOLDING, &COpenGLView::OnSpatialThresholding)
	ON_COMMAND(ID_DENTALFUNCION_REGIONGROWING, &COpenGLView::OnDentalfuncionRegiongrowing)
	ON_COMMAND(ID_DENTALFUNCION_REGIONGROWINGCOMBINE, &COpenGLView::OnDentalfuncionRegiongrowingcombine)
	ON_COMMAND(ID_SELECTIONTEST_SELECT, &COpenGLView::OnSelectiontest)
	ON_UPDATE_COMMAND_UI(ID_SELECTIONTEST_SELECT, &COpenGLView::OnUpdateSelectiontest)
	ON_COMMAND(ID_SELECTIONTEST_CLEAR, &COpenGLView::OnSelectiontestClear)
	ON_UPDATE_COMMAND_UI(ID_SELECTIONTEST_CLEAR, &COpenGLView::OnUpdateSelectiontestClear)
	ON_COMMAND(ID_DENTALFUNCION_REGIONGROWING32863, &COpenGLView::OnDentalfuncionRegiongrowing_8)
	ON_COMMAND(ID_DENTALFUNCION_STDDEV, &COpenGLView::OnDentalfuncionStddev)
	ON_COMMAND(ID_DENTALFUNCION_REGIONGROWINGWITHSTDDEV, &COpenGLView::OnDentalfuncionRegiongrowingwithstddev)
	ON_COMMAND(ID_DENTALFUNCION_ADAPTIVEREGIONGROWING, &COpenGLView::OnDentalfuncionAdaptiveregiongrowing)
	ON_COMMAND(ID_DENTALFUNCION_COMBINEADAPTIVEREGIONGROWING, &COpenGLView::OnDentalfuncionCombineadaptiveregiongrowing)
	
	ON_COMMAND(ID_DENTALFUNCION_STDDEVSTRETCH, &COpenGLView::OnDentalfuncionStdDevStretch)
	ON_COMMAND(ID_SNAKE_GREEDY, &COpenGLView::OnSnakeGreedy)
	ON_UPDATE_COMMAND_UI(ID_SNAKE_GREEDY, &COpenGLView::OnUpdateSnakeGreedy)
	ON_COMMAND(ID_SPATIAL_FINDMAX, &COpenGLView::OnSpatialFindmax)
	ON_COMMAND(ID_DENTALFUNCION_THRESHOLDVALUE, &COpenGLView::OnDentalfuncionThresholdvalue)
	ON_COMMAND(ID_INFO_REGIONSNUM, &COpenGLView::OnInfoRegionsnum)
	ON_COMMAND(ID_DENTALFUNCION_GETREGIONCONTOUR, &COpenGLView::OnDentalfuncionGetregioncontour)
	ON_COMMAND(ID_DENTALFUNCION_SAVECONTOUR2FILE, &COpenGLView::OnDentalfuncionSavecontour2file)
	ON_COMMAND(ID_DENTALFUNCION_BLACTTOWHITE, &COpenGLView::OnDentalfuncionBlacttowhite)
	ON_COMMAND(ID_EDGEDETECTION_LAPLACIAN, &COpenGLView::OnEdgedetectionLaplacian)
	ON_COMMAND(ID_SNAKE_LEVELSET, &COpenGLView::OnSnakeLevelset)
	ON_COMMAND(ID_SNAKE_CONTOUR, &COpenGLView::OnSnakeContour)
	ON_UPDATE_COMMAND_UI(ID_SNAKE_CONTOUR, &COpenGLView::OnUpdateSnakeContour)
	ON_COMMAND(ID_SELECTIONTEST_PEN, &COpenGLView::OnSelectiontestPen)
	ON_COMMAND(ID_SELECTIONTEST_SETLEVELMAP, &COpenGLView::OnSelectiontestSetlevelmap)
	ON_UPDATE_COMMAND_UI(ID_SELECTIONTEST_SETLEVELMAP, &COpenGLView::OnUpdateSelectiontestSetlevelmap)
	ON_COMMAND(ID_Menu32886, &COpenGLView::OnMenu32886)
	ON_UPDATE_COMMAND_UI(ID_Menu32886, &COpenGLView::OnUpdateMenu32886)
	ON_COMMAND(ID_SNAKE_IMPROVEDLEVELSET, &COpenGLView::OnSnakeImprovedlevelset)
	ON_COMMAND(ID_SNAKE_USESHAPEPRIOR, &COpenGLView::OnSnakeUseshapeprior)
	ON_UPDATE_COMMAND_UI(ID_SNAKE_USESHAPEPRIOR, &COpenGLView::OnUpdateSnakeUseshapeprior)
	ON_COMMAND(ID_SNAKE_SETINTENSITYPRIOR, &COpenGLView::OnSnakeSetintensityprior)
	ON_UPDATE_COMMAND_UI(ID_SNAKE_SETINTENSITYPRIOR, &COpenGLView::OnUpdateSnakeSetintensityprior)
	ON_COMMAND(ID_DENTALFUNCION_ROGIONCOMPENSATION, &COpenGLView::OnDentalfuncionRogioncompensation)
	ON_COMMAND(ID_SELECTIONTEST_SETINITIALLEVEL, &COpenGLView::OnSelectiontestSetinitiallevel)
	ON_COMMAND(ID_SELECTIONTEST_SETLEVEL, &COpenGLView::OnSelectiontestSetlevel)
	ON_COMMAND(ID_INFO_SHOWCURRENTCONTOUR, &COpenGLView::OnInfoShowcurrentcontour)
	ON_COMMAND(ID_SNAKE_LEVELSET32894, &COpenGLView::OnSnakeLevelSetIprior/*OnSnakeLevelset32894*/)
	ON_COMMAND(ID_HISTOGRAM_AROUNDCONTOUR, &COpenGLView::OnHistogramAroundcontour)
	ON_COMMAND(ID_SNAKE_SAVEZEROCURVE, &COpenGLView::OnSnakeSavezerocurve)
	ON_COMMAND(ID_32898, &COpenGLView::On32898)
	ON_COMMAND(ID_INFO_SHOWCONTOURNUMBERS, &COpenGLView::OnInfoShowcontournumbers)
	ON_COMMAND(ID_INFO_SHOWDICOM, &COpenGLView::OnInfoShowdicom)
	ON_WM_KEYDOWN()
	ON_COMMAND(ID_SNAKE_CLEARALLCONTOUR, &COpenGLView::OnSnakeClearallcontour)
	ON_COMMAND(ID_INFO_SHOWROIAREA, &COpenGLView::OnInfoShowroiarea)
	ON_COMMAND(ID_Menu32905, &COpenGLView::OnResetROI)
	ON_COMMAND(ID_HISTOGRAM_ROIPHI, &COpenGLView::OnHistogramRoiphi)
	ON_COMMAND(ID_SNAKE_LEVELSETSANDIPRIOR, &COpenGLView::OnSnakeLevelsetsandiprior)
	ON_COMMAND(ID_SELECTIONTEST_SETPHI1BOUNDARY, &COpenGLView::OnSelectiontestSetphi1boundary)
	ON_COMMAND(ID_SELECTIONTEST_SETPHI2BOUNDARY, &COpenGLView::OnSelectiontestSetphi2boundary)
	ON_COMMAND(ID_SELECTIONTEST_SETCOUPLEDLEVELMAP, &COpenGLView::OnSelectiontestSetcoupledlevelmap)
	ON_COMMAND(ID_SNAKE_COUPLEDLEVELSET, &COpenGLView::OnSnakeCoupledlevelset)
	ON_COMMAND(ID_SNAKE_COUPLEDCONTOUR, &COpenGLView::OnSnakeCoupledcontour)
	ON_COMMAND(ID_INFO_CHANGECOE, &COpenGLView::OnInfoChangecoe)
	ON_COMMAND(ID_INFO_SHOWINTERPOLATINGCONTOUR, &COpenGLView::OnInfoShowinterpolatingcontour)
	ON_COMMAND(ID_HISTOGRAM_VOLUME, &COpenGLView::OnHistogramVolume)
	END_MESSAGE_MAP()

// COpenGLView 建構/解構

COpenGLView::COpenGLView()
{
	/************************************************************************/
	/* OpenGL                                                               */
	/************************************************************************/
	n_Range = 200.0f;

	lightpos[0]     =1.0;	lightpos[1]     =1.0;	lightpos[2]     =1.0;	lightpos[3]     =0.0;
	ambientLight[0] =0.0;	ambientLight[1] =0.0;	ambientLight[2] =0.0;	ambientLight[3] =1.0; 
	diffuseLight[0] =0.85;	diffuseLight[1] =0.85;	diffuseLight[2] =0.85;	diffuseLight[3] =1.0;
	specular[0]     =0.85;	specular[1]     =0.85;	specular[2]     =0.85;	specular[3]     =1.0;
	specref[0]      =0.25;	specref[1]      =0.25;	specref[2]      =0.25;	specref[3]      =0.0;

	mat_shininess[0] = 256;
	/************************************************************************/
	/* OpenGL End                                                           */
	/************************************************************************/

	Status = false;   //讀入BMP，判斷為TRUE。　未讀入BMP，判斷為FALSE
	Grayimage = new GrayScale;
	Grayimage->status = false;

	//Testsource = new RGBimage;
	//Testsource->status = false;

	viewport = new GLint[4];
	modelview = new GLdouble[16];
	projection = new GLdouble[16];
	scale = 1.0;
	x = 1.0;
	y = 1.0;
	z = 1.0;

	//影像處理作業2
	L = 256;
	Original_Histogram = new int[L];
	Processed_Histogram = new int[L];

	buffer = NULL;

	//ImageProcessing HW3 new function//
	IP = IP_WAIT;

	// Dental Project
	Selec = false;

	// 改良
	cvImage = NULL;

	Enable_LineHisto = false;
	Histogram_start.x = Histogram_start.y = 0;
	Histogram_end.x = Histogram_end.y = 0;

	Test_image = NULL;

	Threshold = 0;
	GrowRegions = NULL;
	RegionContours = NULL;
	GrowThresholds.clear();

	Idx = 0;
	Contourfile.open("Contour.txt",ios::out);

	Phi = NULL;
	Igra = NULL;
	ZLSImage = NULL;

	EdgeMap = NULL;
	EdgeDxMap = NULL;
	EdgeDyMap = NULL;

	tau = 5.0;
	mu = 0.04;
	lamda = 1.5;
	nu = 1.5;

	Pen = false;
	InitialPhi = NULL;
	PrecedingPhi = NULL;

	ShapePrior = NULL;
	ShapePriorDx = NULL;
	ShapePriorDy = NULL;

	Prior = FALSE;

	PrecedingImage = NULL;
	BackgroundHistogram = NULL;
	ObjectHistogram = NULL;
	NormalizedBackgroundHist = NULL;
	NormalizedObjectHist = NULL;

	InitialZeroCurvePts.clear();

	CurrentPhi = NULL;
	LastPhi = NULL;

	LSMtimes = 0;
	BacArea = 0;
	ObjArea = 0;

	N_C_1_B_Hist = NULL;
	N_C_1_O_Hist = NULL;
	C_1_BacArea = 0;
	C_1_ObjArea = 0;

	N_C_2_B_Hist = NULL;
	N_C_2_O_Hist = NULL;
	C_2_BacArea = 0;
	C_2_ObjArea = 0;

	Branching = FALSE;

	IsShow_contour = FALSE;
}

COpenGLView::~COpenGLView()
{
	if(Status)
	{
		//delete[] BMPsource->data;
		//delete BMPsource;
	}
	if(Grayimage->status)
	{
		delete[] Grayimage->data;
		delete Grayimage;
	}

	delete[] viewport;
	delete[] modelview;
	delete[] projection;

	//影像處理作業2
	delete []Original_Histogram;
	delete []Processed_Histogram;

	if(buffer!=NULL)
		delete []buffer;

	//改良
	if(cvImage != NULL)
		cvReleaseImage(&cvImage);

	Contourfile.close();

	if (Phi!=NULL)
		delete[] Phi;
	
	if (Igra!=NULL)
		delete[] Igra;
	
	if(ZLSImage!=NULL)
		delete[] ZLSImage;

	if (EdgeMap != NULL)
		delete[] EdgeMap;

	if (EdgeDxMap)
		delete[] EdgeDxMap;

	if (EdgeDyMap)
		delete[] EdgeDyMap;

	if(InitialPhi != NULL)
		delete[] InitialPhi;

	if(PrecedingPhi != NULL)
		delete[] PrecedingPhi;

	if (ShapePrior != NULL)
		delete[] ShapePrior;

	if (ShapePriorDx != NULL)
		delete[] ShapePriorDx;

	if(ShapePriorDy != NULL)
		delete[] ShapePriorDy;

	if(PrecedingImage != NULL)
		delete[] PrecedingImage;

	if(BackgroundHistogram != NULL)
		delete[] BackgroundHistogram;

	if(ObjectHistogram != NULL)
		delete[] ObjectHistogram;

	if(CurrentPhi != NULL)
		delete[] CurrentPhi;

	if(LastPhi != NULL)
		delete[] LastPhi;

	if(NormalizedObjectHist != NULL)
		delete[] NormalizedObjectHist;

	if(NormalizedBackgroundHist != NULL)
		delete[] NormalizedBackgroundHist;

	if (N_C_1_B_Hist != NULL)
		delete[] N_C_1_B_Hist;

	if (N_C_1_O_Hist != NULL)
		delete[] N_C_1_O_Hist;

	if (N_C_2_B_Hist != NULL)
		delete[] N_C_2_B_Hist;

	if (N_C_2_O_Hist != NULL)
		delete[] N_C_2_O_Hist;
}

BOOL COpenGLView::PreCreateWindow(CREATESTRUCT& cs)
{
	/************************************************************************/
	/* OpenGL                                                               */
	/************************************************************************/
	cs.style |= WS_CLIPSIBLINGS | WS_CLIPCHILDREN;
	return CView::PreCreateWindow(cs);
	/************************************************************************/
	/* OpenGL End                                                           */
	/************************************************************************/
}

// COpenGLView 描繪

void COpenGLView::OnDraw(CDC* /*pDC*/)
{
	COpenGLDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	/************************************************************************/
	/* OpenGL                                                               */
	/************************************************************************/
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	PreRenderScene();

	glPushMatrix();
	//RenderStockScene();
	RenderDICOMimage();
	glPopMatrix();

	glFinish();

	if(FALSE == SwapBuffers(m_pDC->GetSafeHdc()))
		SetError(7);
	/************************************************************************/
	/* OpenGL End                                                           */
	/************************************************************************/
}


// COpenGLView 列印

BOOL COpenGLView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// 預設的準備列印程式碼
	return DoPreparePrinting(pInfo);
}

void COpenGLView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 加入列印前額外的初始設定
}

void COpenGLView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 加入列印後的清除程式碼
}


// COpenGLView 診斷

#ifdef _DEBUG
void COpenGLView::AssertValid() const
{
	CView::AssertValid();
}

void COpenGLView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

COpenGLDoc* COpenGLView::GetDocument() const // 內嵌非偵錯版本
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(COpenGLDoc)));
	return (COpenGLDoc*)m_pDocument;
}
#endif //_DEBUG


// COpenGLView 訊息處理常式
/************************************************************************/
/* OpenGL Setting                                                       */
/************************************************************************/
int COpenGLView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;
	InitializeOpenGL();
	return 0;
}

void COpenGLView::OnDestroy()
{
	CView::OnDestroy();

	// TODO: 在此加入您的訊息處理常式程式碼

	if(FALSE == ::wglMakeCurrent(0,0))
		SetError(2);

	if(FALSE == ::wglDeleteContext(m_hRC))
		SetError(6);

	if(m_pDC)
	{
		delete m_pDC;
	}
}

BOOL COpenGLView::OnEraseBkgnd(CDC* pDC)
{
	// TODO: 在此加入您的訊息處理常式程式碼和 (或) 呼叫預設值
	return TRUE;// CView::OnEraseBkgnd(pDC);
}

void COpenGLView::OnSize(UINT nType, int cx, int cy)
{
	GLfloat	Left, Right;
	GLfloat	Bottom, Top;
	GLfloat	Near, Far;
	GLfloat Scale;
	CView::OnSize(nType, cx, cy);

	// TODO: 在此加入您的訊息處理常式程式碼
	if(cx <= 0 || cy <= 0)
		return;

	SetupViewport(cx,cy);

	aspect_ratio = (GLdouble)cx / (GLdouble)cy;

	if(cx > cy)
	{
		Scale  = cy / n_Range;
		Top    = n_Range;
		Bottom = -Top;
		Right  = (n_Range*cx) / cy;
		Left   = -Right;
		Far	   = 100*n_Range;
		Near   = -Far;
	}
	else
	{
		Scale  = cx / n_Range;
		Top    = (n_Range*cy) / cx;
		Bottom = -Top;
		Right  = n_Range;
		Left   = -Right;
		Far	   = 100*n_Range;
		Near   = -Far;
	}

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(Left,Right,Bottom,Top,Near,Far);
	SetupViewingTransform();
}

void COpenGLView::SetError(int e)
{
	if(_ErrorStrings[0] == m_ErrorString)
		m_ErrorString = _ErrorStrings[e];
}

BOOL COpenGLView::InitializeOpenGL()
{
	m_pDC = new CClientDC(this);

	if(NULL == m_pDC)
	{
		SetError(1);
		return FALSE;
	}

	if(!SetupPixelFormat())
		return FALSE;

	if(0 == (m_hRC = ::wglCreateContext(m_pDC->GetSafeHdc())))
	{
		SetError(4);
		return FALSE;
	}

	if(FALSE == ::wglMakeCurrent(m_pDC->GetSafeHdc(),m_hRC))
	{
		SetError(5);
		return FALSE;
	}

	glClearColor(0.f,0.f,0.f,0.f);

	glClearDepth(1.f);

	glEnable(GL_DEPTH_TEST);
	glFrontFace(GL_CCW);
	glEnable(GL_CULL_FACE);

	// Enable lighting
	//glEnable(GL_LIGHTING);

	// Setup and enable light 0
	glLightfv(GL_LIGHT0,GL_POSITION,lightpos);
	glLightfv(GL_LIGHT0,GL_AMBIENT,ambientLight);
	glLightfv(GL_LIGHT0,GL_DIFFUSE,diffuseLight);
	glLightfv(GL_LIGHT0,GL_SPECULAR,specular);
	glEnable(GL_LIGHT0);

	// Enable color tracking
	glEnable(GL_COLOR_MATERIAL);

	// Set Material properties to follow glColor values
	glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
	glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specref);
	glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, mat_shininess);

	return TRUE;
}

BOOL COpenGLView::SetupPixelFormat()
{
	PIXELFORMATDESCRIPTOR pfd =
	{
		sizeof(PIXELFORMATDESCRIPTOR),
		1,
		PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER, PFD_TYPE_RGBA,
		24,
		0, 0, 0, 0, 0, 0,
		0,
		0,
		0,
		0, 0, 0, 0,
		16,
		0,
		0,
		PFD_MAIN_PLANE,
		0,
		0, 0, 0
	};
	int pixelformat;
	if(0 == (pixelformat = ::ChoosePixelFormat(m_pDC->GetSafeHdc(),&pfd)))
	{
		SetError(2);
		return FALSE;
	}
	if(FALSE == ::SetPixelFormat(m_pDC->GetSafeHdc(),pixelformat,&pfd))
	{
		SetError(3);
		return FALSE;
	}
	return TRUE;
}

BOOL COpenGLView::SetupViewport(int cx , int cy)
{
	glViewport(0,0,cx,cy);
	return TRUE;
}

BOOL COpenGLView::SetupViewingTransform()
{
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	gluLookAt(0.0,0.0,1.0,0.0,0.0,0.0,0.0,1.0,0.0);
	Invalidate(true);
	return TRUE;
}
/************************************************************************/
/* OpenGL Setting End                                                   */
/************************************************************************/
/************************************************************************/
/* OpenGL Render                                                        */
/************************************************************************/
void COpenGLView::RenderStockScene()
{
	//glDisable(GL_TEXTURE_2D);
	//glDisable(GL_ALPHA_TEST);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glEnable(GL_DEPTH_TEST);
	
	if(Status)
	{
		//==========================================================================================================================//

		glEnable(GL_TEXTURE_2D);
		glBindTexture(GL_TEXTURE_2D, texture);

		GLfloat x = BMPsource->sizeX/2.0;
		GLfloat y = BMPsource->sizeY/2.0;
		GLfloat ratio = x/y;

		glTranslatef(-1.0, 0.0, 0.0);     //座標軸移動

		glBegin(GL_QUADS);
			glTexCoord2f(0.0f, 0.0f); glVertex3f(-0.5, -0.5/ratio,  1.0f); 	// Bottom Left Of The Texture and Quad
			glTexCoord2f(1.0, 0.0f); glVertex3f( 0.5, -0.5/ratio,  1.0f);	// Bottom Right Of The Texture and Quad
			glTexCoord2f(1.0, 1.0); glVertex3f( 0.5,  0.5/ratio,  1.0f);    // Top Right Of The Texture and Quad
			glTexCoord2f(0.0f, 1.0); glVertex3f(-0.5,  0.5/ratio,  1.0f);	// Top Left Of The Texture and Quad
		glEnd();
	
		glDisable(GL_TEXTURE_2D);

		//==========================畫 Discrete Histogram=============================//
		GLfloat Origin_X = -0.5; GLfloat Origin_Y = -1.5;
		GLfloat Delta_X = 1.0/L;

		GLfloat Normalized_Hist;
		GLfloat Max_Hist = 0;

		//找出 Histogram 最大值
		for(int i = 0; i<L; i++)
		{
			if(Max_Hist < Original_Histogram[i])
				Max_Hist = Original_Histogram[i];
		}
		//用紅色畫出灰階值分布
		glColor3f(1.0, 0.0, 0.0);
		glBegin(GL_LINES);
			for(int i = 0; i<L; i++)
			{
				Normalized_Hist = (float)Original_Histogram[i]/(float)Max_Hist;

				glVertex3f(Origin_X+i*Delta_X, Origin_Y, 0.0);
				glVertex3f(Origin_X+i*Delta_X, Origin_Y+Normalized_Hist, 0.0);
			}
		glEnd();

		//用白色畫座標軸
		glColor3f(1.0, 1.0, 1.0);

		glBegin(GL_LINES);
			glVertex3f(Origin_X-0.01, Origin_Y, 0.0);
			glVertex3f(Origin_X-0.01, Origin_Y+0.8, 0.0);

			glVertex3f(Origin_X, Origin_Y-0.01, 0.0);
			glVertex3f(Origin_X+1.0, Origin_Y-0.01, 0.0);
		glEnd();

		//============================================================================//

		glTranslatef(1, 0.0, 0.0);
		
	}
	////////////////////////////////////////////////////////////////////////////////////////
	// 在此位置貼出 DICOM 影像
	
	if(Grayimage->status)
	{
		//=================================================================================================================================//

		glEnable(GL_TEXTURE_2D);
		glBindTexture(GL_TEXTURE_2D, graytexture);

		GLfloat x = Grayimage->width/2.0;
		GLfloat y = Grayimage->height/2.0;
		GLfloat ratio = x/y;

		glTranslatef(1.0, 0.0, 0.0);     //座標軸移動

		glBegin(GL_QUADS);
		glTexCoord2f(0.0f, 0.0f); glVertex3f(-0.5, -0.5/ratio,  1.0f); 	// Bottom Left Of The Texture and Quad
		glTexCoord2f(1.0, 0.0f); glVertex3f( 0.5, -0.5/ratio,  1.0f);	// Bottom Right Of The Texture and Quad
		glTexCoord2f(1.0, 1.0); glVertex3f( 0.5,  0.5/ratio,  1.0f);    // Top Right Of The Texture and Quad
		glTexCoord2f(0.0f, 1.0); glVertex3f(-0.5,  0.5/ratio,  1.0f);	// Top Left Of The Texture and Quad
		glEnd();

		//glDisable(GL_TEXTURE_RECTANGLE_ARB);
		glDisable(GL_TEXTURE_2D);

		//==========================畫 Discrete Histogram=============================//
		GLfloat Origin_X = -0.5; GLfloat Origin_Y = -1.5;
		GLfloat Delta_X = 1.0/L;
		//vector<int>Hist;
		GLfloat Normalized_Hist;
		GLfloat Max_Hist = 0;

		//找出 Histogram 最大值
		for(int i = 0; i<L; i++)
		{
			if(Max_Hist < Processed_Histogram[i])
				Max_Hist = Processed_Histogram[i];
		}

		//用紅色畫出灰階值分布
		glColor3f(1.0, 0.0, 0.0);
		glBegin(GL_LINES);
		for(int i = 0; i<L; i++)
		{
			Normalized_Hist = (float)Processed_Histogram[i]/(float)Max_Hist;

			glVertex3f(Origin_X+i*Delta_X, Origin_Y, 0.0);
			glVertex3f(Origin_X+i*Delta_X, Origin_Y+Normalized_Hist, 0.0);
			//Hist.push_back(Processed_Histogram[i]);
		}
		glEnd();

		//用白色畫座標軸
		glColor3f(1.0, 1.0, 1.0);

		glBegin(GL_LINES);
			glVertex3f(Origin_X-0.01, Origin_Y, 0.0);
			glVertex3f(Origin_X-0.01, Origin_Y+0.8, 0.0);

			glVertex3f(Origin_X, Origin_Y-0.01, 0.0);
			glVertex3f(Origin_X+1.0, Origin_Y-0.01, 0.0);
		glEnd();

		//============================================================================//

		glTranslatef(-1, 0.0, 0.0);

		//========= 畫出 Level Set 法的內插輪廓 =========
		DrawSpheres(&ZeroLevel3d);
	}
}

void COpenGLView::RenderDICOMimage()
{
	COpenGLDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glEnable(GL_DEPTH_TEST);

	if( pDoc->CTtextures_Z )
	{
		//=================================================================================================================================//

		glEnable(GL_TEXTURE_2D);
		glBindTexture(GL_TEXTURE_2D, *(pDoc->CTtextures_Z));

		glBegin(GL_QUADS);
		glTexCoord2f(0.0f, 0.0f); glVertex3f( pDoc->MapCoordLL[0], pDoc->MapCoordLL[1],  pDoc->MapCoordLL[2]); 	// Bottom Left Of The Texture and Quad
		glTexCoord2f(1.0, 0.0f); glVertex3f( pDoc->MapCoordRL[0], pDoc->MapCoordRL[1],  pDoc->MapCoordRL[2]);	// Bottom Right Of The Texture and Quad
		glTexCoord2f(1.0, 1.0); glVertex3f( pDoc->MapCoordRU[0], pDoc->MapCoordRU[1],  pDoc->MapCoordRU[2]);    // Top Right Of The Texture and Quad
		glTexCoord2f(0.0f, 1.0); glVertex3f(pDoc->MapCoordLU[0], pDoc->MapCoordLU[1],  pDoc->MapCoordLU[2]);	// Top Left Of The Texture and Quad
		glEnd();

		glDisable(GL_TEXTURE_2D);

		//========= 畫出 Level Set 法的內插輪廓 =========
		//DrawSpheres(&ZeroLevel3d);

		if(IsShow_contour)
			DrawSpheres(&ZeroLevel3d);

		DrawColorfulSpheres(&Coupled_ZeroCurve3d_1, 1.0, 1.0, 0.0);
		DrawColorfulSpheres(&Coupled_ZeroCurve3d_2, 0.0, 1.0, 0.0);
	}
}

/************************************************************************/
/* OpenGL Render End                                                    */
/************************************************************************/
void COpenGLView::OnFileOpen()
{
	CString MyFilter("BMP (*.bmp*)|*.bmp*||");

	CFileDialog Open (TRUE,NULL,NULL,OFN_HIDEREADONLY, MyFilter, NULL);

	if (Open.DoModal() == IDOK)
	{
		CString PathName = Open.GetPathName();
		string path = (LPCTSTR)PathName;
		CFile Myfile;

		BMPsource = auxDIBImageLoad(path.c_str());     // Bitmap讀檔
		LoadBMPTextures(BMPsource);                    // Bitmap 設為貼圖材質

		//===迫不得已...，計算原始影像的灰階分布圖，將RGB 轉成 GrayScale計算完Histogram 後再刪除暫存影像===//

		unsigned short* Temp = new unsigned short[BMPsource->sizeX * BMPsource->sizeY];
		Test.FilterGrayscale(BMPsource->data, Temp, BMPsource->sizeX, BMPsource->sizeY);
		Test.ImageHistogram(Temp, BMPsource->sizeX, BMPsource->sizeY, Original_Histogram, L);
		BitMapSpacing = 1.0/BMPsource->sizeX;
		Zspacing = BitMapSpacing;   // 為了存成 3D 點群資料

		//=========================初始複製的原始影像，作為處理用途的影像========================//

		Grayimage->status = true;
		Grayimage->width = BMPsource->sizeX;
		Grayimage->height = BMPsource->sizeY;
		Grayimage->data = new unsigned short[Grayimage->width*Grayimage->height];

		Test.FilterGrayscale(BMPsource->data, Grayimage->data, Grayimage->width, Grayimage->height);
		Test.ImageHistogram(Grayimage->data, Grayimage->width, Grayimage->height, Processed_Histogram, L);
		LoadGrayTextures(Grayimage);

		// Level Set Function 初始化
		//if (PrecedingPhi != NULL)
		//	delete[] PrecedingPhi;

		//if(Phi != NULL)
		//	delete[] Phi;
		
		//if(InitialPhi != NULL)  // 會讓程式當掉, 原因不明
		//	delete[] InitialPhi;

		InitialPhi = new double[Grayimage->width*Grayimage->height];
		//Test.SetInitialLevelSetMap(InitialPhi, Grayimage->width, Grayimage->height);

		ZeroLevel3d.clear();  // 清除前一次的內插輪廓

		//=================== 使用 Shape Prior =====================
		//if(Prior == FALSE)
		//{
		//	if(Phi != NULL)
		//		delete[] Phi;

		//	InitialPhi = new double[Grayimage->width*Grayimage->height];
		//	Test.SetInitialLevelSetMap(InitialPhi, Grayimage->width, Grayimage->height);

		//	Phi = new double[Grayimage->width*Grayimage->height];  // Level Set Method 的 Function map
		//	InitializeLevelSetFunc(Phi, Grayimage->width, Grayimage->height, 4, 6);
		//}
		//else
		//{
		//	CString str;
		//	str.Format(_T("啟用Prior中"));
		//	AfxMessageBox(str);
		//}

		//PrecedingPhi = new double [Grayimage->width*Grayimage->height]; // 用來儲存前一次的 Phi map
		//int n = Grayimage->width*Grayimage->height;
		//for (int i=0; i<n; i++)
		//	PrecedingPhi[i] = 0;

		//Phi = new double[Grayimage->width*Grayimage->height];  // Level Set Method 的 Function map, 改成在
		//InitializeLevelSetFunc(Phi, Grayimage->width, Grayimage->height, 4, 6);

		//============================== 計算影像梯度 ========================================
		Igra = new double[Grayimage->width*Grayimage->height];
		EdgeMap = new double[Grayimage->width*Grayimage->height];
		EdgeDxMap = new double[Grayimage->width*Grayimage->height];
		EdgeDyMap = new double[Grayimage->width*Grayimage->height];

		ImageGradientMagnitude(Temp, Igra, Grayimage->width, Grayimage->height);

		EdgeIndicator(Igra, EdgeMap, Grayimage->width, Grayimage->height);
		EdgeIndicator_dx(EdgeMap, EdgeDxMap, Grayimage->width, Grayimage->height);
		EdgeIndicator_dx(EdgeMap, EdgeDyMap, Grayimage->width, Grayimage->height);

		//EdgeIndicator_dx(EdgeMap, EdgeDxMap, Grayimage->width, Grayimage->height, 0.337);
		//EdgeIndicator_dx(EdgeMap, EdgeDyMap, Grayimage->width, Grayimage->height, 0.337);

		delete []Temp;
	}
	
}

void COpenGLView::OnFileSaveAs()
{
	
}

void COpenGLView::LoadBMPTextures_cv(IplImage* source)
{
	Status=true;							// Set The Status To TRUE

	glGenTextures(1, &texture);					// Create The Texture

	// Typical Texture Generation Using Data From The Bitmap
	glBindTexture(GL_TEXTURE_RECTANGLE_ARB, texture);

	glTexParameteri(GL_TEXTURE_RECTANGLE_ARB,GL_TEXTURE_MIN_FILTER,GL_NEAREST);	// Linear Filtering
	glTexParameteri(GL_TEXTURE_RECTANGLE_ARB,GL_TEXTURE_MAG_FILTER,GL_NEAREST);	// Linear Filtering
	glTexParameterf( GL_TEXTURE_RECTANGLE_ARB, GL_TEXTURE_WRAP_S, GL_CLAMP );
	glTexParameterf( GL_TEXTURE_RECTANGLE_ARB, GL_TEXTURE_WRAP_T, GL_CLAMP );
	// Generate The Texture
	glTexImage2D(GL_TEXTURE_RECTANGLE_ARB, 0, 3, source->width, source->height, 0, GL_BGR, GL_UNSIGNED_BYTE, source->imageData);

	this->Invalidate(true);  //立即更新視窗data
}

void COpenGLView::LoadBMPTextures(AUX_RGBImageRec* source)
{
		Status=true;							// Set The Status To TRUE

		glGenTextures(1, &texture);					// Create The Texture

		// Typical Texture Generation Using Data From The Bitmap
		glBindTexture(GL_TEXTURE_2D, texture);

		//glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);	// Linear Filtering
		//glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);	// Linear Filtering
	
		glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);	
		glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);	

		// Generate The Texture
		glTexImage2D(GL_TEXTURE_2D, 0, 3, source->sizeX, source->sizeY, 0, GL_RGB, GL_UNSIGNED_BYTE, source->data);

		this->Invalidate(true);  //立即更新視窗data

		////////////////////////////////////////////////////////////////////////
		//Status=true;							// Set The Status To TRUE

		//glGenTextures(1, &texture);					// Create The Texture

		//// Typical Texture Generation Using Data From The Bitmap
		//glBindTexture(GL_TEXTURE_RECTANGLE_ARB, texture);

		//glTexParameteri(GL_TEXTURE_RECTANGLE_ARB,GL_TEXTURE_MIN_FILTER,GL_NEAREST);	// Linear Filtering
		//glTexParameteri(GL_TEXTURE_RECTANGLE_ARB,GL_TEXTURE_MAG_FILTER,GL_NEAREST);	// Linear Filtering
		//
		//// Generate The Texture
		//glTexImage2D(GL_TEXTURE_RECTANGLE_ARB, 0, 3, source->sizeX, source->sizeY, 0, GL_RGB, GL_UNSIGNED_BYTE, source->data);

		//this->Invalidate(true);  //立即更新視窗data
}

void COpenGLView::LoadGrayTextures(GrayScale* source)
{
	glGenTextures(1, &graytexture);

	glBindTexture(GL_TEXTURE_2D, graytexture);

	glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);	
	glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);	

	// Generate The Texture
	glTexImage2D(GL_TEXTURE_2D, 0, 1, source->width ,source->height , 0, GL_LUMINANCE_ALPHA, GL_UNSIGNED_BYTE, source->data);

	this->Invalidate(true);  //立即更新視窗data

	//===========================================================================================================================//
}

void COpenGLView::LoadDICOMTexture(unsigned char* Image, int sizeX, int sizeY, GLuint* tex)
{
	glGenTextures(1, tex);

	glBindTexture(GL_TEXTURE_2D, *tex);

	glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);	
	glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);	

	// Generate The Texture
	glTexImage2D(GL_TEXTURE_2D, 0, 1, sizeX ,sizeY , 0, GL_LUMINANCE, GL_UNSIGNED_BYTE, Image);
}

void COpenGLView::CalZeroLevelPt3d(vector<ImageFloatingCoord>* Zeros, vector<Vertex>* Zeros3d, Vertex RU, Vertex LU, Vertex RL, Vertex LL)
{
	CString str;
	double wx, wy, wz;
	//double ox, oy, oz;
	double dx, dy;
	Vertex P3d;
	ImageFloatingCoord P;
	int n = (int)Zeros->size();

	Zeros3d->clear();

	for (int i=0; i<n; i++)
	{
		P = (*Zeros)[i];

		dx = RU.x-LU.x;
		dy = RU.y-RL.y;

		wx = P.x*dx/(Grayimage->width) + LU.x;
		wy = P.y*dy/(Grayimage->height) + RL.y;
		wz = 1.5;

		P3d.x = wx;
		P3d.y = wy;
		P3d.z = wz;

		Zeros3d->push_back(P3d);
	}	
}

void COpenGLView::CalZeroLevelPt3d(vector<ImageFloatingCoord>* Zeros, vector<Vertex>* Zeros3d, Vertex RU, Vertex LU, Vertex RL, Vertex LL, int sizeX, int sizeY)
{
	CString str;
	double wx, wy, wz;
	//double ox, oy, oz;
	double dx, dy;
	Vertex P3d;
	ImageFloatingCoord P;
	int n = (int)Zeros->size();

	Zeros3d->clear();

	for (int i=0; i<n; i++)
	{
		P = (*Zeros)[i];

		dx = RU.x-LU.x;
		dy = RU.y-RL.y;

		wx = P.x*dx/(sizeX) + LU.x;
		wy = P.y*dy/(sizeY) + RL.y;
		wz = 1.5;

		P3d.x = wx;
		P3d.y = wy;
		P3d.z = wz;

		Zeros3d->push_back(P3d);
	}	
}

void COpenGLView::DrawSpheres(vector<Vertex>* Pts)
{
	int n = (int)Pts->size();
	CString str;

	if(n != 0)
	{
		Vertex P = (*Pts)[0];

		glColor3f(1.0, 1.0, 0.0);

		glPushMatrix();
		glTranslatef(P.x, P.y, P.z);
		glutSolidSphere(0.1, 10, 10);  // 0.2

		for(int i=1; i<n; i++)
		{
			glColor3f(1.0, 1.0, 0.0);

			P.x = (*Pts)[i].x-(*Pts)[i-1].x;
			P.y = (*Pts)[i].y-(*Pts)[i-1].y;
			P.z = (*Pts)[i].z-(*Pts)[i-1].z;

			glTranslatef(P.x, P.y, P.z);
			glutSolidSphere(0.1, 10, 10);  // 0.2
		}
		glPopMatrix();

		glColor3f(1, 1, 1);
	}
}

void COpenGLView::DrawColorfulSpheres(vector<Vertex>* Pts, float r, float g, float b)
{
	int n = (int)Pts->size();
	CString str;

	if(n != 0)
	{
		Vertex P = (*Pts)[0];

		glColor3f(r, g, b);

		glPushMatrix();
		glTranslatef(P.x, P.y, P.z);
		glutSolidSphere(0.1, 10, 10);  // 0.2

		for(int i=1; i<n; i++)
		{
			glColor3f(r, g, b);

			P.x = (*Pts)[i].x-(*Pts)[i-1].x;
			P.y = (*Pts)[i].y-(*Pts)[i-1].y;
			P.z = (*Pts)[i].z-(*Pts)[i-1].z;

			glTranslatef(P.x, P.y, P.z);
			glutSolidSphere(0.1, 10, 10);  // 0.2
		}
		glPopMatrix();

		glColor3f(1, 1, 1);
	}
}

void COpenGLView::OnFilterPolar()
{
	
	Test.FilterPolar(Grayimage->data, 200, Grayimage->width, Grayimage->height);
	LoadGrayTextures(Grayimage);
	this->Invalidate(true);
}

void COpenGLView::OnFilter()
{

	Test.FilterMeanmethod(Grayimage->data, Grayimage->width, Grayimage->height);
	Test.ImageHistogram(Grayimage->data, Grayimage->width, Grayimage->height, Processed_Histogram, L);

	LoadGrayTextures(Grayimage);

	this->Invalidate(true);
}

void COpenGLView::OnFilterLaplacian()
{
	//Test.FilterLaplacian(Grayimage);
	Test.FilterLaplacian(Grayimage->data, Grayimage->width, Grayimage->height);
	LoadGrayTextures(Grayimage);
	this->Invalidate(true);
}

void COpenGLView::OnFilterOptimization()
{
	//Test.FilterOptimization(Grayimage);
	Test.FilterOptimization(Grayimage->data, Grayimage->width, Grayimage->height);
	LoadGrayTextures(Grayimage);
	this->Invalidate(true);
}

void COpenGLView::OnCombineImageboundary()  //將粹取的邊界結果標示在原圖上
{
	if(Status && Grayimage->status)
	{
		int x = Grayimage->width;
		int y = Grayimage->height;

		for(int i=0; i<x; i++)
		{
			for(int j=0; j<y; j++)
			{
				if(Grayimage->data[i*y+j] > 0 )
				{
					BMPsource->data[(i*y)*3 + (j*3  )] = 0;
					BMPsource->data[(i*y)*3 + (j*3+1)] = 0;
					BMPsource->data[(i*y)*3 + (j*3+2)] = 255;
				}
			}
		}

		LoadBMPTextures(BMPsource);
		this->Invalidate(true);
	}
}

void COpenGLView::OnFilterBinarydilation()
{
	if(Status && Grayimage->status)  //若讀入Bitmap且產生Grayimage
	{
		Test.FilterBinaryDilation(Grayimage->data, Grayimage->width, Grayimage->height );  //
		LoadGrayTextures(Grayimage);
		this->Invalidate(true);
	}
}

void COpenGLView::OnFilterBnaryerosion()
{
	if(Status && Grayimage->status)  //若讀入Bitmap且產生Grayimage
	{
		Test.FilterBinaryErosion(Grayimage->data, Grayimage->width, Grayimage->height );
		LoadGrayTextures(Grayimage);
		this->Invalidate(true);
	}
}

void COpenGLView::OnFilterBinary_HaMT()
{
	if(Status && Grayimage->status)
	{
		Kernel Struc1;
		Struc1.size = 3;
		Struc1.element = new float[Struc1.size * Struc1.size];

		GrayScale HaMTimage;
		HaMTimage.width = Grayimage->width;
		HaMTimage.height = Grayimage->height;
		HaMTimage.data = new unsigned short[Grayimage->width * Grayimage->height]; 

		Struc1.element[0] = 255;  Struc1.element[1] = 255;  Struc1.element[2] = 255;
		Struc1.element[3] =  -1;  Struc1.element[4] =   0;  Struc1.element[5] = 255;
		Struc1.element[6] =   0;  Struc1.element[7] =  -1;  Struc1.element[8] =  -1;
		
		//HaMTimage.data = Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc1.element, Struc1.size);
		Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc1.element, Struc1.size, HaMTimage.data);
		
		delete[] Struc1.element;

		LoadGrayTextures(&HaMTimage);
		//delete[] HaMTimage.data;  //if delete memory , cause error
		this->Invalidate(true);
	}
}

void COpenGLView::OnFilterBinaryThicken()
{
	if(Status && Grayimage->status)
	{
		int x = Grayimage->width;
		int y = Grayimage->height;

		GrayScale input[8];
		for(int i=0; i<8; i++)
		{
			input[i].width = x;
			input[i].height = y;
			input[i].data = new unsigned short[x*y];
		}

		CArray<unsigned short*, unsigned short*> imagelist;
 		
		Kernel Struc;
		Struc.size = 3;
		Struc.element = new float[Struc.size * Struc.size];

		Struc.element[0] = 255;  Struc.element[1] = 255;  Struc.element[2] = -1;
		Struc.element[3] = 255;  Struc.element[4] =   0;  Struc.element[5] = -1;
		Struc.element[6] = 255;  Struc.element[7] =  -1;  Struc.element[8] =  0;

		//input[0].data = Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size);
		Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size, input[0].data);
		imagelist.Add(input[0].data);

		Struc.element[0] = 255;  Struc.element[1] = 255;  Struc.element[2] = 255;
		Struc.element[3] =  -1;  Struc.element[4] =   0;  Struc.element[5] = 255;
		Struc.element[6] =   0;  Struc.element[7] =  -1;  Struc.element[8] =  -1;

		//input[1].data = Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size);
		Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size, input[1].data);
		imagelist.Add(input[1].data);

		Struc.element[0] =   0;  Struc.element[1] =  -1;  Struc.element[2] = 255;
		Struc.element[3] =  -1;  Struc.element[4] =   0;  Struc.element[5] = 255;
		Struc.element[6] =  -1;  Struc.element[7] = 255;  Struc.element[8] = 255;

		//input[2].data = Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size);
		Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size, input[2].data);
		imagelist.Add(input[2].data);

		Struc.element[0] =  -1;  Struc.element[1] =  -1;  Struc.element[2] =   0;
		Struc.element[3] = 255;  Struc.element[4] =   0;  Struc.element[5] =  -1;
		Struc.element[6] = 255;  Struc.element[7] = 255;  Struc.element[8] = 255;

		//input[3].data = Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size);
		Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size, input[3].data);
		imagelist.Add(input[3].data);

		Struc.element[0] =  -1;  Struc.element[1] = 255;  Struc.element[2] = 255;
		Struc.element[3] =  -1;  Struc.element[4] =   0;  Struc.element[5] = 255;
		Struc.element[6] =   0;  Struc.element[7] =  -1;  Struc.element[8] = 255;

		//input[4].data = Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size);
		Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size, input[4].data);
		imagelist.Add(input[4].data);

		Struc.element[0] =   0;  Struc.element[1] =  -1;  Struc.element[2] =  -1;
		Struc.element[3] =  -1;  Struc.element[4] =   0;  Struc.element[5] = 255;
		Struc.element[6] = 255;  Struc.element[7] = 255;  Struc.element[8] = 255;

		//input[5].data = Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size);
		Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size, input[5].data);
		imagelist.Add(input[5].data);

		Struc.element[0] = 255;  Struc.element[1] =  -1;  Struc.element[2] =   0;
		Struc.element[3] = 255;  Struc.element[4] =   0;  Struc.element[5] =  -1;
		Struc.element[6] = 255;  Struc.element[7] = 255;  Struc.element[8] =  -1;

		//input[6].data = Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size);
		Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size, input[6].data);
		imagelist.Add(input[6].data);

		Struc.element[0] = 255;  Struc.element[1] = 255;  Struc.element[2] = 255;
		Struc.element[3] = 255;  Struc.element[4] =   0;  Struc.element[5] =  -1;
		Struc.element[6] =  -1;  Struc.element[7] =  -1;  Struc.element[8] =   0;

		//input[7].data = Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size);
		Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size, input[7].data);
		imagelist.Add(input[7].data);

		////ORing function has compile error!! 
		//Test.FilterBinary_ORing(imagelist, Grayimage->data, Grayimage->width, Grayimage->height);

		//========================ORing debug========================

		int z = int(imagelist.GetSize());

		for(int k = 0; k<z; k++)
		{
			for(int i = 0; i<x; i++)
			{
				for(int j = 0; j<y; j++)
				{
					if(imagelist[k][(i*y+j)] == 255)
					{Grayimage->data[i*y+j] = 255;}
				}
			}
		}
		//=====================================================

		delete[] Struc.element;
		for(int i=0; i<8; i++)
			delete input[i].data;

		LoadGrayTextures(Grayimage); 
		this->Invalidate(true);
	}
}

void COpenGLView::OnFilterBinarythinning()
{
	if(Status && Grayimage->status)
	{
		int x = Grayimage->width;
		int y = Grayimage->height;

		GrayScale input[8];
		for(int i=0; i<8; i++)
		{
			input[i].width = x;
			input[i].height = y;
			input[i].data = new unsigned short[x*y];
		}

		CArray<unsigned short*, unsigned short*> imagelist;
 		
		Kernel Struc;
		Struc.size = 3;
		Struc.element = new float[Struc.size * Struc.size];

		Struc.element[0] = 0;  Struc.element[1] = 0;  Struc.element[2] = 0;
		Struc.element[3] = -1;  Struc.element[4] =   255;  Struc.element[5] = -1;
		Struc.element[6] = 255;  Struc.element[7] =  255;  Struc.element[8] = 255;

		//input[0].data = Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size);
		Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size, input[0].data);
		imagelist.Add(input[0].data);

		Struc.element[0] = 255;  Struc.element[1] =  -1;  Struc.element[2] = 0;
		Struc.element[3] = 255;  Struc.element[4] = 255;  Struc.element[5] = 0;
		Struc.element[6] = 255;  Struc.element[7] =  -1;  Struc.element[8] = 0;

		//input[1].data = Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size);
		Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size, input[1].data);
		imagelist.Add(input[1].data);

		Struc.element[0] = 255;  Struc.element[1] = 255;  Struc.element[2] = 255;
		Struc.element[3] =  -1;  Struc.element[4] = 255;  Struc.element[5] =  -1;
		Struc.element[6] =  0;  Struc.element[7] = 0;  Struc.element[8] = 0;

		//input[2].data = Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size);
		Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size, input[2].data);
		imagelist.Add(input[2].data);

		Struc.element[0] = 0;  Struc.element[1] =  -1;  Struc.element[2] =  255;
		Struc.element[3] = 0;  Struc.element[4] = 255;  Struc.element[5] =  255;
		Struc.element[6] = 0;  Struc.element[7] =  -1;  Struc.element[8] =  255;

		//input[3].data = Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size);
		Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size, input[3].data);
		imagelist.Add(input[3].data);

		Struc.element[0] =  -1;  Struc.element[1] =   0;  Struc.element[2] =   0;
		Struc.element[3] = 255;  Struc.element[4] = 255;  Struc.element[5] =   0;
		Struc.element[6] =  -1;  Struc.element[7] = 255;  Struc.element[8] =  -1;

		//input[4].data = Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size);
		Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size, input[4].data);
		imagelist.Add(input[4].data);

		Struc.element[0] =  -1;  Struc.element[1] = 255;  Struc.element[2] =  -1;
		Struc.element[3] = 255;  Struc.element[4] = 255;  Struc.element[5] =   0;
		Struc.element[6] = -1;  Struc.element[7] =   0;  Struc.element[8] =   0;

		//input[5].data = Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size);
		Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size, input[5].data);
		imagelist.Add(input[5].data);

		Struc.element[0] =  -1;  Struc.element[1] = 255;  Struc.element[2] =  -1;
		Struc.element[3] =   0;  Struc.element[4] = 255;  Struc.element[5] = 255;
		Struc.element[6] =   0;  Struc.element[7] =   0;  Struc.element[8] =  -1;

		//input[6].data = Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size);
		Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size, input[6].data);
		imagelist.Add(input[6].data);

		Struc.element[0] = 0;  Struc.element[1] =   0;  Struc.element[2] =  -1;
		Struc.element[3] = 0;  Struc.element[4] = 255;  Struc.element[5] = 255;
		Struc.element[6] =-1;  Struc.element[7] = 255;  Struc.element[8] =  -1;

		//input[7].data = Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size);
		Test.FilterBinary_HaMT(Grayimage->data, Grayimage->width, Grayimage->height, Struc.element, Struc.size, input[7].data);
		imagelist.Add(input[7].data);

		////ORing function has compile error!! 
		//Test.FilterBinary_ORing(imagelist, Grayimage->data, Grayimage->width, Grayimage->height);

		//========================ORing debug========================

		int z = int(imagelist.GetSize());

		for(int k = 0; k<z; k++)
		{
			for(int i = 0; i<x; i++)
			{
				for(int j = 0; j<y; j++)
				{
					if(imagelist[k][(i*y+j)] == 255)
					{Grayimage->data[i*y+j] = 0;}
				}
			}
		}
		//=====================================================

		delete[] Struc.element;
		for(int i=0; i<8; i++)
			delete input[i].data;

		LoadGrayTextures(Grayimage); 
		this->Invalidate(true);
	}
}

void COpenGLView::OnLButtonDown(UINT nFlags, CPoint point)
{
	SetCapture();

	glGetDoublev(GL_PROJECTION_MATRIX, projection);
	glGetDoublev(GL_MODELVIEW_MATRIX , modelview);
	glGetIntegerv(GL_VIEWPORT, viewport);

	gluUnProject(point.x, viewport[3]-point.y, 0, modelview, projection, viewport, &Reference.x, &Reference.y, &Reference.z);

	if(Selec == true)
	{
		Vertex P;
		float z;
		glReadPixels(point.x, (viewport[3]-viewport[1])-point.y, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &z);
		gluUnProject(point.x, (viewport[3]-viewport[1])-point.y, z, modelview, projection, viewport, &P.x, &P.y, &P.z);

		//Vertex RU, LU, RL, LL;
		GLfloat x = BMPsource->sizeX/2.0;
		GLfloat y = BMPsource->sizeY/2.0;
		//GLfloat x = cvImage->width/2.0;
		//GLfloat y = cvImage->height/2.0;
		GLfloat ratio = x/y;
		ImageCoord T;

		RU.x = 1+0.5 ; RU.y = 0.5/ratio; 
		RL.x = 1+0.5 ; RL.y = -0.5/ratio;
		LU.x = 1-0.5 ; LU.y = 0.5/ratio;
		LL.x = 1-0.5 ; LL.y = -0.5/ratio;

		if( (P.x<RU.x && P.x>LU.x) && (P.y<RU.y && P.y>RL.y) )
		{
			X = (P.x-LU.x)/(RU.x-LU.x)*Grayimage->width;
			Y = (P.y-RL.y)/(RU.y-RL.y)*Grayimage->height;

			T.x = X; T.y = Y;
			Seeds.push_back(T);
			//Grayimage->data[T.x+T.y*Grayimage->width] = 0;
			//LoadGrayTextures(Grayimage);
			//this->Invalidate();

			// 每次指定種子點, 就配給不同的閥值
			MyDlg2 dlg;
			dlg.DoModal();

			// 重新配置區域及輪廓的記憶體
			int n = (int)Seeds.size();
			if (n > 0)
			{
				if(GrowRegions != NULL){
					delete[] GrowRegions;
					delete[] RegionContours;
				}

				GrowRegions = new ImageRegion[n];
				RegionContours = new ImageRegion[n];
			}
			
		}
	}

	COpenGLDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	// ROI 的 角點1
	//if(pDoc->IsROI)
	//{
	//	pDoc->P1 = point;
	//}

	CView::OnLButtonDown(nFlags, point);
}

void COpenGLView::OnLButtonUp(UINT nFlags, CPoint point)
{
	ReleaseCapture();

	COpenGLDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	// ROI 的 角點2
	//if(pDoc->IsROI)
	//{
	//	pDoc->P2 = point;
	//}

	CView::OnLButtonUp(nFlags, point);
}

void COpenGLView::OnMouseMove(UINT nFlags, CPoint point)
{
	// 20110511 加入畫筆功能, 不是很聰明的寫法...
	COpenGLDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	if(GetCapture())
	{
		if (Pen == true && pDoc->CurrentImage!= NULL)  // 畫筆功能  // 改成 DICOM 影像專用
		{
			Vertex P;
			float z;
			glReadPixels(point.x, (viewport[3]-viewport[1])-point.y, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &z);
			gluUnProject(point.x, (viewport[3]-viewport[1])-point.y, z, modelview, projection, viewport, &P.x, &P.y, &P.z);

			Vertex RU, LU, RL, LL;

			ImageCoord T;

			RU.x = pDoc->MapCoordRU[0] ; RU.y = pDoc->MapCoordRU[1]; 
			RL.x = pDoc->MapCoordRL[0] ; RL.y = pDoc->MapCoordRL[1];
			LU.x = pDoc->MapCoordLU[0] ; LU.y = pDoc->MapCoordLU[1];
			LL.x = pDoc->MapCoordLL[0] ; LL.y = pDoc->MapCoordLL[1];

			if( (P.x<RU.x && P.x>LU.x) && (P.y<RU.y && P.y>RL.y) )
			{
				X = (P.x-LU.x)/(RU.x-LU.x)*pDoc->Dim[0];
				Y = (P.y-RL.y)/(RU.y-RL.y)*pDoc->Dim[1];

				T.x = X; T.y = Y;

				//InitialPhi[T.x + T.y*Grayimage->width] = 0;   // 畫筆軌跡, 即為初始的 Zero Level curve

				pDoc->CurrentImage[T.x + T.y*pDoc->Dim[0]] = 255;  // 視覺化, 給使用者看的

				InitialZeroCurvePts.push_back(T);  // 初始邊界的離散點
			}
			glDeleteTextures(1, pDoc->CTtextures_Z);
			pDoc->SetCT_slice_texture(pDoc->CTtextures_Z, pDoc->Dim[0], pDoc->Dim[1], pDoc->CurrentImage);
		}

		else // Translate tool
		{
			gluUnProject(point.x, viewport[3]-point.y, 0, modelview, projection, viewport, &Move.x, &Move.y, &Move.z);

			GLdouble dx = Move.x - Reference.x;
			GLdouble dy = Move.y - Reference.y;
			GLdouble dz = Move.z - Reference.z;
			Reference = Move;
			glTranslatef(dx, dy, dz);
		}
		
		this->Invalidate();
	}

	CView::OnMouseMove(nFlags, point);
}

BOOL COpenGLView::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	glGetDoublev(GL_PROJECTION_MATRIX, projection);
	glGetDoublev(GL_MODELVIEW_MATRIX , modelview);
	glGetIntegerv(GL_VIEWPORT, viewport);

	gluUnProject(pt.x, viewport[3]-pt.y, 0, modelview, projection, viewport, &x, &y, &z);

	glTranslatef(x, y, z);
	if(zDelta>0)
	{glScalef(1.1, 1.1, 1.0);}
	else
	{glScalef(0.9, 0.9, 1.0);}
	glTranslatef(-x, -y, -z);

	this->Invalidate();

	return CView::OnMouseWheel(nFlags, zDelta, pt);
}

void COpenGLView::OnFilterHistogramequalization()
{
	if(Grayimage->status)
	{
		Test.FilterHistogramEqualization(Grayimage->data, Grayimage->width, Grayimage->height);
		Test.ImageHistogram(Grayimage->data, Grayimage->width, Grayimage->height, Processed_Histogram, L);
		int n = Test.CalHistogramDistriNum(Processed_Histogram, L);
		int m = Test.FindHistogramMin(Processed_Histogram, L);

		//// 嘗試將梯度影像的背景值歸於0
		//Test.ShiftHistogramMin2Zero(Grayimage->data, m, Grayimage->width, Grayimage->height);
		//Test.ImageHistogram(Grayimage->data, Grayimage->width, Grayimage->height, Processed_Histogram, L);

		CString str;
		str.Format(_T(" 灰階分布數 = %d \n 灰階最小值 = %d"), n, m);
		AfxMessageBox(str);

		LoadGrayTextures(Grayimage);
		Invalidate(true);
	}

	else
		AfxMessageBox("You should create GrayImage first!");
}

void COpenGLView::OnFilterStandardlaplaciansharpening()
{
	if(Grayimage->status)
	{
		Test.FilterHigh_boost(Grayimage->data, Grayimage->width, Grayimage->height, 1);
		Test.ImageHistogram(Grayimage->data, Grayimage->width, Grayimage->height, Processed_Histogram, L);
		LoadGrayTextures(Grayimage);
		Invalidate(true);
	}

	else
		AfxMessageBox("You should create GrayImage first!");
}

void COpenGLView::OnFilterGradient()
{
	if(Grayimage->status)
	{
		//Test.FilterGradient(Grayimage->data, Grayimage->width, Grayimage->height);
		Test.FilterGradient_CenDiff(Grayimage->data, Grayimage->width, Grayimage->height);
		Test.ImageHistogram(Grayimage->data, Grayimage->width, Grayimage->height, Processed_Histogram, L);
		int n = Test.CalHistogramDistriNum(Processed_Histogram, L);
		int m = Test.FindHistogramMin(Processed_Histogram, L);

		CString str;
		str.Format(_T("梯度灰階數 = %d \n 梯度最小值 = %d"), n, m);
		AfxMessageBox(str);

		
		LoadGrayTextures(Grayimage);
		Invalidate(true);
	}

	else
		AfxMessageBox("You should create GrayImage first!");
}

void COpenGLView::OnFilterMedian()
{
	if(Grayimage->status)
	{
		Test.FilterMedian(Grayimage->data, Grayimage->width, Grayimage->height);
		Test.ImageHistogram(Grayimage->data, Grayimage->width, Grayimage->height, Processed_Histogram, L);
		LoadGrayTextures(Grayimage);

		Invalidate(true);
	}
	else
		AfxMessageBox("You should create GrayImage first!");
}

void COpenGLView::OnFilterNegative()
{
	if(Grayimage->status)
	{
		Test.FilterNegative(Grayimage->data, Grayimage->width, Grayimage->height);
		LoadGrayTextures(Grayimage);
		Invalidate(true);
	}
	else
		AfxMessageBox("You should create GrayImage first!");
}

void COpenGLView::OnFilterPowerLaw()
{
	if(Grayimage->status)
	{
		//IP = IP_POWER_LAW;
		//Test.WORK(IP, Grayimage);
		Test.FilterPower_Law_Transform(Grayimage->data, Grayimage->width, Grayimage->height, 0.0, 0.5);
		Test.ImageHistogram(Grayimage->data, Grayimage->width, Grayimage->height, Processed_Histogram, L);

		LoadGrayTextures(Grayimage);
		Invalidate(true);
	}
	else
		AfxMessageBox("You should create GrayImage first!");
}

void COpenGLView::OnFilterHigher()
{
	if(Grayimage->status)
	{
		Test.FilterMeanmethod_2(Grayimage->data, Grayimage->width, Grayimage->height);
		Test.ImageHistogram(Grayimage->data, Grayimage->width, Grayimage->height, Processed_Histogram, L);
	
		LoadGrayTextures(Grayimage);

		Invalidate(true);
	}
	else
		AfxMessageBox("You should create GrayImage first!");
}


void COpenGLView::OnSpatialAdaptiveMedian()
{
	if(Grayimage->status)
	{
		Test.FilterAdaptiveMedian(Grayimage->data, Grayimage->width, Grayimage->height, 7*7);
		Test.ImageHistogram(Grayimage->data, Grayimage->width, Grayimage->height, Processed_Histogram, L);

		LoadGrayTextures(Grayimage);

		Invalidate(true);
	}
	else
		AfxMessageBox("You should create GrayImage first!");
}
void COpenGLView::OnFrequencyDFT() 
{
	if(Grayimage->status)
	{
		//short* Temp_uv_Image = new short[Grayimage->width*Grayimage->height];
		//memcpy(Temp_uv_Image, Grayimage->data, Grayimage->width*Grayimage->height*sizeof(short));
		
		//=======================================================//
		uv_Image.Initialize(Grayimage->width, Grayimage->height);
		memcpy(uv_Image.GetSpectrum(), Grayimage->data, Grayimage->width*Grayimage->height*sizeof(short));

		//=======================================================//

		Test.Filter_2D_Center(uv_Image.GetSpectrum(), Grayimage->width, Grayimage->height);  //centering the uv origin to image center
		Test.Filter_2D_DFT(uv_Image.GetSpectrum(), uv_Image.GetRealPart(), uv_Image.GetImaginaryPart(), Grayimage->width, Grayimage->height);     //2D-Discrete Fourier Transform

		memcpy(Grayimage->data, uv_Image.GetSpectrum(), Grayimage->width*Grayimage->height*sizeof(short));
		//delete []Temp_uv_Image;

		Test.ImageHistogram(Grayimage->data, Grayimage->width, Grayimage->height, Processed_Histogram, L);

		LoadGrayTextures(Grayimage);

		Invalidate(true);
	}
	else
		AfxMessageBox("You should create GrayImage first!");
}

void COpenGLView::OnFrequency_IDFT()
{
	if(Grayimage->status && uv_Image.NotEmpty())
	{
		Test.Filter_2D_IDFT(uv_Image.GetSpectrum(), uv_Image.GetRealPart(), uv_Image.GetImaginaryPart(), Grayimage->width, Grayimage->height);  //centering the uv origin to image center

		Test.Filter_2D_Center(uv_Image.GetSpectrum(), Grayimage->width, Grayimage->height);     //2D-Discrete Fourier Transform

		//===經過 H(u,v) 濾波, IDFT轉換後會出現 out of range 的情況, 原因不明, 以判斷式校正其值===//
		for(int i = 0; i<Grayimage->width*Grayimage->height; i++)
		{
			if(*(uv_Image.GetSpectrum()+i)<0)
			{ *(uv_Image.GetSpectrum()+i) = 0; }

			else if(*(uv_Image.GetSpectrum()+i)>255)
			{ *(uv_Image.GetSpectrum()+i) = 255; }

			else
			{}
		}
		//========================================================================================//

		memcpy(Grayimage->data, uv_Image.GetSpectrum(), Grayimage->width*Grayimage->height*sizeof(short));

		//=================//
		uv_Image.Release();
		//=================//

		Test.ImageHistogram(Grayimage->data, Grayimage->width, Grayimage->height, Processed_Histogram, L);

		LoadGrayTextures(Grayimage);

		Invalidate(true);
	}
	else
		AfxMessageBox("You should Do DFT first!");
}

void COpenGLView::OnFrequencyBandreject()
{
	if(uv_Image.NotEmpty())
	{
		Test.FilterFreq_BrjFilter(uv_Image.GetRealPart(), uv_Image.GetImaginaryPart(), 50, 20, Grayimage->width, Grayimage->height);

		if(uv_Image.CalSpectrum())
			memcpy(Grayimage->data, uv_Image.GetSpectrum(), Grayimage->width*Grayimage->height*sizeof(short));

		//Test.ImageHistogram(Grayimage->data, Grayimage->width, Grayimage->height, Processed_Histogram, L);

		LoadGrayTextures(Grayimage);

		Invalidate(true);
	}
	else
		AfxMessageBox("You should Do DFT first!");
}

void COpenGLView::OnTransformGrayscale()
{
	COpenGLDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->ResetCurrentImage(pDoc->PixelData_Z, pDoc->CurrentImage, pDoc->CurrentIidx, pDoc->Dim[0], pDoc->Dim[1]);
	glDeleteTextures(1, pDoc->CTtextures_Z);
	pDoc->SetCT_slice_texture(pDoc->CTtextures_Z, pDoc->Dim[0], pDoc->Dim[1], pDoc->CurrentImage);

	// 清除 Single LSM 的輪廓資料

	ZeroLevel.clear();
	ZeroLevel3d.clear();
	InitialZeroCurvePts.clear();

	// 清除 Coupled LSM 的資料
	InitialBoundaryPhi_1.clear();
	InitialBoundaryPhi_2.clear();

	Coupled_Contour1.Elements.clear();
	Coupled_Contour2.Elements.clear();
	Coupled_Contour1.Ele_Num = 0;
	Coupled_Contour2.Ele_Num = 0;

	Coupled_ZeroCurve3d_1.clear();
	Coupled_ZeroCurve3d_2.clear();
	//

	this->Invalidate(true);
}

void COpenGLView::OnUpdateTransformGrayscale(CCmdUI *pCmdUI)
{
	//pCmdUI->Enable(Status);  //Protect 

	COpenGLDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	if(pDoc->CTtextures_Z != NULL)
		pCmdUI->Enable(1);
	else
		pCmdUI->Enable(0);
}

void COpenGLView::OnFrequencyHighpass()
{
	if(uv_Image.NotEmpty())
	{
		Test.FilterFreq_HpFilter(uv_Image.GetRealPart(), uv_Image.GetImaginaryPart(), 12, Grayimage->width, Grayimage->height);

		if(uv_Image.CalSpectrum())
			memcpy(Grayimage->data, uv_Image.GetSpectrum(), Grayimage->width*Grayimage->height*sizeof(short));

		Test.ImageHistogram(Grayimage->data, Grayimage->width, Grayimage->height, Processed_Histogram, L);

		LoadGrayTextures(Grayimage);

		Invalidate(true);
	}
	else
		AfxMessageBox("You should Do DFT first!");
}

void COpenGLView::OnFrequencyLowpass()
{
	if(uv_Image.NotEmpty())
	{
		Test.FilterFreq_LpFilter(uv_Image.GetRealPart(), uv_Image.GetImaginaryPart(), 12, Grayimage->width, Grayimage->height);

		if(uv_Image.CalSpectrum())
			memcpy(Grayimage->data, uv_Image.GetSpectrum(), Grayimage->width*Grayimage->height*sizeof(short));

		Test.ImageHistogram(Grayimage->data, Grayimage->width, Grayimage->height, Processed_Histogram, L);

		LoadGrayTextures(Grayimage);

		Invalidate(true);
	}
	else
		AfxMessageBox("You should Do DFT first!");
}

void COpenGLView::OnFrequencyNotch()
{
	if(uv_Image.NotEmpty())
	{
		Test.FilterNotchFilter(uv_Image.GetRealPart(), uv_Image.GetImaginaryPart(), 20, Grayimage->width, Grayimage->height, 30, 30);

		if(uv_Image.CalSpectrum())
			memcpy(Grayimage->data, uv_Image.GetSpectrum(), Grayimage->width*Grayimage->height*sizeof(short));

		Test.ImageHistogram(Grayimage->data, Grayimage->width, Grayimage->height, Processed_Histogram, L);

		LoadGrayTextures(Grayimage);

		Invalidate(true);
	}
	else
		AfxMessageBox("You should Do DFT first!");
}

void COpenGLView::OnEdgedetectionSobel()
{
	if(Grayimage->status)
	{
		Test.FilterED_Sobel(Grayimage->data, Grayimage->width, Grayimage->height);
		
		Test.ImageHistogram(Grayimage->data, Grayimage->width, Grayimage->height, Processed_Histogram, L);

		LoadGrayTextures(Grayimage);

		Invalidate(true);
	}
	else
		AfxMessageBox("You should create GrayImage first!");
}

void COpenGLView::OnEdgedetectionSobelDiagonal()
{
	if(Grayimage->status)
	{
		Test.FilterED_Sobel_Diagonal(Grayimage->data, Grayimage->width, Grayimage->height);
		
		Test.ImageHistogram(Grayimage->data, Grayimage->width, Grayimage->height, Processed_Histogram, L);

		LoadGrayTextures(Grayimage);

		Invalidate(true);
	}
	else
		AfxMessageBox("You should create GrayImage first!");
}

void COpenGLView::OnEdgedetectionSpatial_LOG()
{
	if(Grayimage->status)
	{
		Test.FilterED_LoG_Approxi(Grayimage->data, Grayimage->width, Grayimage->height);

		Test.ImageHistogram(Grayimage->data, Grayimage->width, Grayimage->height, Processed_Histogram, L);

		LoadGrayTextures(Grayimage);

		Invalidate(true);
	}
	else
		AfxMessageBox("You should create GrayImage first!");
}

void COpenGLView::OnEdgedetectionLog()  
{
	if(Grayimage->status)
	{
		Test.FilterED_LoG(Grayimage->data, Grayimage->width, Grayimage->height, 5);

		Test.ImageHistogram(Grayimage->data, Grayimage->width, Grayimage->height, Processed_Histogram, L);

		LoadGrayTextures(Grayimage);

		Invalidate(true);
	}
	else
		AfxMessageBox("You should create GrayImage first!");
}

void COpenGLView::OnSpatialThresholding()
{
	if(Grayimage->status)
	{
		Test.FilterPolar(Grayimage->data, Grayimage->width, Grayimage->height, 5);

		Test.ImageHistogram(Grayimage->data, Grayimage->width, Grayimage->height, Processed_Histogram, L);

		LoadGrayTextures(Grayimage);

		Invalidate(true);
	}
	else
		AfxMessageBox("You should create GrayImage first!");
}

void COpenGLView::OnDentalfuncionRegiongrowing()
{
	if(Grayimage->status)
	{
		unsigned short* buf = new unsigned short[Grayimage->width*Grayimage->height];
		memcpy(buf, Grayimage->data, Grayimage->width*Grayimage->height*sizeof(short));

		if((int)Seeds.size() != 0)
			//Test.CorrectRegionGrowing(Grayimage->data, Grayimage->width, Grayimage->height, &Seeds[0], (int)Seeds.size(), Threshold, GrowRegions);
			Test.CorrectRegionGrowing(Grayimage->data, Grayimage->width, Grayimage->height, &Seeds[0], (int)Seeds.size(), &GrowThresholds[0], &GrowRegions[0]);
			//Test.RegionGrowing(Grayimage->data, Grayimage->width, Grayimage->height, &Seeds[0], (int)Seeds.size(), 2);
		else
		{
			CString str;
			str.Format(_T("No seed points!!"));
			AfxMessageBox(str);
		}

		//================== 找出3x3內, 標準差大於門檻值的像素 =============================

		//int p_2_sum, p_sum, n_pixel;
		//float average, std_deviation;
		//unsigned short pixel;
		//CvScalar s;
		//s.val[0] = 255;
		//s.val[1] = 0;
		//s.val[2] = 0;

		//for(int i=0; i<Grayimage->width; i++)
		//{
		//	for(int j=0; j<Grayimage->height; j++)
		//	{
		//		//if(Grayimage->data[i+j*Grayimage->width] == 0) //影像中的區域
		//		//{
		//			p_2_sum = 0;
		//			p_sum = 0;
		//			n_pixel = 0;

		//			for(int a=-2; a<=2; a++)
		//			{
		//				for(int b=-2; b<=2; b++)
		//				{
		//					if( (i+a) < Grayimage->width && (i+a) >=0 && (j+b) < Grayimage->height && (j+b)>=0)
		//					{
		//						pixel = buf[(i+a)+(j+b)*Grayimage->width];
		//						p_2_sum += pixel*pixel;
		//						p_sum += pixel;
		//						n_pixel++;
		//					}
		//				}
		//			}

		//			average = p_sum/(float)n_pixel;
		//			std_deviation = sqrt(p_2_sum/(float)n_pixel - average*average);

		//			if(std_deviation >1.5)
		//			{
		//				cvSet2D(cvImage,j, i, s);
		//			}
		//		//}
		//	}
		//}

		//delete[] buf;
		////==================================================================================

		//LoadBMPTextures_cv(cvImage);
		LoadBMPTextures(BMPsource);
		LoadGrayTextures(Grayimage);

		Invalidate(true);
	}
	else
		AfxMessageBox("You should create GrayImage first!");
}

void COpenGLView::OnDentalfuncionRegiongrowingcombine()
{
	// TODO: Add your command handler code here
	if(Grayimage->status && (int)Seeds.size()>0)
	{
		unsigned short* PixelBuf = new unsigned short[Grayimage->width*Grayimage->height];
		memcpy(PixelBuf, Grayimage->data, sizeof(unsigned short)*Grayimage->width*Grayimage->height);

		Test.SetImageBoundary(Grayimage->data, Grayimage->width, Grayimage->height);
		Test.CorrectRegionGrowing(Grayimage->data, Grayimage->width, Grayimage->height, &Seeds[0], (int)Seeds.size(), &GrowThresholds[0], &GrowRegions[0]);

		int w = Grayimage->width;
		int h = Grayimage->height;

		for (int j=0; j<h; j++)
		{
			for (int i=0; i<w; i++)
			{
				if (Grayimage->data[i+j*w] == 0)
				{
					PixelBuf[i+j*w] = 255;
				}
			}
		}


		memcpy(Grayimage->data, PixelBuf, sizeof(unsigned short)*w*h);
		delete[] PixelBuf;

		LoadGrayTextures(Grayimage);

		Invalidate(true);
	}
	else
		AfxMessageBox("You should create GrayImage first!");
}

void COpenGLView::OnSelectiontest()
{
	Selec = !Selec;  //切換選取種子點模式

}

void COpenGLView::OnUpdateSelectiontest(CCmdUI *pCmdUI)
{
	if(Selec == false)
		pCmdUI->SetCheck(false);
	if(Selec == true)
		pCmdUI->SetCheck(true);
		
}

void COpenGLView::OnSelectiontestClear()
{
	Seeds.clear();
	GrowThresholds.clear();

	Test.FilterGrayscale(BMPsource->data, Grayimage->data, BMPsource->sizeX, BMPsource->sizeY);
	//Test.FilterGrayscale((unsigned char*)cvImage->imageData, Grayimage->data, cvImage->width, cvImage->height);
	Test.ImageHistogram(Grayimage->data, Grayimage->width, Grayimage->height, Original_Histogram, L);

	LoadGrayTextures(Grayimage);
	this->Invalidate();
}

void COpenGLView::OnUpdateSelectiontestClear(CCmdUI *pCmdUI)
{
	if ((int)Seeds.size() == 0)
	{
		pCmdUI->Enable(false);
	}

	else
		pCmdUI->Enable(true);
}

void COpenGLView::OnDentalfuncionRegiongrowing_8()
{
	if(Grayimage->status)
	{
		Test.RegionGrowing_8(Grayimage->data, Grayimage->width, Grayimage->height, &Seeds[0], (int)Seeds.size(), 1);

		LoadGrayTextures(Grayimage);

		Invalidate(true);
	}
	else
		AfxMessageBox("You should create GrayImage first!");
}

void COpenGLView::OnDentalfuncionStddev()
{
	if(Grayimage->status)
	{
		Test.StdDeviationTransform(Grayimage->data, Grayimage->width, Grayimage->height, 3);
		Test.ImageHistogram(Grayimage->data, Grayimage->width, Grayimage->height, Processed_Histogram, L);

		LoadGrayTextures(Grayimage);

		Invalidate(true);
	}
	else
		AfxMessageBox("You should create GrayImage first!");
}

void COpenGLView::OnDentalfuncionRegiongrowingwithstddev()
{
	if(Grayimage->status)
	{
		//
		//

		LoadGrayTextures(Grayimage);

		Invalidate(true);
	}
	else
		AfxMessageBox("You should create GrayImage first!");
}

void COpenGLView::OnDentalfuncionAdaptiveregiongrowing()
{
	if(Grayimage->status)
	{
		if( (int)Seeds.size() > 0 )
		{
			Test.AdaptiveRegionGrowing(Grayimage->data, Grayimage->width, Grayimage->height, &Seeds[0], (int)Seeds.size() );
			LoadGrayTextures(Grayimage);

			Invalidate(true);
		}
		else
		{
			CString str;
			str.Format(_T("No Seed points!"));
			AfxMessageBox(str);
		}
	}
	else
		AfxMessageBox("You should create GrayImage first!");
}

void COpenGLView::OnDentalfuncionCombineadaptiveregiongrowing()
{
	if(Grayimage->status)
	{
		unsigned short* PixelBuf = new unsigned short[Grayimage->width*Grayimage->height];
		memcpy(PixelBuf, Grayimage->data, sizeof(unsigned short)*Grayimage->width*Grayimage->height);

		Test.AdaptiveRegionGrowing(Grayimage->data, Grayimage->width, Grayimage->height, &Seeds[0], (int)Seeds.size());

		int w = Grayimage->width;
		int h = Grayimage->height;

		for (int j=0; j<h; j++)
		{
			for (int i=0; i<w; i++)
			{
				if (Grayimage->data[i+j*w] == 0)
				{
					PixelBuf[i+j*w] = 0;
				}
			}
		}
		memcpy(Grayimage->data, PixelBuf, sizeof(unsigned short)*w*h);
		delete[] PixelBuf;

		LoadGrayTextures(Grayimage);

		Invalidate(true);
	}
	else
		AfxMessageBox("You should create GrayImage first!");
}

void COpenGLView::OnDentalfuncionStdDevStretch()
{
	if(Grayimage->status)
	{
		
		{
			Test.StdDeviationStretch(Grayimage->data, Grayimage->width, Grayimage->height, 3);
			LoadGrayTextures(Grayimage);

			Invalidate(true);
		}

	}
	else
		AfxMessageBox("You should create GrayImage first!");
}

void COpenGLView::ToothEllipseFit(IplImage* cvImage)
{
	CvMemStorage* stor;   // 不明
    CvSeq* cont;          // 不明
    CvBox2D32f* box;
    CvPoint* PointArray;
    CvPoint2D32f* PointArray2D32f;

	cvThresholding = cvCloneImage( cvImage );  // 將image03複製到image02 & image04中
    cvEllipseFit = cvCloneImage( cvImage );

    
    // 斐膘雄怓賦凳唗蹈
    stor = cvCreateMemStorage(0);  // 不明
    cont = cvCreateSeq(CV_SEQ_ELTYPE_POINT, sizeof(CvSeq), sizeof(CvPoint) , stor);  // 不明
    
    // 媼硉趕芞砉.
    cvThreshold( cvImage, cvThresholding, 70, 255, CV_THRESH_BINARY );  // 二值化, 70是預設門檻值
    
    // 扆梑垀衄謫尷.
    cvFindContours( cvThresholding, stor, &cont, sizeof(CvContour), 
                    CV_RETR_EXTERNAL , CV_CHAIN_APPROX_SIMPLE , cvPoint(0,0));  // 找輪廓
    
    // Clear images. IPL use.
    cvZero(cvThresholding);  
    cvZero(cvEllipseFit);
    
    // 掛悜遠餅秶垀衄謫尷甜蚚邳埴攜磁.
    for(;cont;cont = cont->h_next)
    {   
        int i; // Indicator of cycle.
        int count = cont->total; // This is number point in contour
        CvPoint center;
        CvSize size;
        
        // Number point must be more than or equal to 6 (for cvFitEllipse_32f).        
        if( count < 6 )
            continue;
        
        // Alloc memory for contour point set.    
        PointArray = (CvPoint*)malloc( count*sizeof(CvPoint) );
        PointArray2D32f= (CvPoint2D32f*)malloc( count*sizeof(CvPoint2D32f) );
        
        // Alloc memory for ellipse data.
        box = (CvBox2D32f*)malloc(sizeof(CvBox2D32f));
        
        // Get contour point set.
        cvCvtSeqToArray(cont, PointArray, CV_WHOLE_SEQ);
        
        // Convert CvPoint set to CvBox2D32f set.
        for(i=0; i<count; i++)
        {
            PointArray2D32f[i].x = (float)PointArray[i].x;
            PointArray2D32f[i].y = (float)PointArray[i].y;
        }
        
        //攜磁絞ヶ謫尷.
        cvFitEllipse(PointArray2D32f, count, box);  // 橢圓擬合
        
        // 餅秶絞ヶ謫尷.
        cvDrawContours(cvEllipseFit,cont,CV_RGB(255,255,255),  // 畫出輪廓
		CV_RGB(255,255,255),0,1,8,cvPoint(0,0));
        
        // Convert ellipse data from float to integer representation.
        center.x = cvRound(box->center.x);
        center.y = cvRound(box->center.y);
        size.width = cvRound(box->size.width*0.5);
        size.height = cvRound(box->size.height*0.5);
        box->angle = -box->angle;
        
        // Draw ellipse.
        cvEllipse(cvEllipseFit, center, size,
                  box->angle, 0, 360,
                  CV_RGB(0,0,255), 1, CV_AA, 0);
        
        // Free memory.          
        free(PointArray);
        free(PointArray2D32f);
        free(box);
    }
}
void COpenGLView::OnSnakeGreedy()  // 測試 Snake 演算法, 拜託!一定要成功~~
{
	if(Grayimage->status)
	{
		int n = Grayimage->width*Grayimage->height;
		Test_image = new unsigned char[Grayimage->width*Grayimage->height];
			
		for (int i=0; i<n; i++)
		{
			Test_image[i] = Grayimage->data[i];
		}

		SnakeLink* Contour = new SnakeLink[201];
		//SnakeLink Contour[10];
		int realnum;
		int num = 200;
		//int r = (Grayimage->width+Grayimage->height)/5.0;
		int r = 20;

		// num = Contour的大小-1, 
		// 初始化snake輪廓
		SnakeInital(Contour, realnum, num, Grayimage->width, Grayimage->height, Test_image, r);
		SnakeMotionAlgorithm(Contour, realnum, num*2, Test_image, Grayimage->width, Grayimage->height, 1000, -1);

		for (int i=0; i<=realnum; i++)
		{
			Grayimage->data[Contour[i].x+Contour[i].y*Grayimage->width] = 255;
		}

		delete[] Test_image;

		LoadGrayTextures(Grayimage);
		Invalidate(true);
	}
	else
		AfxMessageBox("You should create GrayImage first!");
}

void COpenGLView::OnUpdateSnakeGreedy(CCmdUI *pCmdUI)
{

}

void COpenGLView::OnSpatialFindmax()
{
	if(Grayimage->status)
	{
		int Max = 0;
		int n = Grayimage->width*Grayimage->height;

		for (int i=0; i<n; i++)
		{
			if(Grayimage->data[i] > Max)
				Max = Grayimage->data[i];
		}

		CString str;
		str.Format(_T("MaxGray : %d",Max));
		AfxMessageBox(str);
	}
	else
		AfxMessageBox("You should create GrayImage first!");
}

void COpenGLView::OnDentalfuncionThresholdvalue()
{
	ThresholdDlg dlg;
	dlg.DoModal();
}

void COpenGLView::OnInfoRegionsnum()
{
	CString str;
	str.Format(_T("%d"), (int)Seeds.size());
	AfxMessageBox(str);
}

void COpenGLView::OnDentalfuncionGetregioncontour()
{
	if(Grayimage->status)
	{
		Test.FilterGrayscale(BMPsource->data, Grayimage->data, Grayimage->width, Grayimage->height);

		ImageCoord P;

		//============================= 輪廓尋邊, 無排序方式 ================================
		int n2 = (int)Seeds.size();
		int n3;
		for (int i=0; i<n2; i++)
		{
			n3 = (int)GrowRegions[i].Elements.size();
			for (int j=0; j<n3; j++)
			{
				P = GrowRegions[i].Elements[j];
				Grayimage->data[P.x + P.y*Grayimage->width] = 255;
			}
		}
		for (int i=0; i<Grayimage->width*Grayimage->height; i++)
		{
			if( Grayimage->data[i] != 255 )
				Grayimage->data[i] = 0;
		}

		int n;
		ImageRegion Result;

		//=================== 區域空洞補償 =====================
		n = (int)InitialZeroCurvePts.size();
		for (int i=0; i<n; i++)
		{
			P = InitialZeroCurvePts[i];
			Grayimage->data[P.x + P.y*Grayimage->width] = 255;
		}
		FullRegion.Elements.clear();
		for (int i=0; i<Grayimage->width; i++)
		{
			for ( int j=0; j<Grayimage->height; j++ )
			{
				if( Grayimage->data[i+j*Grayimage->width] == 255 )
				{
					P.x = i;
					P.y = j;
					FullRegion.AddElement(P);
				}
			}
		}

		//================================ 計算補償後的區域輪廓 ======================================
		Test.SearchRegionContour_4(Grayimage->data, Grayimage->width, Grayimage->height, &Result);
		Test.FilterGrayscale(BMPsource->data, Grayimage->data, Grayimage->width, Grayimage->height);
		CurrentContour.clear();
		n = (int)Result.Elements.size();
		for (int i=0; i<n; i++)
		{
			P = Result.Elements[i];
			Grayimage->data[P.x + P.y*Grayimage->width] = 255;
			CurrentContour.push_back(P);   // 區域成長的輪廓, 可以做為下一張切層的initial state
		}
		//===================================================================================

		LoadGrayTextures(Grayimage);

		Invalidate(true);
	}
	else
		AfxMessageBox("You should create GrayImage first!");
}

void COpenGLView::OnDentalfuncionSavecontour2file()
{
	//fstream file;
	int n = RegionContours[0].Ele_Num;

	Contourfile<<Idx<<endl;

	for(int i=0; i<n; i++)
	{
		Contourfile<<" ";
		Contourfile<<RegionContours[0].Elements[i].x;
		Contourfile<<" ";
		Contourfile<<RegionContours[0].Elements[i].y;

		Contourfile<<endl;
	}

	Idx++;
}

void COpenGLView::OnDentalfuncionBlacttowhite()
{
	if(Grayimage->status)
	{
		int x = Grayimage->width*Grayimage->height;
		for (int i=0; i<x; i++)
		{
			if(Grayimage->data[i] == 0)
				Grayimage->data[i] = 255;
		}

		LoadBMPTextures_cv(cvImage);
		LoadGrayTextures(Grayimage);

		Invalidate(true);
	}
	else
		AfxMessageBox("You should create GrayImage first!");
}

void COpenGLView::OnEdgedetectionLaplacian()
{
	if(Grayimage->status)
	{
		Test.FilterED_Laplace(Grayimage->data, Grayimage->width, Grayimage->height);

		LoadBMPTextures_cv(cvImage);
		LoadGrayTextures(Grayimage);

		Invalidate(true);
	}
	else 
		AfxMessageBox("You should create GrayImage first!");
}

void COpenGLView::OnSnakeLevelset()
{
	COpenGLDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	if(pDoc->IsROI == TRUE)
	{
		CString str;

		for (int i=0; i<30; i++)
		{
			LevelSetMethod_CenDiffer(0.04, 5.0, 1.0, 5.0, pDoc->ROI_Phi, pDoc->ROI_EdgeMap, pDoc->ROIimage.width, pDoc->ROIimage.height, 0);
		}

		N_LevelSetContour.Elements.clear();
		Test.CalZeroLevelInnerContour_Random(pDoc->ROI_Phi, pDoc->ROIimage.width, pDoc->ROIimage.height, &N_LevelSetContour);
		pDoc->ResetCurrentImage(pDoc->PixelData_Z, pDoc->CurrentImage, pDoc->CurrentIidx, pDoc->Dim[0], pDoc->Dim[1]);
		ImageCoord P;
		int n = (int)N_LevelSetContour.Elements.size();
		ImageCoord* copied = new ImageCoord[n];
		for (int i=0; i<n; i++)
		{
			P = N_LevelSetContour.Elements[i];
			P.x += pDoc->ROImin.x;
			P.y += pDoc->ROImin.y;
			copied[i] = P;
			pDoc->CurrentImage[P.x+P.y*pDoc->Dim[0]] = 255;
		}

		N_LevelSetContour.Elements.clear();
		for (int i=0; i<n; i++){
			N_LevelSetContour.Elements.push_back(copied[i]);
		}

		pDoc->SetCT_slice_texture(pDoc->CTtextures_Z, pDoc->Dim[0], pDoc->Dim[1], pDoc->CurrentImage);
		delete[] copied;

		Invalidate(true);
	}
	else
		AfxMessageBox("You should create GrayImage first!");
}

void COpenGLView::OnSnakeContour()  // 改寫成 DICOM 專用, 將影像整數座標轉換為浮點數真實比例座標
{
	COpenGLDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	CString str;


	// 重新載入 CT slice image
	pDoc->ResetCurrentImage(pDoc->PixelData_Z, pDoc->CurrentImage, pDoc->CurrentIidx, pDoc->Dim[0], pDoc->Dim[1]);
	glDeleteTextures(1, pDoc->CTtextures_Z);
	pDoc->SetCT_slice_texture(pDoc->CTtextures_Z, pDoc->Dim[0], pDoc->Dim[1], pDoc->CurrentImage);

	// 測試 Zero level curve 的內插效果(將 ROI 的 Phi 轉換到全域的 Phi)
	int n;

	if(pDoc->GlobalPhi != NULL)
		delete[] pDoc->GlobalPhi;

	pDoc->GlobalPhi = new double[pDoc->Dim[0]*pDoc->Dim[1]];
	n = pDoc->Dim[0]*pDoc->Dim[1];
	for (int i=0; i<n; i++)
	{
		pDoc->GlobalPhi[i] = 6.0;
	}
	
	int w = pDoc->ROIimage.width;
	int h = pDoc->ROIimage.height;
	int idx, idx2;
	double Rho = 6.0;

	for (int i=0; i<w; i++)
	{
		for (int j=0; j<h; j++)
		{
			idx = (i+pDoc->ROImin.x) + (j+pDoc->ROImin.y)*pDoc->Dim[0];
			idx2 = i+j*w;

			pDoc->GlobalPhi[idx] = pDoc->ROI_Phi[idx2];
		}
	}

	ZeroLevel.clear();
	n =  Test.InterpolateFloatingContour(pDoc->GlobalPhi, pDoc->Dim[0], pDoc->Dim[1], &ZeroLevel);  // 計算 2D 內插輪廓


	// 貼圖座標, 需參考
	LU.x = pDoc->MapCoordLU[0];
	LU.y = pDoc->MapCoordLU[1];
	LU.z = pDoc->MapCoordLU[2];

	RU.x = pDoc->MapCoordRU[0];
	RU.y = pDoc->MapCoordRU[1];
	RU.z = pDoc->MapCoordRU[2];

	RL.x = pDoc->MapCoordRL[0];
	RL.y = pDoc->MapCoordRL[1];
	RL.z = pDoc->MapCoordRL[2];

	LL.x = pDoc->MapCoordLL[0];
	LL.y = pDoc->MapCoordLL[1];
	LL.z = pDoc->MapCoordLL[2];

	CalZeroLevelPt3d(&ZeroLevel, &ZeroLevel3d, RU, LU, RL, LL, pDoc->Dim[0], pDoc->Dim[1]); // 將內插的 Zero Level Set 轉換為 3D 座標

	// 修正 3D 座標轉換的誤差
	n = (int)ZeroLevel3d.size();
	Vertex* Modifie = new Vertex[n];
	for (int i=0; i<n; i++)
	{
		Modifie[i].x = ZeroLevel3d[i].x + pDoc->Spacement[0]/2.0;
		Modifie[i].y = ZeroLevel3d[i].y + pDoc->Spacement[1]/2.0;
		Modifie[i].z = ZeroLevel3d[i].z;
	}
	ZeroLevel3d.clear();
	for (int i=0; i<n; i++)
	{
		ZeroLevel3d.push_back(Modifie[i]);
	}

	// 計算 Phi 的整數內圍輪廓
	N_LevelSetContour.Elements.clear();
	vector<ImageCoord> ROIcontour;
	vector<ImageCoord> GlobalContour;
	Test.CalZeroLevelInnerContour_Random(pDoc->GlobalPhi, pDoc->Dim[0], pDoc->Dim[1], &N_LevelSetContour);  // 就是這行害的!!
	ImageCoord P;
	n = (int)N_LevelSetContour.Elements.size();

	// 將內圍輪廓由 全域 轉為 ROI 內
	for (int i=0; i<(int)N_LevelSetContour.Elements.size(); i++)
	{
		P = N_LevelSetContour.Elements[i];
		GlobalContour.push_back(P);

		//// 視覺化測試(測試無誤)
		//pDoc->CurrentImage[P.x+P.y*pDoc->Dim[0]] = 255;

		P.x = P.x - pDoc->ROImin.x;
		P.y = P.y - pDoc->ROImin.y;
		
		ROIcontour.push_back(P);
	}

	// 計算 ROI phi 內的面積
	InnerArea = pDoc->CalPhiInnerArea( pDoc->ROI_Phi, pDoc->ROIimage.width, pDoc->ROIimage.height );
	//str.Format(_T("Phi inner area = %d"), InnerArea);
	//AfxMessageBox(str);

	if( InnerArea > 50 )  // 當 Phi 的 Inner Region 過小時, 不更新 Intensity Prior
	{
		//==================== 20110618, 計算 Intensity Prior =======================
		//int objA, backA;
		pDoc->ResetCurrentROI(pDoc->CurrentImage, &pDoc->ROIimage, pDoc->ROImax, pDoc->ROImin, pDoc->Dim[0], pDoc->Dim[1]);
		Test.UpdateIntensityPrior(pDoc->ROIimage.data, pDoc->ROI_Phi, pDoc->ROIimage.width, pDoc->ROIimage.height, 2, &ROIcontour, ObjectHistogram, BackgroundHistogram, &ObjArea, &BacArea );

		Test.HistogramNormalization(BackgroundHistogram, BacArea, 256, NormalizedBackgroundHist);
		Test.HistogramNormalization(ObjectHistogram, ObjArea, 256, NormalizedObjectHist);

		if (BacArea>ObjArea)
			Test.HistogramPostProcess3(NormalizedBackgroundHist, NormalizedObjectHist, BacArea, 256);
		else
			Test.HistogramPostProcess3(NormalizedBackgroundHist, NormalizedObjectHist, ObjArea, 256);

		Test.FlippedHistogram(NormalizedObjectHist, 256);
		//============================================================================
	}
	else
	{
		str.Format(_T("Inner Area<50"));
		AfxMessageBox(str);
	}

	// 重新計算 ROI 影像參數
	pDoc->CalROIpos( &GlobalContour, 10, &(pDoc->ROImax), &(pDoc->ROImin));
	pDoc->ROIimage.width = (pDoc->ROImax.x-pDoc->ROImin.x)+1;
	pDoc->ROIimage.height = (pDoc->ROImax.y-pDoc->ROImin.y)+1;

	if(pDoc->ROIimage.data != NULL)
	{delete[] pDoc->ROIimage.data;}

	pDoc->ROIimage.data = new unsigned short[pDoc->ROIimage.width*pDoc->ROIimage.height];

	// 重新計算 ROI Phi
	if(pDoc->ROI_Phi != NULL)
	{delete[] pDoc->ROI_Phi;}
	pDoc->ROI_Phi = new double[pDoc->ROIimage.width*pDoc->ROIimage.height];

	pDoc->GlobalPhitoROIPhi(pDoc->GlobalPhi, pDoc->ROI_Phi, pDoc->Dim[0], pDoc->Dim[1], pDoc->ROImax, pDoc->ROImin);

	// 將 Global phi 存為 next slice 的 ROI shape prior
	if ( pDoc->ROI_ShapePrior != NULL )
	{delete[] pDoc->ROI_ShapePrior;}
	pDoc->ROI_ShapePrior = new double[pDoc->ROIimage.width*pDoc->ROIimage.height];

	for (int i=0; i<pDoc->ROIimage.width; i++)
	{
		for (int j=0; j<pDoc->ROIimage.height; j++)
		{
			idx = i+j*pDoc->ROIimage.width;
			pDoc->ROI_ShapePrior[idx] = pDoc->ROI_Phi[idx]*pDoc->ROI_Phi[idx];
			//pDoc->ROI_ShapePrior[idx] = pDoc->ROI_Phi[idx];
		}
	}

	// Shape prior 單位化
	int Max = 0;
	n = pDoc->ROIimage.width*pDoc->ROIimage.height;
	for (int i=0; i<n; i++)
	{
		if( pDoc->ROI_ShapePrior[i]>Max )
			Max = pDoc->ROI_ShapePrior[i];
	}

	for (int i=0; i<n; i++)
	{
		pDoc->ROI_ShapePrior[i] = pDoc->ROI_ShapePrior[i]/Max;
	}
	//

	delete[] Modifie;

	Invalidate(1);
}

void COpenGLView::OnUpdateSnakeContour(CCmdUI *pCmdUI)
{
	if((int)N_LevelSetContour.Elements.size()>0)
		pCmdUI->Enable(1);
	
	else
		pCmdUI->Enable(0);
}

void COpenGLView::OnSelectiontestPen()
{
	Pen = !Pen;
}

void COpenGLView::OnSelectiontestSetlevelmap() // 2011/06/14 改寫成可用於 DICOM image
{

	if(BackgroundHistogram != NULL)     // 背景區域直方圖
	{delete[] BackgroundHistogram;}
	BackgroundHistogram = new int[256];

	if(ObjectHistogram != NULL)         // 物體區域直方圖
	{delete[] ObjectHistogram;}
	ObjectHistogram = new int[256];

	if(NormalizedBackgroundHist != NULL)   // 單位化的背景區域直方圖
	{delete[] NormalizedBackgroundHist;}
	NormalizedBackgroundHist = new double[256];

	if(NormalizedObjectHist != NULL)       // 單位化的物體區域直方圖
	{delete[] NormalizedObjectHist;}
	NormalizedObjectHist = new double[256];

	////===============================================================================================

	//============================ DICOM level set 設置 ================================
	COpenGLDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	int x_max, x_min, y_max, y_min;
	x_max = 0;
	x_min = pDoc->Dim[0];
	y_max = 0;
	y_min = pDoc->Dim[1];

	ImageCoord P;
	vector<ImageCoord> Temp;
	pDoc->ResetCurrentImage(pDoc->PixelData_Z, pDoc->CurrentImage, pDoc->CurrentIidx, pDoc->Dim[0], pDoc->Dim[1]);
	Test.CalContinuousPts2D(&InitialZeroCurvePts, &Temp);
	int n = (int)Temp.size();

	// 標示出手繪contour
	for (int i=0; i<n; i++)
	{
		P = Temp[i];
		//pDoc->CurrentImage[P.x + P.y*pDoc->Dim[0]] = 255;

		// 計算 bounding rectangle 邊界
		if(P.x>x_max)
			x_max = P.x;
		if(P.x<x_min)
			x_min = P.x;
		if(P.y>y_max)
			y_max = P.y;
		if(P.y<y_min)
			y_min = P.y;
	}

	x_max += 10; 
	x_min -= 10;
	y_max += 10;
	y_min -= 10;

	pDoc->ROImax.x = x_max;
	pDoc->ROImax.y = y_max;

	pDoc->ROImin.x = x_min;
	pDoc->ROImin.y = y_min;

	pDoc->ROIimage.width = (x_max-x_min)+1;
	pDoc->ROIimage.height = (y_max-y_min)+1;

	if(pDoc->ROIimage.data != NULL)
		delete[] pDoc->ROIimage.data;

	pDoc->ROIimage.data = new unsigned short[pDoc->ROIimage.width*pDoc->ROIimage.height];
	pDoc->ROIimage.status = TRUE;
	pDoc->IsROI = TRUE;


	// 複製ROI影像
	int w = pDoc->ROIimage.width;
	int h = pDoc->ROIimage.height;
	for (int i=0; i<w; i++)
	{
		for (int j=0; j<h; j++)
		{
			pDoc->ROIimage.data[i+j*w] = pDoc->CurrentImage[(i+x_min)+(j+y_min)*pDoc->Dim[0]];
		}
	}

	//// 視覺測試, ROI 的 copied data 包含 視覺測試的boundary
	//for (int i=x_min; i<=x_max; i++)
	//{
	//	pDoc->CurrentImage[i+y_max*pDoc->Dim[0]] = 255;
	//	pDoc->CurrentImage[i+y_min*pDoc->Dim[0]] = 255;
	//}
	//for (int j=y_min; j<=y_max; j++)
	//{
	//	pDoc->CurrentImage[x_min+j*pDoc->Dim[0]] = 255;
	//	pDoc->CurrentImage[x_max+j*pDoc->Dim[0]] = 255;
	//}

	glDeleteTextures(1, pDoc->CTtextures_Z);
	pDoc->SetCT_slice_texture(pDoc->CTtextures_Z, pDoc->Dim[0], pDoc->Dim[1], pDoc->CurrentImage);


	double* ROIgrad = new double[w*h];  // 暫存用的 ROI 影像梯度
	ImageGradientMagnitude(pDoc->ROIimage.data, ROIgrad, w, h);

	if(pDoc->ROI_Phi != NULL)
		delete[] pDoc->ROI_Phi;

	pDoc->ROI_Phi = new double[w*h];

	if(pDoc->ROI_EdgeMap != NULL)
		delete[] pDoc->ROI_EdgeMap;

	pDoc->ROI_EdgeMap = new double[w*h];
	EdgeIndicator(ROIgrad, pDoc->ROI_EdgeMap, w, h);

	ImageCoord BCpt;
	double cx, cy;
	int sx, sy;
	sx = sy = 0;
	n = (int)Temp.size();
	
	for (int i=0; i<n; i++)
	{
		sx += Temp[i].x;
		sy += Temp[i].y;
	}
	cx = (double)sx/n;
	cy = (double)sy/n;
	BCpt.x = (int)(cx+0.5)-x_min;
	BCpt.y = (int)(cy+0.5)-y_min;

	n = pDoc->ROIimage.width*pDoc->ROIimage.height;
	for (int i=0; i<n; i++)
	{
		pDoc->ROI_Phi[i] = 1.0;
	}
	n = (int)Temp.size();
	for (int i=0; i<n; i++) // Region Boundary
	{
		P = Temp[i];
		P.x = P.x-x_min;
		P.y = P.y-y_min;
		pDoc->ROI_Phi[P.x + P.y*w] = 0;
	}
	
	Test.DefineInnerRegionofPhi( BCpt, w, h, pDoc->ROI_Phi, 6.0);
	n = w*h;
	for (int i=0; i<n; i++)
	{
		if( pDoc->ROI_Phi[i] == 0 )
			pDoc->ROI_Phi[i] = 0;
		else if( pDoc->ROI_Phi[i] < 0 )
			pDoc->ROI_Phi[i] = -6.0;
		else
			pDoc->ROI_Phi[i] = 6.0;
	}

	//================== 視覺測試(成功!!) =====================
	//int idx, idx2;
	//for (int i=0; i<w; i++)
	//{
	//	for (int j=0; j<h; j++)
	//	{
	//		idx = (i+x_min)+(j+y_min)*pDoc->Dim[0];
	//		idx2 = i+j*w;
	
	//		if( pDoc->ROI_Phi[idx2] == 0 )
	//			pDoc->CurrentImage[idx] = 255;
	//		else if( pDoc->ROI_Phi[idx2] > 0 )
	//			pDoc->CurrentImage[idx] = 127;
	//		else 
	//			pDoc->CurrentImage[idx] = 0;
	//	}
	//}
	pDoc->SetCT_slice_texture(pDoc->CTtextures_Z, pDoc->Dim[0], pDoc->Dim[1], pDoc->CurrentImage);
	delete[] ROIgrad;   // 清除 ROI 影像梯度 memory

	Invalidate(1);
}

void COpenGLView::OnUpdateSelectiontestSetlevelmap(CCmdUI *pCmdUI)
{
	//if(Grayimage->status)
	//	pCmdUI->Enable(1);
	//else
	//	pCmdUI->Enable(0);

	COpenGLDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	if(pDoc->CTtextures_Z)
		pCmdUI->Enable(1);
	else
		pCmdUI->Enable(0);
}


void COpenGLView::OnMenu32886() // Set ShapePrior
{
	int n = Grayimage->width*Grayimage->height;

	if (ShapePrior != NULL)
		delete[] ShapePrior;
	if (ShapePriorDx != NULL)
		delete[] ShapePriorDx;
	if (ShapePriorDy != NULL)
		delete[] ShapePriorDy;

	ShapePrior = new double[n];
	ShapePriorDx = new double[n];
	ShapePriorDy = new double[n];

	// 將目前影像的最終 Phi , 設定為下張處理影像的 ShapePrior
	memcpy(ShapePrior, Phi, n*sizeof(double));
	ShapePrior_PartialX(ShapePrior, ShapePriorDx, Grayimage->width, Grayimage->height);
	ShapePrior_PartialY(ShapePrior, ShapePriorDy, Grayimage->width, Grayimage->height);
}

void COpenGLView::OnUpdateMenu32886(CCmdUI *pCmdUI)
{
	if(Grayimage->status)
		pCmdUI->Enable(1);
	else
		pCmdUI->Enable(0);
}

void COpenGLView::OnSnakeSetintensityprior()
{
	ImageCoord P;
	ImageRegion ContourPts;
	int n = Grayimage->width*Grayimage->height;
	unsigned short* RegionMap = new unsigned short[Grayimage->width*Grayimage->height];

	memcpy(RegionMap, Grayimage->data, Grayimage->width*Grayimage->height*sizeof(short));
	Test.SearchRegionContour_4(RegionMap, Grayimage->width, Grayimage->height, &ContourPts);

	//================ Copy contour data to backup ================
	//InitialContour.clear();
	n = (int)ContourPts.Elements.size();
	for (int i=0; i<n; i++)
	{
		P = ContourPts.Elements[i];
		//InitialContour.push_back(P);
	}
	//================ Set Level set phi ==================

	n = Grayimage->width*Grayimage->height;

	if (ShapePrior != NULL)
		delete[] ShapePrior;

	ShapePrior = new double[n];

	
	memcpy(ShapePrior, RegionMap, n*sizeof(short));
}

void COpenGLView::OnUpdateSnakeSetintensityprior(CCmdUI *pCmdUI)
{
	if(Grayimage->status)
		pCmdUI->Enable(1);
	else
		pCmdUI->Enable(0);
}

void COpenGLView::OnSnakeImprovedlevelset()
{
	if(Grayimage->status)
	{
		CString str;

		memcpy(PrecedingPhi, Phi, Grayimage->width*Grayimage->height);
		for (int i=0; i<30; i++)
		{
			ImprovedLevelSetMethod_Singled(0.04, 5.0, 0.5, 5.0, Phi, EdgeMap, EdgeDxMap, EdgeDyMap, 0.5, ShapePrior, ShapePriorDx, ShapePriorDy, BMPsource->sizeX, BMPsource->sizeY);	
		}

		//========== visualization test ================
		double Max = 0;
		double Min = 0;
		for (int i=0; i<Grayimage->width*Grayimage->height; i++) // find max & min in Level Set Map
		{
			if (Phi[i] > Max)
				Max = Phi[i];
			if (Phi[i] < Min) 
				Min = Phi[i];
		}

		//int Temp;

		Test.FilterGrayscale(BMPsource->data, Grayimage->data, BMPsource->sizeX, BMPsource->sizeY);

		for (int i=0; i<Grayimage->width*Grayimage->height; i++)
		{
			if(abs(Phi[i])<1.0 && Phi[i]<0)
				Grayimage->data[i] = 255;
		}

		LoadGrayTextures(Grayimage);

		Invalidate(true);
	}
	else
		AfxMessageBox("You should create GrayImage first!");
}

void COpenGLView::OnSnakeUseshapeprior()   
{
	Prior = !Prior;
}

void COpenGLView::OnUpdateSnakeUseshapeprior(CCmdUI *pCmdUI)
{
	if(Prior)
		pCmdUI->SetCheck(1);
	else
		pCmdUI->SetCheck(0);
}


void COpenGLView::OnDentalfuncionRogioncompensation()
{
	if( (int)Seeds.size()>0 && (int)InitialZeroCurvePts.size()>0 )
	{
		unsigned short* ObjectMap = new unsigned short[Grayimage->width*Grayimage->height];

		Test.RegionCompensation( (int)Seeds.size(), &GrowRegions[0], &InitialZeroCurvePts, ObjectMap, Grayimage->width, Grayimage->height );

		delete[] ObjectMap;
	}
}

void COpenGLView::OnSelectiontestSetinitiallevel() // 初始切層專用
{
	if( (int)CurrentContour.size()>0)
	{
		//====================== memory initialize ===========================
		if(CurrentPhi != NULL)
		{delete[] CurrentPhi;}
		CurrentPhi = new double[Grayimage->width*Grayimage->height];

		if(ShapePrior != NULL)
		{delete[] ShapePrior;}
		ShapePrior = new double[Grayimage->width*Grayimage->height];

		if(Phi != NULL)
		{delete[] Phi;}
		Phi = new double[Grayimage->width*Grayimage->height];

		if(BackgroundHistogram != NULL)
		{delete[] BackgroundHistogram;}
		BackgroundHistogram = new int[256];

		if(ObjectHistogram != NULL)
		{delete[] ObjectHistogram;}
		ObjectHistogram = new int[256];

		if(NormalizedBackgroundHist != NULL)
		{delete[] NormalizedBackgroundHist;}
		NormalizedBackgroundHist = new double[256];

		if(NormalizedObjectHist != NULL)
		{delete[] NormalizedObjectHist;}
		NormalizedObjectHist = new double[256];

		//====== 根據 initial slice 的 RegionGrowing結果 計算 下一張 slice 的 Initial Level Set Map ========
		double Rho = 6.0;
		ImageCoord P;
		int n = Grayimage->width*Grayimage->height;
		for (int i=0; i<n; i++)
			CurrentPhi[i] = 1.0;

		n = (int)FullRegion.Elements.size();
		for (int i=0; i<n; i++)  // Inner region of Phi
		{
			P = FullRegion.Elements[i];
			CurrentPhi[P.x+P.y*Grayimage->width] = -1*Rho;
		}

		n = (int)CurrentContour.size();
		for (int i=0; i<n; i++)  // Boundary of Phi
		{
			P = CurrentContour[i];
			CurrentPhi[P.x+P.y*Grayimage->width] = 0;
		}

		n = Grayimage->width*Grayimage->height;
		for (int i=0; i<n; i++)  // Outer region of Phi
		{
			if( CurrentPhi[i]>0 )
				CurrentPhi[i] = Rho;
		}

		memcpy(Phi, CurrentPhi, n*sizeof(double));
		memcpy(ShapePrior, CurrentPhi, n*sizeof(double));  // 暫時不須用到

		//================ 計算 Intensity prior ====================
		int objA, backA;
		Test.UpdateIntensityPrior( Grayimage->data, Phi, Grayimage->width, Grayimage->height, 5, &CurrentContour, ObjectHistogram, BackgroundHistogram, &objA, &backA);
		int Max = Test.FlippedHistogram(ObjectHistogram, 256);
		Test.HistogramNormalization(BackgroundHistogram, backA, 256, NormalizedBackgroundHist);
		Test.HistogramNormalization(ObjectHistogram, objA, 256, NormalizedObjectHist);

		//========== 輸出單位化的 Histogram 文字檔, 作圖用 =============
		fstream file, file2;
		file.open("../Background Hist.txt", ios::out);
			for (int i=0; i<256; i++)
			{
				file<< i << " ";
				file<< NormalizedBackgroundHist[i];
				file<<endl;
			}
		file.close();

		//int Max = Test.FlippedHistogram(ObjectHist, 256);
		file2.open("../Flipped Object Hist.txt", ios::out);
		for (int i=0; i<256; i++)
		{
			file2<< i << " ";
			file2<< NormalizedObjectHist[i];
			file2<<endl;
		}
		file2.close();

	}
	else
	{
		CString str;
		str.Format(_T("No Regiongrowing contour !"));
		AfxMessageBox(str);
	}

	LoadGrayTextures(Grayimage);
	Invalidate(1);
}

void COpenGLView::OnSelectiontestSetlevel()  // 非初始切層專用
{
	//===================	
	int n;
	ImageCoord P;
	//n = Grayimage->width*Grayimage->height;
	//memcpy(ShapePrior, Phi, n*sizeof(double));  // 尚不需要 Shape Prior

	Test.CalZeroLevelInnerContour_Random(Phi, Grayimage->width, Grayimage->height, &N_LevelSetContour); // Phi必須是正確無誤的
	CurrentContour.clear();


	// 轉存輪廓座標
	n = (int)N_LevelSetContour.Elements.size();
	for (int i=0; i<n; i++)
	{
		P = N_LevelSetContour.Elements[i];
		CurrentContour.push_back(P);
	}

	//================ 計算 Intensity prior ====================
	if(BackgroundHistogram != NULL)
	{delete[] BackgroundHistogram;}
	BackgroundHistogram = new int[256];

	if(ObjectHistogram != NULL)
	{delete[] ObjectHistogram;}
	ObjectHistogram = new int[256];

	if(NormalizedBackgroundHist != NULL)
	{delete[] NormalizedBackgroundHist;}
	NormalizedBackgroundHist = new double[256];

	if(NormalizedObjectHist != NULL)
	{delete[] NormalizedObjectHist;}
	NormalizedObjectHist = new double[256];

	int objA, backA;
	Test.UpdateIntensityPrior( Grayimage->data, Phi, Grayimage->width, Grayimage->height, 5, &CurrentContour, ObjectHistogram, BackgroundHistogram, &objA, &backA);
	int Max = Test.FlippedHistogram(ObjectHistogram, 256);
	Test.HistogramNormalization(BackgroundHistogram, backA, 256, NormalizedBackgroundHist);
	Test.HistogramNormalization(ObjectHistogram, objA, 256, NormalizedObjectHist);
}

void COpenGLView::OnInfoShowcurrentcontour()
{
	if( (int)CurrentContour.size()>0 && Grayimage->status)
	{
		ImageCoord P;
		int n = (int)CurrentContour.size();
		for (int i=0; i<n; i++)
		{
			P = CurrentContour[i];
			Grayimage->data[P.x+P.y*Grayimage->width] = 255;
		}

		LoadGrayTextures(Grayimage);
	}

	else
	{
		CString str;
		str.Format(_T("No contour data !"));
		AfxMessageBox(str);
	}

	Invalidate(1);
}

void COpenGLView::OnSnakeLevelSetIprior() // Level Set Method, 加入 Intensity Prior
{
	COpenGLDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	if( pDoc->ROIimage.data != NULL )
	{
		CString str;

		// 以前一次的輪廓為此次初始輪廓, 每次迭代完都計算新的 Intensity prior
		int n;
		//int BackArea;
		//int ObjArea;
		vector<ImageCoord> Contour;
		ImageCoord P;


		if(Branching == FALSE)
		{
			for (int i=0; i<10; i++)
			{
				LevelSetMethod_Iprior_2(0.04, 5.0, 0.5, 0.1, 5.0, pDoc->ROI_Phi, pDoc->ROI_EdgeMap, pDoc->ROIimage.width, pDoc->ROIimage.height, NormalizedObjectHist, NormalizedBackgroundHist, 256, pDoc->ROIimage.data);
			}
		}
		else
		{
			for (int i=0; i<10; i++)
			{
				LevelSetMethod_Iprior_2(0.04, 5.0, 0.1, 0.01, 5.0, pDoc->ROI_Phi, pDoc->ROI_EdgeMap, pDoc->ROIimage.width, pDoc->ROIimage.height, NormalizedObjectHist, NormalizedBackgroundHist, 256, pDoc->ROIimage.data);
			}
		}

		N_LevelSetContour.Ele_Num = 0;
		N_LevelSetContour.Elements.clear();
		Test.CalZeroLevelInnerContour_Random(pDoc->ROI_Phi, pDoc->ROIimage.width, pDoc->ROIimage.height, &N_LevelSetContour);

		n = (int)N_LevelSetContour.Elements.size();
		pDoc->ResetCurrentImage(pDoc->PixelData_Z, pDoc->CurrentImage, pDoc->CurrentIidx, pDoc->Dim[0], pDoc->Dim[1]);
		for (int i=0; i<n; i++)
		{
			P = N_LevelSetContour.Elements[i];
			P.x = P.x+pDoc->ROImin.x;
			P.y = P.y+pDoc->ROImin.y;
			pDoc->CurrentImage[P.x + P.y*pDoc->Dim[0]] = 255;
		}

		glDeleteTextures(1, pDoc->CTtextures_Z);
		pDoc->SetCT_slice_texture(pDoc->CTtextures_Z, pDoc->Dim[0], pDoc->Dim[1], pDoc->CurrentImage);

		Invalidate(true);
	}
	else
		AfxMessageBox("You should create GrayImage first!");
}

void COpenGLView::OnSnakeLevelsetsandiprior()  // Shape prior , coding 失敗
{
	COpenGLDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	if( pDoc->ROIimage.data != NULL )
	{
		CString str;

		// 以前一次的輪廓為此次初始輪廓, 每次迭代完都計算新的 Intensity prior
		int n;
		//int BackArea;
		//int ObjArea;
		vector<ImageCoord> Contour;
		ImageCoord P;

		for (int i=0; i<10; i++)
		{
			LevelSetMethod_IandSprior(0.04, 5.0, 0.5, 0.025, 0.5, 5.0, pDoc->ROI_Phi, pDoc->ROI_EdgeMap, pDoc->ROIimage.width, pDoc->ROIimage.height, NormalizedObjectHist, NormalizedBackgroundHist, 256, pDoc->ROIimage.data, pDoc->ROI_ShapePrior);

		}
		//
		N_LevelSetContour.Ele_Num = 0;
		N_LevelSetContour.Elements.clear();
		Test.CalZeroLevelInnerContour_Random(pDoc->ROI_Phi, pDoc->ROIimage.width, pDoc->ROIimage.height, &N_LevelSetContour);

		n = (int)N_LevelSetContour.Elements.size();
		pDoc->ResetCurrentImage(pDoc->PixelData_Z, pDoc->CurrentImage, pDoc->CurrentIidx, pDoc->Dim[0], pDoc->Dim[1]);
		for (int i=0; i<n; i++)
		{
			P = N_LevelSetContour.Elements[i];
			P.x = P.x+pDoc->ROImin.x;
			P.y = P.y+pDoc->ROImin.y;
			pDoc->CurrentImage[P.x + P.y*pDoc->Dim[0]] = 255;
		}
		//
		glDeleteTextures(1, pDoc->CTtextures_Z);
		pDoc->SetCT_slice_texture(pDoc->CTtextures_Z, pDoc->Dim[0], pDoc->Dim[1], pDoc->CurrentImage);

		Invalidate(true);
	}
	else
		AfxMessageBox("You should create GrayImage first!");
}

void COpenGLView::OnHistogramAroundcontour()  // 輸出不同狀態時的 Histogram, 供驗證
{
	if( (int)N_LevelSetContour.Elements.size()>0 )  // 輪廓座標資料來自 Menu"GetRegionContour"
	{

		CString str;
		fstream file, file2;
		file.open("../Background Hist.txt", ios::out);
			for (int i=0; i<256; i++)
			{
				
				file<< i << " ";
				file<< NormalizedBackgroundHist[i];
				file<<endl;
				
			}
		file.close();

		file2.open("../Flipped Object Hist.txt", ios::out);
		for (int i=0; i<256; i++)
		{
			file2<< i << " ";
			file2<< NormalizedObjectHist[i];
			file2<<endl;
		}
		file2.close();

		str.Format(_T("Background Area = %d, Object Area = %d"), BacArea, ObjArea);
		AfxMessageBox(str);
	}

	else
	{
		CString str;
		str.Format(_T(" No Contour data! "));
		AfxMessageBox(str);
	}
}

void COpenGLView::OnSnakeSavezerocurve()
{
	COpenGLDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	if( (int)ZeroLevel3d.size()>0 )
	{
		int n = (int)ToothVertices.size();
		int n2 = (int)ZeroLevel3d.size();
		Vertex* ContourZ = new Vertex[n2];
		double z_origin = -1*pDoc->Length[2]/2.0;

		for (int i=0; i<n2; i++)
		{
			ContourZ[i] = ZeroLevel3d[i];
			ContourZ[i].z = z_origin + pDoc->CurrentIidx*pDoc->Spacement[2];
		}
		ZeroLevel3d.clear();
		for (int i=0; i<n2; i++)
		{
			ZeroLevel3d.push_back(ContourZ[i]);
		}

		ToothVertices.push_back(ZeroLevel3d);
		delete[] ContourZ;
	}
	else
	{
		CString str;
		str.Format(_T(" NO Zero curve data!! "));
		AfxMessageBox(str);
	}
}

void COpenGLView::On32898()  // 將 LevelSetMethod 的內插輪廓存成 .pts, 亂點建網格
{
	fstream file;

	file.open("../ToothVertices.pts", ios::out);

	int n1, n2;
	n1 = (int)ToothVertices.size();
	
	for (int i=0; i<n1; i++)
	{
		n2 = ToothVertices[i].size();

		for (int j=0; j<n2; j++)
		{
			file << ToothVertices[i][j].x <<" ";
			file << ToothVertices[i][j].y <<" ";
			file << ToothVertices[i][j].z <<" ";
			file << endl;
		}
	}
	file.close();
}

void COpenGLView::OnInfoShowcontournumbers()
{
	CString str;
	str.Format(_T(" Number of contours = %d"), (int)ToothVertices.size());
	AfxMessageBox(str);
}

void COpenGLView::OnInfoShowdicom()
{
	COpenGLDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	CString str;

	//if( pDoc->PixelData_Z != NULL )
	//{
	//	LoadDICOMTexture(pDoc->PixelData_Z, pDoc->Dim[0], pDoc->Dim[1], &graytexture);
	//}

	//else
	//{
	//	str.Format(_T("No DICOM data!"));
	//}
}

void COpenGLView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// 切換不同切層的 CT 影像
	COpenGLDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	CString str;


	switch(nChar)
	{
	case VK_UP:

		if(pDoc->CTtextures_Z)
		{
			if(pDoc->CurrentIidx < (pDoc->Dim[2]-1))
			{
				pDoc->CurrentIidx++;
				pDoc->ResetCurrentImage(pDoc->PixelData_Z, pDoc->CurrentImage, pDoc->CurrentIidx, pDoc->Dim[0], pDoc->Dim[1]);

				if( (int)ZeroLevel3d.size()>0 )
				{
					// Intensity prior
					pDoc->ResetCurrentROI(pDoc->CurrentImage, &(pDoc->ROIimage), pDoc->ROImax, pDoc->ROImin, pDoc->Dim[0], pDoc->Dim[1]);

					if (pDoc->ROI_EdgeMap != NULL)
					{delete[] pDoc->ROI_EdgeMap;}
					pDoc->ROI_EdgeMap = new double[pDoc->ROIimage.width*pDoc->ROIimage.height];

					double* ROIgrad = new double[pDoc->ROIimage.width*pDoc->ROIimage.height];  
					ImageGradientMagnitude(pDoc->ROIimage.data, ROIgrad, pDoc->ROIimage.width, pDoc->ROIimage.height);
					EdgeIndicator(ROIgrad, pDoc->ROI_EdgeMap, pDoc->ROIimage.width, pDoc->ROIimage.height);

					delete[] ROIgrad;
					//
				}

				Invalidate(1);
			}
		}

		break;

	case VK_DOWN:

		if(pDoc->CTtextures_Z)
		{
			if(pDoc->CurrentIidx > 0)
			{
				pDoc->CurrentIidx--;
				pDoc->ResetCurrentImage(pDoc->PixelData_Z, pDoc->CurrentImage, pDoc->CurrentIidx, pDoc->Dim[0], pDoc->Dim[1]);

				if( (int)ZeroLevel3d.size()>0 )
				{
					// Intensity prior
					pDoc->ResetCurrentROI(pDoc->CurrentImage, &(pDoc->ROIimage), pDoc->ROImax, pDoc->ROImin, pDoc->Dim[0], pDoc->Dim[1]);

					if (pDoc->ROI_EdgeMap != NULL)
					{delete[] pDoc->ROI_EdgeMap;}
					pDoc->ROI_EdgeMap = new double[pDoc->ROIimage.width*pDoc->ROIimage.height];

					double* ROIgrad = new double[pDoc->ROIimage.width*pDoc->ROIimage.height];  
					ImageGradientMagnitude(pDoc->ROIimage.data, ROIgrad, pDoc->ROIimage.width, pDoc->ROIimage.height);
					EdgeIndicator(ROIgrad, pDoc->ROI_EdgeMap, pDoc->ROIimage.width, pDoc->ROIimage.height);

					delete[] ROIgrad;
					//
				}

				Invalidate(1);
			}
		}

		break;
	}

	CView::OnKeyDown(nChar, nRepCnt, nFlags);
}

void COpenGLView::OnSnakeClearallcontour()
{
	ToothVertices.clear();
}

void COpenGLView::OnInfoShowroiarea()
{
	CString str;
	COpenGLDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	if( pDoc->ROIimage.data != NULL ){
		str.Format(_T("ROI : width = %d, height = %d"), pDoc->ROIimage.width, pDoc->ROIimage.height);
		AfxMessageBox(str);
	}

	else
	{
		str.Format(_T("No DICOM data !"));
		AfxMessageBox(str);
	}
}

void COpenGLView::OnResetROI()
{
	CString str;
	COpenGLDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	if (pDoc->ROIimage.data != NULL)
	{
		N_LevelSetContour.Elements.clear();
		N_LevelSetContour.Ele_Num = 0;
		Test.CalZeroLevelInnerContour_Random(pDoc->GlobalPhi, pDoc->Dim[0], pDoc->Dim[1], &N_LevelSetContour);  // 作為下一張 CT image 的初始輪廓

		// 計算新的 ROI 角點座標
		pDoc->CalROIpos(&(N_LevelSetContour.Elements), 10, &(pDoc->ROImax), &(pDoc->ROImin) );

		// 計算新的 ROI 區域長寬
		pDoc->ROIimage.width = (pDoc->ROImax.x - pDoc->ROImin.x)+1;
		pDoc->ROIimage.height = (pDoc->ROImax.y - pDoc->ROImin.y)+1;

		// 配置 ROI image 的 memory
		if(pDoc->ROIimage.data != NULL)
		{delete[] pDoc->ROIimage.data;}

		pDoc->ROIimage.data = new unsigned short[pDoc->ROIimage.width*pDoc->ROIimage.height];
		pDoc->ROIimage.status = FALSE;


		// 重新設置ROI影像
		pDoc->ResetCurrentROI(pDoc->CurrentImage, &(pDoc->ROIimage), pDoc->ROImax, pDoc->ROImin, pDoc->Dim[0], pDoc->Dim[1]);

		// ROI 影像梯度
		double* ROIgrad = new double[pDoc->ROIimage.width*pDoc->ROIimage.height];  
		ImageGradientMagnitude(pDoc->ROIimage.data, ROIgrad, pDoc->ROIimage.width, pDoc->ROIimage.height);

		// ROI Phi & Edge indicator 的 memory 配置
		if(pDoc->ROI_Phi != NULL)
		{delete[] pDoc->ROI_Phi;}
		pDoc->ROI_Phi = new double[pDoc->ROIimage.width*pDoc->ROIimage.height];
		pDoc->GlobalPhitoROIPhi(pDoc->GlobalPhi, pDoc->ROI_Phi, pDoc->Dim[0], pDoc->Dim[1], pDoc->ROImax, pDoc->ROImin);

	
		if(pDoc->ROI_EdgeMap != NULL)
		{delete[] pDoc->ROI_EdgeMap;}
		// ROI 梯度函數圖
		pDoc->ROI_EdgeMap = new double[pDoc->ROIimage.width*pDoc->ROIimage.height];
		EdgeIndicator(ROIgrad, pDoc->ROI_EdgeMap, pDoc->ROIimage.width, pDoc->ROIimage.height);
	}

	else
	{
		str.Format(_T("No DICOM data ! or non-AutoLSM !"));
		AfxMessageBox(str);
	}
}

void COpenGLView::OnHistogramRoiphi()
{
	CString str;
	COpenGLDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	if ( pDoc->ROI_Phi != NULL )
	{
		int idx;
		fstream file, file2;

		// 輸出 ROI Level Set function
		file.open("../ROI Phi.txt", ios::out);
		file.precision(4);
		for (int i=0; i<pDoc->ROIimage.width; i++)
		{
			for ( int j=0; j<pDoc->ROIimage.height; j++ )
			{
				idx = i+j*pDoc->ROIimage.width;

				file<<left;
				file<<pDoc->ROI_Phi[idx];
				file<<" ";
			}
			file<<endl;
		}
		file.close();

		// 輸出 ROI shape prior
		file2.open("../ROI Shape prior.txt", ios::out);
		file2.precision(4);
		for (int i=0; i<pDoc->ROIimage.width; i++)
		{
			for ( int j=0; j<pDoc->ROIimage.height; j++ )
			{
				idx = i+j*pDoc->ROIimage.width;

				file2<<left;
				file2<<pDoc->ROI_ShapePrior[idx];
				file2<<" ";
			}
			file2<<endl;
		}
		file2.close();
	}

	else
	{
		str.Format(_T(" No Level set function!"));
		AfxMessageBox(str);
	}
}



void COpenGLView::OnSelectiontestSetphi1boundary()
{	
	CString str;

	if( Pen == true )
	{
		vector<ImageCoord> ClosedBoundary;  
		Test.CalContinuousPts2D(&InitialZeroCurvePts, &ClosedBoundary);  // 將畫筆軌跡 轉為 封閉邊界
 		InitialBoundaryPhi_1.push_back(ClosedBoundary);   // 存到 Coupled Level Set Phi 容器中	
		InitialZeroCurvePts.clear();
	}

	else
	{
		str.Format(_T(" No Initial boundary data! "));
		AfxMessageBox(str);
	}
}

void COpenGLView::OnSelectiontestSetphi2boundary()
{
	CString str;

	if( Pen == true )
	{
		vector<ImageCoord> ClosedBoundary;  
		Test.CalContinuousPts2D(&InitialZeroCurvePts, &ClosedBoundary);  // 將畫筆軌跡 轉為 封閉邊界
		InitialBoundaryPhi_2.push_back(ClosedBoundary);   // 存到 Coupled Level Set Phi 容器中	
		InitialZeroCurvePts.clear();
	}

	else
	{
		str.Format(_T(" No Initial boundary data! "));
		AfxMessageBox(str);
	}
}

void COpenGLView::OnSelectiontestSetcoupledlevelmap()
{
	CString str;
	COpenGLDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	if ( (int)InitialBoundaryPhi_1.size()>0 && (int)InitialBoundaryPhi_2.size()>0 )
	{
		int n1 = (int)InitialBoundaryPhi_1.size();
		int n2 = (int)InitialBoundaryPhi_2.size();

		CPoint ROI_Phi1_max, ROI_Phi1_min;
		CPoint ROI_Phi2_max, ROI_Phi2_min;
		ImageCoord P;

		pDoc->CalROIpos(&(InitialBoundaryPhi_1[0]), 10, &ROI_Phi1_max, &ROI_Phi1_min, n1);
		pDoc->CalROIpos(&(InitialBoundaryPhi_2[0]), 10, &ROI_Phi2_max, &ROI_Phi2_min, n2);

		// 計算 ROI phi 1 & ROI phi 2 的聯集 BoundingBox
		if( ROI_Phi1_max.x >= ROI_Phi2_max.x )
			pDoc->ROImax.x = ROI_Phi1_max.x;
		else
			pDoc->ROImax.x = ROI_Phi2_max.x;

		if( ROI_Phi1_max.y >= ROI_Phi2_max.y )
			pDoc->ROImax.y = ROI_Phi1_max.y;
		else
			pDoc->ROImax.y = ROI_Phi2_max.y;


		if( ROI_Phi1_min.x <= ROI_Phi2_min.x)
			pDoc->ROImin.x = ROI_Phi1_min.x;
		else
			pDoc->ROImin.x = ROI_Phi2_min.x;

		if( ROI_Phi1_min.y <= ROI_Phi2_min.y)
			pDoc->ROImin.y = ROI_Phi1_min.y;
		else
			pDoc->ROImin.y = ROI_Phi2_min.y;


		vector<ImageCoord> Phi_1_RegionCts;
		vector<ImageCoord> Phi_2_RegionCts;
		ImageCoord CPt;
		double Rho = 6.0;
		int idx;
		int idx2;

		//======= Coupled Level Set function 設定 : Phi 1 =======

		pDoc->Coupled_ROI_Phi_1.width = (pDoc->ROImax.x - pDoc->ROImin.x)+1;
		pDoc->Coupled_ROI_Phi_1.height = (pDoc->ROImax.y - pDoc->ROImin.y)+1;

		if(pDoc->Coupled_ROI_Phi_1.data != NULL)
		{delete[] pDoc->Coupled_ROI_Phi_1.data;}
		pDoc->Coupled_ROI_Phi_1.data = new double[pDoc->Coupled_ROI_Phi_1.width*pDoc->Coupled_ROI_Phi_1.height];

			// 計算每個 Boundary 的中心點(為了將 LSM 函數初始化)
			n1 = (int)InitialBoundaryPhi_1.size();
			for (int i=0; i<n1; i++)
			{
				CPt.x = 0;
				CPt.y = 0;
				n2 = (int)InitialBoundaryPhi_1[i].size();
				for (int j=0; j<n2; j++)
				{
					P = InitialBoundaryPhi_1[i][j];
					CPt.x += P.x;
					CPt.y += P.y;
				}
				CPt.x = CPt.x/n2;
				CPt.y = CPt.y/n2;
				Phi_1_RegionCts.push_back(CPt);
			}

			// ROI Phi 1 初始化, 外部區域 & 物體邊界 
			n1 = pDoc->Coupled_ROI_Phi_1.width * pDoc->Coupled_ROI_Phi_1.height;
			for (int i=0; i<n1; i++)
			{pDoc->Coupled_ROI_Phi_1.data[i] = Rho;}  // Phi 的背景值=0

			n1 = (int)InitialBoundaryPhi_1.size();  // Phi1 的 邊界數目
			for (int i=0; i<n1; i++)
			{
				n2 = (int)InitialBoundaryPhi_1[i].size();
				for (int j=0; j<n2; j++)
				{
					P = InitialBoundaryPhi_1[i][j];

					P.x = P.x-pDoc->ROImin.x;
					P.y = P.y-pDoc->ROImin.y;

					idx = P.x+P.y*pDoc->Coupled_ROI_Phi_1.width;
					pDoc->Coupled_ROI_Phi_1.data[idx] = 0;        // 畫筆軌跡形成的邊界, Phi = 0
				}
			}
			
			n1 = (int)InitialBoundaryPhi_1.size();
			for (int i=0; i<n1; i++)
			{
				P = Phi_1_RegionCts[i];

				P.x = P.x - pDoc->ROImin.x;
				P.y = P.y - pDoc->ROImin.y;

				Test.DefineInnerRegionofPhi(P, pDoc->Coupled_ROI_Phi_1.width, pDoc->Coupled_ROI_Phi_1.height, pDoc->Coupled_ROI_Phi_1.data, Rho);
			}

		//======= Coupled Level Set function 設定 : Phi 2 =======

		pDoc->Coupled_ROI_Phi_2.width = (pDoc->ROImax.x - pDoc->ROImin.x)+1;
		pDoc->Coupled_ROI_Phi_2.height = (pDoc->ROImax.y - pDoc->ROImin.y)+1;

		if(pDoc->Coupled_ROI_Phi_2.data != NULL)
		{delete[] pDoc->Coupled_ROI_Phi_2.data;}
		pDoc->Coupled_ROI_Phi_2.data = new double[pDoc->Coupled_ROI_Phi_2.width*pDoc->Coupled_ROI_Phi_2.height];

			// 計算每個 Boundary 的中心點(為了將 LSM 函數初始化)
			n1 = (int)InitialBoundaryPhi_2.size();
			for (int i=0; i<n1; i++)
			{
				CPt.x = 0;
				CPt.y = 0;
				n2 = (int)InitialBoundaryPhi_2[i].size();
				for (int j=0; j<n2; j++)
				{
					P = InitialBoundaryPhi_2[i][j];
					CPt.x += P.x;
					CPt.y += P.y;
				}
				CPt.x = CPt.x/n2;
				CPt.y = CPt.y/n2;
				Phi_2_RegionCts.push_back(CPt);
			}

			// ROI Phi 1 初始化, 外部區域 & 物體邊界 
			n1 = pDoc->Coupled_ROI_Phi_2.width * pDoc->Coupled_ROI_Phi_2.height;
			for (int i=0; i<n1; i++)
			{pDoc->Coupled_ROI_Phi_2.data[i] = Rho;}  // Phi 的背景值=0

			n1 = (int)InitialBoundaryPhi_2.size();  // Phi1 的 邊界數目
			for (int i=0; i<n1; i++)
			{
				n2 = (int)InitialBoundaryPhi_2[i].size();
				for (int j=0; j<n2; j++)
				{
					P = InitialBoundaryPhi_2[i][j];
			
					P.x = P.x-pDoc->ROImin.x;
					P.y = P.y-pDoc->ROImin.y;

					idx = P.x+P.y*pDoc->Coupled_ROI_Phi_2.width;
					pDoc->Coupled_ROI_Phi_2.data[idx] = 0;        // 畫筆軌跡形成的邊界, Phi = 0
				}
			}

			n1 = (int)InitialBoundaryPhi_2.size();
			for (int i=0; i<n1; i++)
			{
				P = Phi_2_RegionCts[i];

				P.x = P.x - pDoc->ROImin.x;
				P.y = P.y - pDoc->ROImin.y;

				Test.DefineInnerRegionofPhi(P, pDoc->Coupled_ROI_Phi_2.width, pDoc->Coupled_ROI_Phi_2.height, pDoc->Coupled_ROI_Phi_2.data, Rho);
			}

		//================== 計算 Coupled ROI 影像, EdgeMap =======================
		pDoc->ROIimage.width = (pDoc->ROImax.x - pDoc->ROImin.x)+1;
		pDoc->ROIimage.height = (pDoc->ROImax.y - pDoc->ROImin.y)+1;

		CPoint WinMax = pDoc->ROImax;
		CPoint WinMin = pDoc->ROImin;

		int w = pDoc->ROIimage.width;
		int h = pDoc->ROIimage.height;

		if( pDoc->ROIimage.data != NULL )
		{delete[] pDoc->ROIimage.data;}
		pDoc->ROIimage.data = new unsigned short[w*h];
		pDoc->ResetCurrentROI(pDoc->CurrentImage, &(pDoc->ROIimage), WinMax, WinMin, pDoc->Dim[0], pDoc->Dim[1]);

		double* ROIgrad = new double[w*h];  // 暫存用的 ROI 影像梯度
		ImageGradientMagnitude(pDoc->ROIimage.data, ROIgrad, w, h);

		if(pDoc->ROI_EdgeMap != NULL)
		{delete[] pDoc->ROI_EdgeMap;}
		pDoc->ROI_EdgeMap = new double[w*h];

		EdgeIndicator(ROIgrad, pDoc->ROI_EdgeMap, w, h);

		////================================ 視覺測試-1(測試成功) =========================================
		//n1 = (int)InitialBoundaryPhi_1.size();
		//for (int i=0; i<n1; i++)
		//{	
		//	n2 = (int)InitialBoundaryPhi_1[i].size();
		//	for (int j=0; j<n2; j++)
		//	{
		//		P = InitialBoundaryPhi_1[i][j];
		//		pDoc->CurrentImage[P.x+P.y*pDoc->Dim[0]] = 255;
		//	}
		//}
		//n1 = (int)InitialBoundaryPhi_2.size();
		//for (int i=0; i<n1; i++)
		//{	
		//	n2 = (int)InitialBoundaryPhi_2[i].size();
		//	for (int j=0; j<n2; j++)
		//	{
		//		P = InitialBoundaryPhi_2[i][j];
		//		pDoc->CurrentImage[P.x+P.y*pDoc->Dim[0]] = 127;
		//	}
		//}
		//glDeleteTextures(1, pDoc->CTtextures_Z);
		//pDoc->SetCT_slice_texture(pDoc->CTtextures_Z, pDoc->Dim[0], pDoc->Dim[1], pDoc->CurrentImage);
		////=============================================================================================

		//================================ 視覺測試-2 =========================================
		//n1 = pDoc->Coupled_ROI_Phi_2.width;
		//n2 = pDoc->Coupled_ROI_Phi_2.height;
		//for (int i=0; i<n1; i++)
		//{	
		//	for (int j=0; j<n2; j++)
		//	{
		//		//
		//		idx = i+j*n1;
		//		//idx2 = (i+pDoc->Coupled_ROImin.x) + (j+pDoc->Coupled_ROImin.y)*pDoc->Dim[0];
		//		idx2 = (i+pDoc->ROImin.x) + (j+pDoc->ROImin.y)*pDoc->Dim[0];

		//		if (pDoc->Coupled_ROI_Phi_2.data[idx] == 0)
		//			pDoc->CurrentImage[idx2] = 255;

		//		else if(pDoc->Coupled_ROI_Phi_2.data[idx] > 0)
		//			pDoc->CurrentImage[idx2] = 127;

		//		else if(pDoc->Coupled_ROI_Phi_2.data[idx] < 0)
		//			pDoc->CurrentImage[idx2] = 0;

		//		else{}
		//		//
		//	}
		//}

		glDeleteTextures(1, pDoc->CTtextures_Z);
		pDoc->SetCT_slice_texture(pDoc->CTtextures_Z, pDoc->Dim[0], pDoc->Dim[1], pDoc->CurrentImage);
		//=============================================================================================

		Invalidate(1);
	}

	else
	{
		str.Format(_T(" No Initial boundary data! Phi1 or Phi2 "));
		AfxMessageBox(str);
	}
}

void COpenGLView::OnSnakeCoupledlevelset()
{
	CString str;
	COpenGLDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	if( (pDoc->Coupled_ROI_Phi_1.data != NULL) && (pDoc->Coupled_ROI_Phi_2.data != NULL) )
	{
		double* Phi1;
		double* Phi2;
		double* CoupledROI_EdgeMap;
		unsigned short* Image;
		int w,h;

		Phi1 = pDoc->Coupled_ROI_Phi_1.data;
		Phi2 = pDoc->Coupled_ROI_Phi_2.data;
		CoupledROI_EdgeMap = pDoc->ROI_EdgeMap;
		Image = pDoc->ROIimage.data;
		w = pDoc->ROIimage.width;
		h = pDoc->ROIimage.height;

		if( N_C_1_B_Hist && N_C_1_O_Hist && N_C_2_B_Hist && N_C_2_O_Hist ) // Coupled Level Set Method 
		{
			for (int i=0; i<10; i++)
			{
				CoupledLevelSetMethod_Iprior(0.04, 5.0, 0.5, 0.1, 0.5, 5.0, Phi1, Phi2, pDoc->ROI_EdgeMap, w, h, N_C_1_O_Hist, N_C_1_B_Hist, 256, Image);
			}
		}

		else // Single Level Set Method, No intensity prior
		{
			for (int i=0; i<30; i++)
			{
				LevelSetMethod_CenDiffer(0.04, 5.0, 3.0, 5.0, Phi1, CoupledROI_EdgeMap, w, h, 0);
				LevelSetMethod_CenDiffer(0.04, 5.0, 3.0, 5.0, Phi2, CoupledROI_EdgeMap, w, h, 0);
			}
		}

		pDoc->ResetCurrentImage(pDoc->PixelData_Z, pDoc->CurrentImage, pDoc->CurrentIidx, pDoc->Dim[0], pDoc->Dim[1]);
		Coupled_Contour1.Elements.clear();
		Coupled_Contour2.Elements.clear();

		// 計算 ROI Phi1 & Phi2 的 pixel contour

		Test.CalZeroLevelInnerContour_Random(Phi1, pDoc->ROIimage.width, pDoc->ROIimage.height, &Coupled_Contour1);
		Test.CalZeroLevelInnerContour_Random(Phi2, pDoc->ROIimage.width, pDoc->ROIimage.height, &Coupled_Contour2);

		ImageCoord P;
		int n;
		ImageCoord* copied;

		n= (int)Coupled_Contour1.Elements.size();
		copied = new ImageCoord[n];
		for (int i=0; i<n; i++)
		{
			P = Coupled_Contour1.Elements[i];
			P.x += pDoc->ROImin.x;
			P.y += pDoc->ROImin.y;
			copied[i] = P;
			pDoc->CurrentImage[P.x+P.y*pDoc->Dim[0]] = 255;
		}

		Coupled_Contour1.Elements.clear();
		for (int i=0; i<n; i++){
			Coupled_Contour1.Elements.push_back(copied[i]);
		}
		delete[] copied;


		n= (int)Coupled_Contour2.Elements.size();
		copied = new ImageCoord[n];
		for (int i=0; i<n; i++)
		{
			P = Coupled_Contour2.Elements[i];
			P.x += pDoc->ROImin.x;
			P.y += pDoc->ROImin.y;
			copied[i] = P;
			pDoc->CurrentImage[P.x+P.y*pDoc->Dim[0]] = 0;
		}

		Coupled_Contour2.Elements.clear();
		for (int i=0; i<n; i++){
			Coupled_Contour2.Elements.push_back(copied[i]);
		}
		delete[] copied;

		pDoc->SetCT_slice_texture(pDoc->CTtextures_Z, pDoc->Dim[0], pDoc->Dim[1], pDoc->CurrentImage);

		Invalidate(1);
	}

	else
	{
		str.Format(_T(" No Coupled Level Set Function! Phi1 or Phi2 "));
		AfxMessageBox(str);
	}
}

void COpenGLView::OnSnakeCoupledcontour()
{
	COpenGLDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	CString str;

	if( (int)Coupled_Contour1.Elements.size()>0 && (int)Coupled_Contour1.Elements.size()>0 )
	{
		// 重新載入 CT slice image
		pDoc->ResetCurrentImage(pDoc->PixelData_Z, pDoc->CurrentImage, pDoc->CurrentIidx, pDoc->Dim[0], pDoc->Dim[1]);
		glDeleteTextures(1, pDoc->CTtextures_Z);
		pDoc->SetCT_slice_texture(pDoc->CTtextures_Z, pDoc->Dim[0], pDoc->Dim[1], pDoc->CurrentImage);


		// 貼圖座標, 需參考
		LU.x = pDoc->MapCoordLU[0];
		LU.y = pDoc->MapCoordLU[1];
		LU.z = pDoc->MapCoordLU[2];

		RU.x = pDoc->MapCoordRU[0];
		RU.y = pDoc->MapCoordRU[1];
		RU.z = pDoc->MapCoordRU[2];

		RL.x = pDoc->MapCoordRL[0];
		RL.y = pDoc->MapCoordRL[1];
		RL.z = pDoc->MapCoordRL[2];

		LL.x = pDoc->MapCoordLL[0];
		LL.y = pDoc->MapCoordLL[1];
		LL.z = pDoc->MapCoordLL[2];

		int w = pDoc->ROIimage.width;
		int h = pDoc->ROIimage.height;
		int idx, idx2;
		double Rho = 6.0;


		///////////////////////////////////// Interpolating contour of Phi1 ////////////////////////////////////

		// 測試 Zero level curve 的內插效果(將 ROI 的 Phi 轉換到全域的 Phi)
		double* Global_Coupled_Phi1 = new double[pDoc->Dim[0]*pDoc->Dim[1]];
		double* Global_Coupled_Phi2 = new double[pDoc->Dim[0]*pDoc->Dim[1]];
		int n;

		if(pDoc->GlobalPhi != NULL)
			delete[] pDoc->GlobalPhi;

		pDoc->GlobalPhi = new double[pDoc->Dim[0]*pDoc->Dim[1]];
		n = pDoc->Dim[0]*pDoc->Dim[1];
		for (int i=0; i<n; i++)
		{
			pDoc->GlobalPhi[i] = 6.0;
			Global_Coupled_Phi1[i] = 6.0;
		}

		for (int i=0; i<w; i++)
		{
			for (int j=0; j<h; j++)
			{
				idx = (i+pDoc->ROImin.x) + (j+pDoc->ROImin.y)*pDoc->Dim[0];
				idx2 = i+j*w;

				pDoc->GlobalPhi[idx] = pDoc->Coupled_ROI_Phi_1.data[idx2];
				Global_Coupled_Phi1[idx] = pDoc->Coupled_ROI_Phi_1.data[idx2];
			}
		}

		Coupled_ZeroCurve_1.clear();
		Coupled_ZeroCurve3d_1.clear();

		n = Test.InterpolateFloatingContour(pDoc->GlobalPhi, pDoc->Dim[0], pDoc->Dim[1], &Coupled_ZeroCurve_1);

		CalZeroLevelPt3d(&Coupled_ZeroCurve_1, &Coupled_ZeroCurve3d_1, RU, LU, RL, LL, pDoc->Dim[0], pDoc->Dim[1]);

		// 修正 3D 座標轉換的誤差
		n = (int)Coupled_ZeroCurve3d_1.size();
		Vertex* Modifie = new Vertex[n];
		for (int i=0; i<n; i++)
		{
			Modifie[i].x = Coupled_ZeroCurve3d_1[i].x + pDoc->Spacement[0]/2.0;
			Modifie[i].y = Coupled_ZeroCurve3d_1[i].y + pDoc->Spacement[1]/2.0;
			Modifie[i].z = Coupled_ZeroCurve3d_1[i].z;
		}
		
		Coupled_ZeroCurve3d_1.clear();
		for (int i=0; i<n; i++)
		{
			Coupled_ZeroCurve3d_1.push_back(Modifie[i]);
		}
		delete[] Modifie;

		///////////////////////////////////// Interpolating contour of Phi2 ////////////////////////////////////

		n = pDoc->Dim[0]*pDoc->Dim[1];
		for (int i=0; i<n; i++)
		{
			pDoc->GlobalPhi[i] = 6.0;
			Global_Coupled_Phi2[i] = 6.0;
		}

		for (int i=0; i<w; i++)
		{
			for (int j=0; j<h; j++)
			{
				idx = (i+pDoc->ROImin.x) + (j+pDoc->ROImin.y)*pDoc->Dim[0];
				idx2 = i+j*w;

				pDoc->GlobalPhi[idx] = pDoc->Coupled_ROI_Phi_2.data[idx2];
				Global_Coupled_Phi2[idx] = pDoc->Coupled_ROI_Phi_2.data[idx2];
			}
		}

		Coupled_ZeroCurve_2.clear();
		Coupled_ZeroCurve3d_2.clear();

		n = Test.InterpolateFloatingContour(pDoc->GlobalPhi, pDoc->Dim[0], pDoc->Dim[1], &Coupled_ZeroCurve_2);

		CalZeroLevelPt3d(&Coupled_ZeroCurve_2, &Coupled_ZeroCurve3d_2, RU, LU, RL, LL, pDoc->Dim[0], pDoc->Dim[1]);

		// 修正 3D 座標轉換的誤差
		n = (int)Coupled_ZeroCurve3d_2.size();
		Modifie = new Vertex[n];
		for (int i=0; i<n; i++)
		{
			Modifie[i].x = Coupled_ZeroCurve3d_2[i].x + pDoc->Spacement[0]/2.0;
			Modifie[i].y = Coupled_ZeroCurve3d_2[i].y + pDoc->Spacement[1]/2.0;
			Modifie[i].z = Coupled_ZeroCurve3d_2[i].z;
		}

		Coupled_ZeroCurve3d_2.clear();
		for (int i=0; i<n; i++)
		{
			Coupled_ZeroCurve3d_2.push_back(Modifie[i]);
		}

		delete[] Modifie;

		//================ 計算 Coupled LSM 的 Intensity Prior ===============

		if( N_C_1_B_Hist!=NULL )
		{delete[] N_C_1_B_Hist;}
		N_C_1_B_Hist = new double[256];

		if( N_C_1_O_Hist!=NULL )
		{delete[] N_C_1_O_Hist;}
		N_C_1_O_Hist = new double[256];

		if( N_C_2_B_Hist!=NULL )
		{delete[] N_C_2_B_Hist;}
		N_C_2_B_Hist = new double[256];

		if( N_C_2_O_Hist!=NULL )
		{delete[] N_C_2_O_Hist;}
		N_C_2_O_Hist = new double[256];

		int* C_1_Bhist = new int[256];
		int* C_1_Ohist = new int[256];
		int* C_2_Bhist = new int[256];
		int* C_2_Ohist = new int[256];
		
		vector<ImageCoord> Contour1, Contour2;
		unsigned short* Image = pDoc->ROIimage.data;
		double* Phi1 = pDoc->Coupled_ROI_Phi_1.data;
		double* Phi2 = pDoc->Coupled_ROI_Phi_2.data;
		w = pDoc->ROIimage.width;
		h = pDoc->ROIimage.height;


		Test.CalZeroLevelInnerContour_Random(Phi1, w, h, &Coupled_Contour1);
		Test.CalZeroLevelInnerContour_Random(Phi2, w, h, &Coupled_Contour2);

		n = (int)Coupled_Contour1.Elements.size();
		for (int i=0; i<n; i++)
		{Contour1.push_back(Coupled_Contour1.Elements[i]);}

		n = (int)Coupled_Contour2.Elements.size();
		for (int i=0; i<n; i++)
		{Contour2.push_back(Coupled_Contour2.Elements[i]);}

		Test.UpdateIntensityPrior_Coupled(Image, Phi1, Phi2, w, h, 3, &Contour1, C_1_Ohist, C_1_Bhist, &C_1_ObjArea, &C_1_BacArea );
		Test.UpdateIntensityPrior_Coupled(Image, Phi2, Phi1, w, h, 3, &Contour2, C_2_Ohist, C_2_Bhist, &C_2_ObjArea, &C_2_BacArea );

		//Test.HistogramNormalization(C_1_Ohist, C_1_ObjArea, 256, N_C_1_O_Hist);
		//Test.HistogramNormalization(C_1_Bhist, C_1_BacArea, 256, N_C_1_B_Hist);
		//Test.HistogramNormalization(C_2_Ohist, C_2_ObjArea, 256, N_C_2_O_Hist);
		//Test.HistogramNormalization(C_2_Bhist, C_2_BacArea, 256, N_C_2_B_Hist);

		////
		//if (C_1_BacArea>C_1_ObjArea)
		//	Test.HistogramPostProcess3(N_C_1_B_Hist, N_C_1_O_Hist, C_1_BacArea, 256);
		//else
		//	Test.HistogramPostProcess3(N_C_1_B_Hist, N_C_1_O_Hist, C_1_ObjArea, 256);
		////

		//Test.FlippedHistogram(N_C_1_O_Hist, 256);


		////
		//if (C_2_BacArea>C_2_ObjArea)
		//	Test.HistogramPostProcess3(N_C_2_B_Hist, N_C_2_O_Hist, C_2_BacArea, 256);
		//else
		//	Test.HistogramPostProcess3(N_C_2_B_Hist, N_C_2_O_Hist, C_2_ObjArea, 256);
		////

		//Test.FlippedHistogram(N_C_2_O_Hist, 256);
		//============================================================================

		//======================= 重新計算 ROI 影像參數 ==============================

		CPoint Phi1_max, Phi1_min, Phi2_max, Phi2_min;
		pDoc->CalROIpos(&Contour1, 10, &Phi1_max, &Phi1_min);
		pDoc->CalROIpos(&Contour2, 10, &Phi2_max, &Phi2_min);

		if(Phi2_max.x>Phi1_max.x)
			pDoc->ROImax.x = Phi2_max.x;
		else
			pDoc->ROImax.x = Phi1_max.x;

		if(Phi2_max.y>Phi1_max.y)
			pDoc->ROImax.y = Phi2_max.y;
		else
			pDoc->ROImax.y = Phi1_max.y;

		if(Phi2_min.x<Phi1_min.x)
			pDoc->ROImin.x = Phi2_min.x;
		else
			pDoc->ROImax.x = Phi1_min.x;

		if(Phi2_min.y<Phi1_min.y)
			pDoc->ROImin.y = Phi2_min.y;
		else
			pDoc->ROImin.y = Phi1_min.y;

		pDoc->ROIimage.width = (pDoc->ROImax.x-pDoc->ROImin.x)+1;
		pDoc->ROIimage.height = (pDoc->ROImax.y-pDoc->ROImin.y)+1;

		if(pDoc->ROIimage.data != NULL)
		{delete[] pDoc->ROIimage.data;}

		pDoc->ROIimage.data = new unsigned short[pDoc->ROIimage.width*pDoc->ROIimage.height];

		//=== 重新計算 ROI Phi

		if(pDoc->Coupled_ROI_Phi_1.data != NULL)
		{delete[] pDoc->Coupled_ROI_Phi_1.data;}
		pDoc->Coupled_ROI_Phi_1.data = new double[pDoc->ROIimage.width*pDoc->ROIimage.height];

		if(pDoc->Coupled_ROI_Phi_2.data != NULL)
		{delete[] pDoc->Coupled_ROI_Phi_2.data;}
		pDoc->Coupled_ROI_Phi_2.data = new double[pDoc->ROIimage.width*pDoc->ROIimage.height];


		pDoc->GlobalPhitoROIPhi(Global_Coupled_Phi1, pDoc->Coupled_ROI_Phi_1.data, pDoc->Dim[0], pDoc->Dim[1], pDoc->ROImax, pDoc->ROImin);
		pDoc->GlobalPhitoROIPhi(Global_Coupled_Phi2, pDoc->Coupled_ROI_Phi_2.data, pDoc->Dim[0], pDoc->Dim[1], pDoc->ROImax, pDoc->ROImin);


		Invalidate(1);
	}

	else
	{
		str.Format(_T("No Coupled Contours data !"));
		AfxMessageBox(str);
	}
}

void COpenGLView::OnInfoChangecoe()
{
	Branching = !Branching;
}

void COpenGLView::OnInfoShowinterpolatingcontour()
{
	IsShow_contour = !IsShow_contour;
}

void COpenGLView::OnHistogramVolume()
{
	// 計算整個 CT volume 之 histogram

	COpenGLDoc* pDoc = GetDocument();

	int* V_Hist = new int[256];
	double* Hist = new double[256];
	for (int i=0; i<256; i++)
	{
		V_Hist[i] = 0;
	}

	int n = pDoc->Dim[0]*pDoc->Dim[1]*pDoc->Dim[2];

	for (int i=0; i<n; i++)
	{
		V_Hist[pDoc->PixelData_Z[i]] += 1;
	}
	V_Hist[0] = 0; // 因為太大了...

	for (int i=0; i<256; i++)
	{
		Hist[i] = (double)V_Hist[i]/n;
	}

	fstream file;
	file.open("../Volume Hist.txt", ios::out);
	for (int i=0; i<256; i++)
	{
		file<< i << " ";
		//file<< V_Hist[i];
		file<< Hist[i];
		file<<endl;
	}
	file.close();

	delete[] V_Hist;
	delete[] Hist;
}
