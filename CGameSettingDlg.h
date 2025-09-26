#pragma once
#include "afxdialogex.h"
#include "CPlayingDlg.h"

// CGameSettingDlg 对话框

class CGameSettingDlg : public CDialog
{
	DECLARE_DYNAMIC(CGameSettingDlg)

public:
	CGameSettingDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CGameSettingDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CGameSettingDlg };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
private:
	CStatic m_MaxThinkTime;
	bool m_bIsInit;
	CFont m_SettingFont;
	CFont m_TitleFont;
public:
	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
private:
	CButton m_IfLimitTimeCheck;
	CStatic m_GameSettingText;
	CStatic m_MinuteText;
	CStatic m_SecondText;
	CStatic m_ChessboardSizeSettingText;
	CStatic m_SideLengthText;
	CButton m_OKButton;
	CButton m_BackButton;
	int m_iLimitTimeCheckBoxState;
public:
	afx_msg void OnBnClickedBackButton();
	afx_msg void OnBnClickedIfLimitTimeCheck();
private:
	CEdit m_MinuteEdit;
	CEdit m_SecondEdit;
public:
	afx_msg void OnBnClickedOkButton();
private:
	int m_iMaxThinkMins;
	int m_iMaxThinkSecs;
	int m_ChessboardSideLength;
	bool m_bIsCreatePlayingDlg;
	CPlayingDlg m_PlayingDlg;
	CStatic m_ChessColorSelectText;
	CStatic m_ChessFontSelect;
	CComboBox m_FontSelectCombo;
	CButton m_IfAllowRetract;
	int m_iRetractCheckBoxState;

	CPlayerInfoStruct m_Player1Info;
	CPlayerInfoStruct m_Player2Info;
public:
	afx_msg void OnBnClickedIfAllowRetractCheck();
	void SetCreateMapMode();
	void GetPlayer1Info(CPlayerInfoStruct info);
	void GetPlayer2Info(CPlayerInfoStruct info);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
};
