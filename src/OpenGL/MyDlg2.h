#pragma once
#include "MainFrm.h"
#include "OpenGLView.h"


// MyDlg2 對話方塊

class MyDlg2 : public CDialog
{
	DECLARE_DYNAMIC(MyDlg2)

public:
	MyDlg2(CWnd* pParent = NULL);   // 標準建構函式
	virtual ~MyDlg2();

// 對話方塊資料
	enum { IDD = IDD_DIALOG2 };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支援

	DECLARE_MESSAGE_MAP()
public:
	UINT Threshold;
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
};
