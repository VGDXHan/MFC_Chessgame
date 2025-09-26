#pragma once
#include "afxdialogex.h"
#include "CGameSettingDlg.h"
#include "CSelectEndGameDlg.h"
#include "CSelectReplayGame.h"

// CFunctionSelectDlg 对话框

class CFunctionSelectDlg : public CDialog
{
	DECLARE_DYNAMIC(CFunctionSelectDlg)

public:
	CFunctionSelectDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CFunctionSelectDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CFunctionSelectDlg };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
private:
	CFont m_TitleFont;
	CFont m_ButtonFont;
	CStatic m_SelectFunctionText;
	CButton m_CoupleOfflineGameButton;
	CButton m_CoupleOnlineGameButton;
	CButton m_PVEGameButton;
	CButton m_HistoryGameButton;
	CButton m_ExitButton;

	CGameSettingDlg m_GameSettingDlg;
	bool m_bIsInit;
	bool m_bIsCreateGameSettingDlg;
	bool m_bIsCreateSelectEndGameDlg;
	bool m_bIsCreateSelectReplayGameDlg;

	CPlayerInfoStruct m_Player1Info;
	CPlayerInfoStruct m_Player2Info;
public:
	afx_msg void OnBnClickedCoupleOfflineGameTwo();
	afx_msg void OnBnClickedExitButton();
private:
	CButton m_OpenEndGameButton;
	CSelectEndGameDlg m_SelectEndGameDlg;
	CSelectReplayGame m_SelectReplayGameDlg;
public:
	afx_msg void OnBnClickedOpenEndgameButton();
	afx_msg void OnBnClickedGameHistoryButton();
	void GetPlayer1Info(CPlayerInfoStruct info);
	void GetPlayer2Info(CPlayerInfoStruct info);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
};


