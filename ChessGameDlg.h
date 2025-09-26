
// ChessGameDlg.h: 头文件
//

#pragma once
#include "CFunctionSelectDlg.h"
#include "CCreateAccountDlg.h"


// CChessGameDlg 对话框
class CChessGameDlg : public CDialogEx
{
// 构造
public:
	CChessGameDlg(CWnd* pParent = nullptr);	// 标准构造函数

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CHESSGAME_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 支持


// 实现
protected:
	HICON m_hIcon;

	// 生成的消息映射函数
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
private:
	CStatic m_AccountText;
	CStatic m_PassWordText;
	CStatic m_WelcomeText;
	CFont m_FontMedium;
	CFont m_FontBig;

	CFunctionSelectDlg m_FuncSelectDlg;
	CCreateAccountDlg m_CreateAccountDlg;

	CDaoDatabase* m_PlayerDB;
	CDaoRecordset* m_PlayersTb;
	int m_nItems;
public:
	afx_msg void OnBnClickedTouristPatternButton();
	afx_msg void OnBnClickedLoginButton();
	afx_msg void OnBnClickedCreateAccountButton();
private:
	CString m_AccountEditValue;
	CString m_PassWordEditValue;
public:
	afx_msg void OnBnClickedRequireResultButton();
private:
	CStatic m_Player2AccountText;
	CStatic m_Player2PassWordText;
	CString m_Player2AccountEditValue;
	CString m_Player2PasswordEditValue;
	CButton m_TwoPPlayCheck;
	int m_bIsTwoOfflinePlay;
public:
	afx_msg void OnBnClickedTwopPlayCheck();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
private:
	CStatic m_Player1Group;
	CStatic m_Player2Group;
};
