#pragma once
#include "afxdialogex.h"
#pragma warning(disable:4995)
#include <afxdao.h>


// CCreateAccountDlg 对话框

class CCreateAccountDlg : public CDialog
{
	DECLARE_DYNAMIC(CCreateAccountDlg)

public:
	CCreateAccountDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CCreateAccountDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CCreateAccountDlg };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
private:
	CStatic m_CreateAccountText;
	CStatic m_AccountText;
	CStatic m_NameText;
	CStatic m_GenderText;
	CStatic m_PassWordText;
	CStatic m_AgeText;
	
	CFont m_TitleFont;
	CFont m_ItemFont;

	bool m_bIsInit;

	CDaoDatabase* m_PlayerDB;
	CDaoRecordset* m_PlayersTb;
	int m_nItems;
public:
	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
private:
	CComboBox m_GenderCombo;
	CString m_AccountEditValue;
	CString m_NameEditValue;
	CString m_AgeEditValue;
	CString m_PasswordEditValue;
	CString m_GenderComboValue;
public:
	afx_msg void OnBnClickedSetButton();
	void ResetData();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
};
