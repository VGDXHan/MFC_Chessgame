#pragma once
#include "afxdialogex.h"
#include "CChessboard.h"
#include "CGameOverDlg.h"
#include "CSaveMapDlg.h"
#include <map>

//#include <winsock2.h>
//#include <ws2tcpip.h>
//
//#pragma comment(lib, "ws2_32.lib") // 链接Winsock库

// CPlayingDlg 对话框

class CPlayingDlg : public CDialog
{
	DECLARE_DYNAMIC(CPlayingDlg)

public:
	CPlayingDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CPlayingDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CPlayingDlg };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	void GetParams(const CChessBoardParams &chessparams);
private:
	CGameOverDlg m_GameOverDlg;
	CChessBoardParams m_ChessBoardParams;
	CChessboard m_ChessBoard;
	CSaveMapDlg m_SaveMapDlg;
	std::map<int, CPoint> m_ChessesIdPos;
	std::queue<ChessesStepsStruct> m_ChessesSteps;
public:
	afx_msg void OnBnClickedPrepareButton();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	void ShowGameTerm();
	void CountGameTime();
	void ShowGameTime();
	void ResetGameTimer();
	void ResetPlayerTimer();
	void DecresePlayerTime();
	void ShowPlayerTime();
	void ResetDlg();
	void SetCreateMapMode();
	void SetReadMapMode();
	void SetReplayMode();
	void GetChessesPos(const std::map<int, CPoint> &chess_id_pos);
	void GetChessesSteps(const std::queue<ChessesStepsStruct> &steps);
	void GetSecondsEachStep(int secs);
private:
	CButton PLAYER1_RADIO;
	CButton PLAYER2_RADIO;
	CString m_GameTimeShow;
	CString PlayerTimeShow;
	int m_GameTimeMin;
	int m_GameTimeSec;
	int m_PlayerTimeMin;
	int m_PlayerTimeSec;
	bool m_bIsShowRs;

	int m_SecondsEachStep;
	int m_nReplayCount;

	CPlayerInfoStruct m_Player1Info;
	CPlayerInfoStruct m_Player2Info;
public:
	afx_msg void OnBnClickedRetractFalseMoveButton();
	afx_msg void OnBnClickedSavemapButton();
	void GetPlayer1Info(CPlayerInfoStruct info);
	void GetPlayer2Info(CPlayerInfoStruct info);
	void ShowPlayerName();
private:
	CString m_ShowPlayer1NameEdit;
	CString m_ShowPlayer2NameEdit;
	CString m_strHistorySteps;
public:
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
private:
	CStatic m_TotalTimeText;
	CStatic m_StepTimeText;
	CStatic m_HistoryStepText;
};
