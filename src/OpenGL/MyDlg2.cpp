// MyDlg2.cpp : 實作檔
//

#include "stdafx.h"
#include "OpenGL.h"
#include "MyDlg2.h"


// MyDlg2 對話方塊

IMPLEMENT_DYNAMIC(MyDlg2, CDialog)

MyDlg2::MyDlg2(CWnd* pParent /*=NULL*/)
	: CDialog(MyDlg2::IDD, pParent)
	, Threshold(0)
{
	//threshold = 70;
	Threshold = 70;

	CMainFrame* Frame = (CMainFrame*)AfxGetMainWnd();
	COpenGLView* View = (COpenGLView*)Frame->GetActiveView();

	
}

MyDlg2::~MyDlg2()
{
}

void MyDlg2::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT1, Threshold);
	DDV_MinMaxUInt(pDX, Threshold, 0, 255);
}


BEGIN_MESSAGE_MAP(MyDlg2, CDialog)
	ON_BN_CLICKED(IDOK, &MyDlg2::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &MyDlg2::OnBnClickedCancel)
END_MESSAGE_MAP()


// MyDlg2 訊息處理常式

void MyDlg2::OnBnClickedOk()
{
	// TODO: 在此加入控制項告知處理常式程式碼

	UpdateData(true);
	CMainFrame* Frame = (CMainFrame*)AfxGetMainWnd();
	COpenGLView* View = (COpenGLView*)Frame->GetActiveView();

	//View->Threshold = threshold;
	View->GrowThresholds.push_back(Threshold);

	OnOK();
}

void MyDlg2::OnBnClickedCancel()
{
	// TODO: 在此加入控制項告知處理常式程式碼
	OnCancel();
}
