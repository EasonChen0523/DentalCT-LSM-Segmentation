#pragma once
#include "MainFrm.h"
#include "OpenGLView.h"


// ThresholdDlg 對話方塊

class ThresholdDlg : public CDialog
{
	DECLARE_DYNAMIC(ThresholdDlg)

public:
	ThresholdDlg(CWnd* pParent = NULL);   // 標準建構函式
	virtual ~ThresholdDlg();

// 對話方塊資料
	enum { IDD = IDD_DIALOG1 };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支援

	DECLARE_MESSAGE_MAP()
public:
	// 影像處理的門檻值
	int threshold;
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
};
