#pragma once
#include "afxdialogex.h"
#include <vector>
#include <string>
#include <sstream>
#include <io.h>
#include <iostream>
#include <fstream>
#include "CPlayingDlg.h"

using std::string;

// CSelectReplayGame 对话框
class CSelectReplayGame : public CDialog
{
	DECLARE_DYNAMIC(CSelectReplayGame)

public:
	CSelectReplayGame(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CSelectReplayGame();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CSelectReplayGame };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
private:
	CStatic m_SelectReplayGameText;
	CFont m_TitleFont;
	CFont m_ItemFont;
	bool m_bIsInit;
	std::vector<CString> m_Files;
	CPlayingDlg m_PlayingDlg;
	bool m_bIsCreatePlayingDlg;
public:
	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
	void GetFiles();
	void ShowFiles();
private:
	CListBox m_ReplayGamesList;
public:
	afx_msg void OnBnClickedOk();
	void ReadSteps();
private:
	CStatic m_SecondsEachStepText;
	CStatic m_SetAutoPlaySpeedText;
//	int m_nSecondsEachStep;
	int m_SecondsEachStep;
public:
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
};
