// OpenGLDoc.cpp : COpenGLDoc 類別的實作
//

#include "stdafx.h"
#include "OpenGL.h"

#include "OpenGLDoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// COpenGLDoc

IMPLEMENT_DYNCREATE(COpenGLDoc, CDocument)

BEGIN_MESSAGE_MAP(COpenGLDoc, CDocument)
	ON_COMMAND(ID_32885, &COpenGLDoc::OnReadDicom)
	ON_COMMAND(ID_SNAKE_AUTOLSM, &COpenGLDoc::OnSnakeAutolsm)
	ON_UPDATE_COMMAND_UI(ID_SNAKE_AUTOLSM, &COpenGLDoc::OnUpdateSnakeAutolsm)
	ON_COMMAND(ID_HISTOGRAM_2DGLOBAL, &COpenGLDoc::OnHistogram2dglobal)
END_MESSAGE_MAP()


// COpenGLDoc 建構/解構

COpenGLDoc::COpenGLDoc()
{
	DICOMReader = NULL;
	ImageData = NULL;

	PixelData_Z = NULL;

	Dim[0] = 0;
	Dim[1] = 0;
	Dim[2] = 0;

	CurrentImage = NULL;
	CTtextures_Z = NULL;

	CurrentIidx = 0;
	ShowDICOM = FALSE;
	IsROI = FALSE;
	ROIimage.data = NULL;
	ROIimage.status = FALSE;
	ROI_Phi = NULL;
	ROI_EdgeMap = NULL;

	AutoLSM = FALSE;
	GlobalPhi = NULL;

	HistBandwidth = 3;

	ROI_ShapePrior = NULL;

	Coupled_ROI_Phi_1.data = NULL;
	Coupled_ROI_Phi_1.width = Coupled_ROI_Phi_1.height = 0;
	Coupled_ROI_Phi_1.status = FALSE;

	Coupled_ROI_Phi_2.data = NULL;
	Coupled_ROI_Phi_2.width = Coupled_ROI_Phi_2.height = 0;
	Coupled_ROI_Phi_2.status = FALSE;
}

COpenGLDoc::~COpenGLDoc()
{
	if(PixelData_Z != NULL)    // 釋放像素資料記憶體 
	{
		delete[] PixelData_Z;
	}	

	if(CurrentImage != NULL)
		delete[] CurrentImage;

	if(CTtextures_Z != NULL)
		delete[] CTtextures_Z;

	if (ROIimage.data != NULL)
		delete[] ROIimage.data;

	if(ROI_Phi != NULL)
		delete[] ROI_Phi;

	if(ROI_EdgeMap != NULL)
		delete[] ROI_EdgeMap;

	if(GlobalPhi != NULL)
		delete[] GlobalPhi;

	if(ROI_ShapePrior != NULL)
		delete[] ROI_ShapePrior;

	if(Coupled_ROI_Phi_1.data != NULL)
		delete[] Coupled_ROI_Phi_1.data;

	if(Coupled_ROI_Phi_2.data != NULL)
		delete[] Coupled_ROI_Phi_2.data;
}

BOOL COpenGLDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: 在此加入重新初始化程式碼
	// (SDI 文件會重用此文件)

	return TRUE;
}




// COpenGLDoc 序列化

void COpenGLDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: 在此加入儲存程式碼
	}
	else
	{
		// TODO: 在此加入載入程式碼
	}
}


// COpenGLDoc 診斷

#ifdef _DEBUG
void COpenGLDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void COpenGLDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG


// COpenGLDoc 命令

void COpenGLDoc::OnReadDicom() // 用 VTK 讀入 DICOM Images
{
	CString str;
	CString DicomFilter("DCM (*.DCM)|*.DCM||");
	CFileDialog Open (TRUE,NULL,NULL,OFN_HIDEREADONLY, DicomFilter, NULL);

	if (Open.DoModal() == IDOK)
	{
		CString PathName = Open.GetPathName();
		CString FileName = Open.GetFileName();
		CString folderPath = PathName.Trim(FileName);//Open.GetFolderPath();

		//COpenGLDoc* pDC = GetDocument();
		//pDC->OpenDicomFile(folderPath);

		ReadDICOM(folderPath);
		SetCT_slice_texture(CTtextures_Z, Dim[0], Dim[1], CurrentImage);
		GlobalPhi = new double[Dim[0]*Dim[1]];
		ShowDICOM = TRUE;

		////============= 定義貼圖座標, 以(0,0,0)為中央 ==============
		// 貼圖座標左上角
		MapCoordLU[0] = -1*Length[0]/2.0;
		MapCoordLU[1] = Length[1]/2.0;
		MapCoordLU[2] = 0.0;

		// 貼圖座標左下角
		MapCoordLL[0] = -1*Length[0]/2.0;
		MapCoordLL[1] = -1*Length[1]/2.0;
		MapCoordLL[2] = 0.0;

		// 貼圖座標右上角
		MapCoordRU[0] = Length[0]/2.0;
		MapCoordRU[1] = Length[1]/2.0;
		MapCoordRU[2] = 0.0;

		// 貼圖座標右下角
		MapCoordRL[0] = Length[0]/2.0;
		MapCoordRL[1] = -1*Length[1]/2.0;
		MapCoordRL[2] = 0.0;

		//str.Format(_T("LU(%f, %f, %f)"), MapCoordLU[0], MapCoordLU[1], MapCoordLU[2]);
		//AfxMessageBox(str);
		//str.Format(_T("LL(%f, %f, %f)"), MapCoordLL[0], MapCoordLL[1], MapCoordLL[2]);
		//AfxMessageBox(str);
		//str.Format(_T("RU(%f, %f, %f)"), MapCoordRU[0], MapCoordRU[1], MapCoordRU[2]);
		//AfxMessageBox(str);
		//str.Format(_T("RL(%f, %f, %f)"), MapCoordRL[0], MapCoordRL[1], MapCoordRL[2]);
		//AfxMessageBox(str);
	}
}

void COpenGLDoc::ReadDICOM(CString folderpath)
{
	CString str;

	if (DICOMReader != NULL)
	{
		DICOMReader->Delete();
	}

	DICOMReader = vtkDICOMImageReader::New();

	//string str;
	int l = folderpath.GetLength();
	//wchar_t* path;
	char* path;
	char* temp_path = new char[l+1];
	path = folderpath.GetBuffer();

	// 逐字元轉存
	for (int i=0; i<l; i++)
	{
		temp_path[i] = path[i]; 
	}
	temp_path[l] = '\0'; //加上字串結尾字元'\0'，否則會超過預期長度

	DICOMReader->SetDirectoryName(temp_path);
	DICOMReader->GlobalWarningDisplayOff();
	DICOMReader->UpdateWholeExtent();

	Spacement = DICOMReader->GetPixelSpacing();   // 取得 CT x,y,z 的取樣間距
	
	ImageData = DICOMReader->GetOutput(); // 轉存 CT影像 的像素資料
	ImageData->SetSpacing(Spacement);
	ImageData->Update();
	ImageData->GetScalarRange(Range);     // 取得 CT影像 的灰階值分佈範圍
	ImageData->GetDimensions(Dim);        // 取得 CT影像 的 X, Y, Z軸向維度

	if(CTtextures_Z != NULL)  //預設是只配置一單位
	{delete CTtextures_Z;}  
	if (PixelData_Z != NULL)
	{delete[] PixelData_Z;}
	if(CurrentImage != NULL)
	{delete[] CurrentImage;}

	CTtextures_Z = new GLuint;
	PixelData_Z = new unsigned char[Dim[0]*Dim[1]*Dim[2]];  // 配置z軸方向切層的記憶體
	CurrentImage = new unsigned short[Dim[0]*Dim[1]];       // 單一切層影像

	str.Format(_T("DICOM size = %d*%d*%d"), Dim[0], Dim[1], Dim[2]);
	AfxMessageBox(str);

	str.Format(_T("Sampling = %f ,%f ,%f"), Spacement[0], Spacement[1], Spacement[2]);
	AfxMessageBox(str);

	str.Format(_T("Scalar Range = %f, %f"), Range[0], Range[1]);
	AfxMessageBox(str);

	//===================== 改善讀檔速度 =========================(稍微快一些)
	int idx, idx2;
	short* TempImage = (short*)ImageData->GetScalarPointer(0,0,0);
	int x;

	for(int k=0; k<Dim[2]; k++)
	{
		for(int j=0; j<Dim[1]; j++)
		{
			for(int i=0; i<Dim[0]; i++)
			{
				idx = i+(j*Dim[0])+(k*Dim[0]*Dim[1]);

				//// Z 軸方向
				x = GetGrayValue(Range[0],Range[1], TempImage[idx]);
				PixelData_Z[idx] = x;
				//PixelData_Z[idx] = GetGrayValue(Range[0],Range[1], TempImage[idx]);
			}
		}
	}

	//// 去除 CT volume 中的背景
	//Ifilter.Thresholding(PixelData_Z, Dim[0], Dim[1], Dim[2], 60);

	for (int i=0; i<Dim[0]; i++) // Current Image , 預設為第一張切層影像
	{
		for (int j=0; j<Dim[1]; j++)
		{
			idx = i+j*Dim[0]+CurrentIidx*(Dim[0]*Dim[1]);
			idx2 = i+j*Dim[0];

			CurrentImage[idx2] = PixelData_Z[idx];

		}
	}

	Length[0] = Dim[0]*Spacement[0];
	Length[1] = Dim[1]*Spacement[1];
	Length[2] = Dim[2]*Spacement[2];

	XYratio = Dim[0]/Dim[1];
}

unsigned char COpenGLDoc::GetGrayValue(int u, int l, int g)
{
	int range = 255;
	int nomalized;
	nomalized=(range*(float)(g-u))/((float)(l-u));
	return nomalized;
}

void COpenGLDoc::SetCT_slice_texture(unsigned int* texture, int width, int height, unsigned short* data)
{
	glGenTextures(1, texture);	//Create one Texture

	// 使用標準的 Texture2D 參數
	glBindTexture(GL_TEXTURE_2D, *texture);
	glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
	glTexImage2D(GL_TEXTURE_2D, 0, 1, width,height, 0,  GL_LUMINANCE_ALPHA, GL_UNSIGNED_BYTE, data);
}

void COpenGLDoc::SetCT_slice_texture(unsigned int* texture, int width, int height, unsigned char* data)
{
	glGenTextures(1, texture);	//Create one Texture

	// 使用標準的 Texture2D 參數
	glBindTexture(GL_TEXTURE_2D, *texture);
	glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
	glTexImage2D(GL_TEXTURE_2D, 0, 1, width,height, 0,  GL_LUMINANCE, GL_UNSIGNED_BYTE, data);
}

void COpenGLDoc::CalROIpos(vector<ImageCoord>* PhiBoundary, int boader, CPoint* ROImax, CPoint* ROImin)
{
	int n = (int)PhiBoundary->size();
	ImageCoord P;
	int x_max, x_min, y_max, y_min;

	x_max = 0;
	x_min = Dim[0];
	y_max = 0;
	y_min = Dim[1];

	// 標示出手繪contour
	for (int i=0; i<n; i++)
	{
		P = (*PhiBoundary)[i];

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

	x_max += boader; 
	x_min -= boader;
	y_max += boader;
	y_min -= boader;

	ROImax->x = x_max;
	ROImax->y = y_max;

	ROImin->x = x_min;
	ROImin->y = y_min;
}

void COpenGLDoc::CalROIpos(vector<ImageCoord>* PhiBoundary, int boader, CPoint* ROImax, CPoint* ROImin, int Nregion)
{
	int n;
	ImageCoord P;
	int x_max, x_min, y_max, y_min;

	x_max = 0;
	x_min = Dim[0];
	y_max = 0;
	y_min = Dim[1];

	// 找出這些 Rectangles 的 Bounding 邊界(包含指定 boader)
	for (int i=0; i<Nregion; i++)
	{
		n = PhiBoundary[i].size();
		for (int j=0; j<n; j++)
		{
			P = PhiBoundary[i][j];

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
	}

	x_max += boader; 
	x_min -= boader;
	y_max += boader;
	y_min -= boader;

	ROImax->x = x_max;
	ROImax->y = y_max;

	ROImin->x = x_min;
	ROImin->y = y_min;
}

void COpenGLDoc::ResetCurrentImage(unsigned char* volumedata, unsigned short* Image, int Idx, int sizeX, int sizeY)
{
	for (int i=0; i<sizeX; i++)
	{
		for (int j=0; j<sizeY; j++)
		{
			Image[i+j*sizeX] = volumedata[i+j*sizeX+Idx*(sizeX*sizeY)];
		}
	}
	
	glDeleteTextures(1, CTtextures_Z);
	SetCT_slice_texture(CTtextures_Z, sizeX, sizeY, Image);
}

void COpenGLDoc::ResetCurrentROI(unsigned short* Image, GrayScale* ROI, CPoint ROImax, CPoint ROImin, int CTsizeX, int CTsizeY)
{
	int w = ROI->width;
	int h = ROI->height;

	int x_min, y_min;

	x_min = ROImin.x;
	y_min = ROImin.y;

	ROI->width = (ROImax.x-x_min)+1;
	ROI->height = (ROImax.y-y_min)+1;

	if(ROI->data != NULL)
		delete[] ROI->data;

	ROI->data = new unsigned short[ROI->width*ROI->height];
	ROI->status = TRUE;

	for (int i=0; i<w; i++)
	{
		for (int j=0; j<h; j++)
		{
			ROI->data[i+j*w] = Image[(i+x_min)+(j+y_min)*CTsizeX];
		}
	}
}

void COpenGLDoc::GlobalPhitoROIPhi(double* Gphi, double* ROIphi, int dimX, int dimY, CPoint ROImax, CPoint ROImin )
{
	int idx1, idx2;
	int w,h;

	w = (ROImax.x-ROImin.x)+1;
	h = (ROImax.y-ROImin.y)+1;

	for (int i=0; i<w; i++)
	{
		for (int j=0; j<h; j++)
		{
			idx1 = i+j*w;
			idx2 = (i+ROImin.x)+(j+ROImin.y)*dimX;

			ROIphi[idx1] = Gphi[idx2];
		}
	}

}

int COpenGLDoc::CalPhiInnerArea(double* ROIphi, int ROIsizeX, int ROIsizeY)
{
	int Area = 0;
	int n = ROIsizeX*ROIsizeY;

	for (int i=0; i<n; i++)
	{
		if( ROIphi[i]<0.0 )
			Area++;
	}

	return Area;
}

void COpenGLDoc::OnSnakeAutolsm()
{
	AutoLSM = !AutoLSM;
}

void COpenGLDoc::OnUpdateSnakeAutolsm(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(AutoLSM);
}

void COpenGLDoc::OnHistogram2dglobal()
{
	if(CurrentImage != NULL)
	{
		int* Hist = new int[Dim[0]*Dim[1]];
		Ifilter.ImageHistogram(CurrentImage, Dim[0], Dim[1], Hist, 256);

		fstream file;
		file.open("../2Dglobal Hist.txt", ios::out);
		for (int i=1; i<256; i++)
		{
			file<< i << " ";
			file<< Hist[i];
			file<<endl;
		}
		file.close();

		delete[] Hist;
	}

	else
	{
		CString str;
		str.Format(_T("No CT DICOM data!!"));
		AfxMessageBox(str);
	}
}
