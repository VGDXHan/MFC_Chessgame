#pragma once
#include "CChess.h"
#include <vector>
#include <memory>
#include <stack>
#include <map>
#include <fstream>
#include <time.h>
#include <queue>
#pragma warning(disable:4995)
#include <afxdao.h>
#include <Windows.h>

#include <mmsystem.h>
#pragma comment( lib, "Winmm.lib" )

#include <math.h>


#define c_MAX_X 1400
#define c_MAX_Y 800
#define c_MAX_SIDE_LENGTH 800

#define c_CHESSBOARD_BACKGROUD_COLOR RGB(243,235,218)
#define c_NET_COLOR RGB(0, 0, 0)
#define c_BLACK_COLOR RGB(0, 0, 0)
#define c_RED_COLOR RGB(255, 0, 0)

typedef struct CChessBoardParams
{
	int m_iMaxSideLength = 750;

	int m_iMaxMinutes = 2;
	int m_iMaxSeconds = 0;
	
	int m_iIsLimtTime = 0;
	int m_isAllowRetract = 1;

	CString m_ChessFont = _T("¿¬Ìå");
}CChessBoardParams;

typedef enum
{
	RED, 
	BLACK
}SIDES;

typedef enum
{
	BLACK_TERM = 0,
	RED_TERM = 1
}TERM_STATE_ENUM;

typedef enum
{
	BLACK_WIN,
	RED_WIN,
	PEACE,
	NO_RESULT
}GAME_RESULT_ENUM;

typedef enum
{
	CREATE_MAP,
	READ_MAP,
	REPLAY_MAP
}PLAY_MODE_ENUM;

typedef struct CStorageStepStruct
{
	CPoint m_OldChessPoint; // ¾ø¶Ô×ø±ê
	int m_nOldChessId;
	bool m_bIsEat;
	CPoint m_ChessBeEat;
	int m_ChessBeEatId;
}CStorageStepStruct;

typedef struct ChessesStepsStruct
{
	int m_Id;
	CPoint m_GooalPoint;
}ChessesStepsStruct;

typedef struct CPlayerInfoStruct
{
	CString name;
	CString Account;
	CString Password;
}CPlayerInfoStruct;

class CChessboard
{
private:
	CChessBoardParams m_ChessBoardParams;
	CRect m_BoardBound;
	CRect m_Net;
	CRect m_River;
	CRect m_ChuHeFont;
	CRect m_HanJieFont;

	int m_iXSideLen;
	int m_iYSideLen;

	std::vector<CPoint> m_NetHorizonLeftPoints;
	std::vector<CPoint> m_NetHorizonRightPoints;
	std::vector<CPoint> m_NetVerticalTopPoints;
	std::vector<CPoint> m_NetVerticalBottomPoints;
	CPoint m_NetPoints[9][10];
	std::vector<std::unique_ptr<CChess>> m_pChesses;
	CPoint m_PointSelectIndex;
	CPoint m_PointSelect;
	int m_PointSelectID;
	std::vector<CPoint> m_PosssibleMovePoints;
	std::vector<std::unique_ptr<CChess>>::iterator m_SelectChessIt;
	CPoint m_GoalPointIndex;
	CPoint m_GoalPoint;
	int m_MovingChessID;
	std::stack<CStorageStepStruct> m_stStorageStep;
	int m_BlackReleaseRetractTimes;
	int m_RedReleaseRetractTimes;
	std::map<int, CPoint> m_MapSaveInfo;
	std::map<int, CPoint> m_MapReadInfo;
	std::queue<ChessesStepsStruct> m_ChessesSteps;
	ChessesStepsStruct m_AutoReplayStep;

	bool m_bIsBegin;
	bool m_bIsSelect;
	bool m_bIsSetGoal;
	int m_TermState;
	int m_GameResult;
	bool m_IsRefreshPlayerTime;
	int m_PlayMode;
	bool m_bIsReplayFinish;
	bool m_bIsSetResult;

	CString m_strTime;

	std::ofstream m_AutoPlayFile;

	CPlayerInfoStruct m_Player1Info;
	CPlayerInfoStruct m_Player2Info;

	CDaoDatabase* m_PlayerDB;
	CDaoRecordset* m_PlayersTb;

	CString m_strHistoryInfo;
public:
	CChessboard();
	void GetParams(const CChessBoardParams &cbp);
	void CalcPos();
	void DrawBackground(CDC *pDC);
	void DrawLine(CDC *pDC, CPoint start, CPoint end);
	void DrawHorizonLine(CDC* pDC);
	void DrawVerticalLine(CDC* pDC);
	void DrawDiagonalLine(CDC* pDC);
	void DrawRiver(CDC* pDC);
	void DrawNet(CDC* pDC);
	void DrawBoardText(CDC* pDC);
	void DrawChessBoard(CDC* pDC);
	void DrawChesses(CDC* pDC);
	void RefreshBoard(CDC* pDC);
	bool IsSamePoint(CPoint now, CPoint click);
	CPoint PosToIndex(CPoint pos);
	void SearchPossibleGoalPoints(CPoint click);
	void DrawPossibleGoalPoints(CDC* pDC);
	bool IsGameBegin();
	void BeginGame();
	CPoint GetSelectPoint();
	void ClearPossibleGoalPoints();
	void SetGoalPoint(CPoint click);
	bool IsSelect();
	bool IsSetGoal();
	void CancleGoal();
	void MoveChess(CDC* pDC);
	void CancleSelect();
	void SwichTerm();
	int GetTermState();
	void SetGameResult(int rs);
	int GetGameResult();
	bool GetRefreshPlayerTimeFlag();
	void SetRefreshPlayerTimeFlag(bool state);
	void ResetChessBoard();
	void RetractChess();
	int GetBlackReleasedRetractTime();
	int GetRedReleasedRetractTime();
	void DecreaseBlackReleaseRetractTime();
	void DecreaseRedReleaseRetractTime();
	bool IsRetractStackEmpty();
	void SetMapSaveInfo();
	std::map<int, CPoint> GetMapSaveInfo();
	void createChessFromId(int id, CPoint point, CString font);
	void SetReadMapMode();
	void SetCreateMapMode();
	void SetReplayMode();
	void SetMap(std::map<int, CPoint> id_pos);
	int GetPlayMode();
	void SetSteps(std::queue<ChessesStepsStruct> steps);
	void AutoReplay();
	bool IsAutoPlayFinished();
	void GetPlayer1Info(CPlayerInfoStruct info);
	void GetPlayer2Info(CPlayerInfoStruct info);
	void SetStepInfo(int id, CPoint init_point, CPoint end_point);
	void GetNameFromId(int id, int &side, CString &name);
	CString GetStepInfo();
};

