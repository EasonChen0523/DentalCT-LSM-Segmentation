// ThresholdDlg.cpp : 實作檔
//

#include "stdafx.h"
#include "OpenGL.h"
#include "ThresholdDlg.h"


// ThresholdDlg 對話方塊

IMPLEMENT_DYNAMIC(ThresholdDlg, CDialog)

ThresholdDlg::ThresholdDlg(CWnd* pParent /*=NULL*/)
	: CDialog(ThresholdDlg::IDD, pParent)
	, threshold(0)
{
	threshold = 70;

	CMainFrame* Frame = (CMainFrame*)AfxGetMainWnd();
	COpenGLView* View = (COpenGLView*)Frame->GetActiveView();

	View->Threshold = threshold;
}

ThresholdDlg::~ThresholdDlg()
{
}

void ThresholdDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT1, threshold);
	DDV_MinMaxInt(pDX, threshold, 0, 255);
}


BEGIN_MESSAGE_MAP(ThresholdDlg, CDialog)
	ON_BN_CLICKED(IDOK, &ThresholdDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &ThresholdDlg::OnBnClickedCancel)
END_MESSAGE_MAP()


// ThresholdDlg 訊息處理常式

void ThresholdDlg::OnBnClickedOk()
{
	// TODO: 在此加入控制項告知處理常式程式碼
	UpdateData(true);

	CMainFrame* Frame = (CMainFrame*)AfxGetMainWnd();
	COpenGLView* View = (COpenGLView*)Frame->GetActiveView();

	View->Threshold = threshold;

	OnOK();
}

void ThresholdDlg::OnBnClickedCancel()
{
	// TODO: 在此加入控制項告知處理常式程式碼
	OnCancel();
}
