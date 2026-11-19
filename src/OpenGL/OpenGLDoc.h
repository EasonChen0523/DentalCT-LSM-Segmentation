// OpenGLDoc.h : COpenGLDoc 類別的介面
//


#pragma once

#include "vtkDICOMImageReader.h"
#include "vtkImageData.h"
#include "imagefilter.h"


class COpenGLDoc : public CDocument
{
protected: // 僅從序列化建立
	COpenGLDoc();
	DECLARE_DYNCREATE(COpenGLDoc)

// 屬性
public:
	// 2011 05 19 Read Dicoms

	vtkDICOMImageReader* DICOMReader; // 儲存 Dicom file 的物件
	vtkImageData *ImageData;          // 儲存 Dicom image data 的物件
	int Dim[3];                       // Image 的維度資訊
	double Range[2];
	double* Spacement;               // CT 的x,y,z 軸取樣間距
	double Length[3];
	double XYratio;

	unsigned char* PixelData_Z;      // 儲存 Dicom file 的像素灰階值, Z軸方向
	unsigned short* CurrentImage;    // 當前的切層影像 data
	unsigned int CurrentIidx;        // 切換影像切層的 Index
	GLuint* CTtextures_Z;      // 材質Handle
	bool ShowDICOM;            // 防呆機制, 避免畫出空白
	double MapCoordLU[3];  // 左上角
	double MapCoordRU[3];  // 右上角
	double MapCoordRL[3];  // 右下角
	double MapCoordLL[3];  // 左下角

	CPoint P1, P2;
	bool IsROI;
	GrayScale ROIimage;       // 存ROI影像
	CPoint ROImax, ROImin;    // ROI 區域的座標
	double* ROI_Phi;          // ROI 內的 Level Set 函數
	double* ROI_EdgeMap;      // ROI 內每個像素的 g 函數值
	double* ROI_ShapePrior;   // ROI 內的 Shape prior, 亦是前一層的最終 Level set function
	vector<ImageCoord> ZeroSets;

	bool AutoLSM;         // 無用...
	ImageFilter Ifilter;
	int HistBandwidth;
	double* GlobalPhi;    // 整張 CT slice 的 Phi

	// Coupled Level Set Function
	FloatingImage Coupled_ROI_Phi_1;   // Coupled level set method 的 phi1
	FloatingImage Coupled_ROI_Phi_2;   // Coupled level set method 的 phi2
	CPoint Coupled_ROImax, Coupled_ROImin;    // Coupled ROI 區域的座標

	double* Phi_1_Bhist;  // Phi 1 的 Background Histogram
	double* Phi_1_Ohist;  // Phi 1 的 Object Histogram
	double* Phi_2_Bhist;  // Phi 2 的 Background Histogram
	double* Phi_2_Ohist;  // Phi 2 的 Object Histogram
	
public:
	void ReadDICOM(CString folderpath);
	unsigned char GetGrayValue(int u, int l, int g);
	void SetCT_slice_texture(unsigned int* texture, int width, int height, unsigned short* data);
	void SetCT_slice_texture(unsigned int* texture, int width, int height, unsigned char* data);
	void CalROIpos(vector<ImageCoord>* PhiBoundary, int boader, CPoint* ROImax, CPoint* ROImin);
	void CalROIpos(vector<ImageCoord>* PhiBoundary, int boader, CPoint* ROImax, CPoint* ROImin, int Nregion);
	void ResetCurrentImage(unsigned char* volumedata, unsigned short* Image, int Idx, int sizeX, int sizeY);
	void ResetCurrentROI(unsigned short* Image, GrayScale* ROI, CPoint ROImax, CPoint ROImin, int CTsizeX, int CTsizeY);
	void GlobalPhitoROIPhi(double* Gphi, double* ROIphi, int dimX, int dimY, CPoint ROImax, CPoint ROImin );
	int CalPhiInnerArea(double* ROIphi, int ROIsizeX, int ROIsizeY);

// 作業
public:

// 覆寫
public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);

// 程式碼實作
public:
	virtual ~COpenGLDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 產生的訊息對應函式
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnReadDicom();
	afx_msg void OnSnakeAutolsm();
	afx_msg void OnUpdateSnakeAutolsm(CCmdUI *pCmdUI);
	afx_msg void OnHistogram2dglobal();
};


