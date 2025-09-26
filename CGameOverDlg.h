#pragma once
#include "afxdialogex.h"


// CGameOverDlg 对话框

class CGameOverDlg : public CDialog
{
	DECLARE_DYNAMIC(CGameOverDlg)

public:
	CGameOverDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CGameOverDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CGameOverDlg };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
private:
	CStatic m_GameOverText;
	CString m_MessageShow;
	CFont m_MessageFont;
	bool m_bIsInit;
public:
	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
	void SetMessage(CString msg);
};
