#pragma once
#include "afxdialogex.h"
#include <map>
#include <fstream>
#include "CChessboard.h"

// CSaveMapDlg 对话框

class CSaveMapDlg : public CDialog
{
	DECLARE_DYNAMIC(CSaveMapDlg)

public:
	CSaveMapDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CSaveMapDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CSaveMapDlg };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
private:
	bool m_bIsInit;
	CFont m_Font;
	CStatic m_SaveMapText;
	CPlayerInfoStruct m_Player1Info;
	CPlayerInfoStruct m_Player2Info;
public:
	afx_msg void OnBnClickedOk();
	void GetChessesInfo(std::map<int , CPoint> chesses); // id - 位置 对
	void GetChessBoardParams(CChessBoardParams cbp);
	void StorageChessBoard();
	void GetPlayer1Info(CPlayerInfoStruct info);
	void GetPlayer2Info(CPlayerInfoStruct info);
private:
	CString m_MapNameInput;
	std::map<int, CPoint> m_ChessesInfo;
	CChessBoardParams m_ChessBoardParams;
};
