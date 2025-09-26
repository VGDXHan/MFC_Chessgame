#pragma once
#include "afxdialogex.h"
#include <fstream>
#include <vector>
#include <string>
#include <io.h>
#include <iostream>
#include "CChessboard.h"
#include "CPlayingDlg.h"
#include <sstream>


// CSelectEndGameDlg 对话框

class CSelectEndGameDlg : public CDialog
{
	DECLARE_DYNAMIC(CSelectEndGameDlg)

public:
	CSelectEndGameDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CSelectEndGameDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CSelectEndGameDlg };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	void GetFiles();
private:
	std::string m_FileName;
	std::vector<CString> m_Files;
	CListBox m_FilesList;
	bool m_bIsInit;
	CFont m_ItemFont;
	CFont m_TitleFont;
public:
	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
	void ShowFiles();
private:
	CStatic m_ShowEndGameText;
	CPlayingDlg m_PlayingDlg;
	bool m_bIsCreatePlayingDlg;
public:
	afx_msg void OnBnClickedOk();
	void ReadMap();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
};
