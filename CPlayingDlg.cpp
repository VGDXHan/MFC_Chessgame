// CPlayingDlg.cpp: 实现文件
//

#include "pch.h"
#include "ChessGame.h"
#include "afxdialogex.h"
#include "CPlayingDlg.h"

#define DRAW_TIMER 1
#define COUNT_TIME_TIMER 2

// CPlayingDlg 对话框

IMPLEMENT_DYNAMIC(CPlayingDlg, CDialog)

CPlayingDlg::CPlayingDlg(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_CPlayingDlg, pParent)
	, m_GameTimeShow(_T(""))
	, PlayerTimeShow(_T(""))
	, m_GameTimeMin(0)
	, m_GameTimeSec(0)
	, m_PlayerTimeMin(0)
	, m_PlayerTimeSec(0)
	, m_bIsShowRs(false)
	, m_nReplayCount(0)
	, m_ShowPlayer1NameEdit(_T(""))
	, m_ShowPlayer2NameEdit(_T(""))
	, m_strHistorySteps(_T(""))
{
	m_GameOverDlg.Create(IDD_CGameOverDlg, &m_GameOverDlg);
	m_SaveMapDlg.Create(IDD_CSaveMapDlg, &m_SaveMapDlg);

	WSADATA wsaData;
	if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
	{
		// WSAStartup failed, handle error
	}
}

CPlayingDlg::~CPlayingDlg()
{
}

void CPlayingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_PLAYER1_RADIO, PLAYER1_RADIO);
	DDX_Control(pDX, IDC_PLAYER2_RADIO, PLAYER2_RADIO);
	DDX_Text(pDX, IDC_GAME_TOTAL_TIME_SHOW, m_GameTimeShow);
	DDX_Text(pDX, IDC_STEP_TIME_SHOW, PlayerTimeShow);
	DDX_Text(pDX, IDC_PLAYER1_NAME, m_ShowPlayer1NameEdit);
	DDX_Text(pDX, IDC_PLAYER2_NAME, m_ShowPlayer2NameEdit);
	DDX_Text(pDX, IDC_GAME_INFO_SHOW, m_strHistorySteps);
	DDX_Control(pDX, IDC_GAME_TOTAL_TIME_TEXT, m_TotalTimeText);
	DDX_Control(pDX, IDC_STEP_RELEASE_TIME_TEXT, m_StepTimeText);
	DDX_Control(pDX, IDC_HISTORY_STEP_TEXT, m_HistoryStepText);
}

void CPlayingDlg::GetParams(const CChessBoardParams& chessparams)
{
	m_ChessBoardParams.m_iMaxSideLength = chessparams.m_iMaxSideLength;
	m_ChessBoardParams.m_iMaxMinutes = chessparams.m_iMaxMinutes;
	m_ChessBoardParams.m_iMaxSeconds = chessparams.m_iMaxSeconds;

	m_ChessBoardParams.m_iIsLimtTime = chessparams.m_iIsLimtTime;
	m_ChessBoardParams.m_isAllowRetract = chessparams.m_isAllowRetract;

	m_ChessBoardParams.m_ChessFont = chessparams.m_ChessFont;
}


BEGIN_MESSAGE_MAP(CPlayingDlg, CDialog)
	ON_WM_ACTIVATE()
	ON_BN_CLICKED(IDC_PREPARE_BUTTON, &CPlayingDlg::OnBnClickedPrepareButton)
	ON_WM_LBUTTONDOWN()
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_RETRACT_FALSE_MOVE_BUTTON, &CPlayingDlg::OnBnClickedRetractFalseMoveButton)
	ON_BN_CLICKED(IDC_SAVEMAP_BUTTON, &CPlayingDlg::OnBnClickedSavemapButton)
	ON_WM_CTLCOLOR()
	ON_WM_ERASEBKGND()
END_MESSAGE_MAP()


// CPlayingDlg 消息处理程序

void CPlayingDlg::OnBnClickedPrepareButton()
{
	// TODO: 在此添加控件通知处理程序代码
	//	WSACleanup();
	//SOCKET s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	//if (s == INVALID_SOCKET)
	//{
	//	closesocket(s);
	//	return;
	//}

	//sockaddr_in serverAddress;
	//serverAddress.sin_family = AF_INET;
	//serverAddress.sin_port = htons(8080); // 指定端口号，如8080
	//inet_pton(AF_INET, "127.0.0.1", &serverAddress.sin_addr); // IP地址，如本地回环地址

	//if (connect(s, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) == SOCKET_ERROR)
	//{
	//	// connect failed, handle error
	//	closesocket(s);
	//	return;
	//}

	/*const char* data_send = "Hello World";
	int len = strlen(data_send);
	if (send(s, data_send, len, 0) == SOCKET_ERROR)
	{
		int err = WSAGetLastError();
	}*/

	this->ResetDlg();
	this->ShowPlayerName();
	m_ChessBoard.GetParams(m_ChessBoardParams);
	if (m_ChessBoard.GetPlayMode() == READ_MAP) m_ChessBoard.SetMap(m_ChessesIdPos);
	else if (m_ChessBoard.GetPlayMode() == REPLAY_MAP) m_ChessBoard.SetSteps(m_ChessesSteps);
	if (m_ChessBoard.GetPlayMode() == CREATE_MAP)
	{
		m_ChessBoard.GetPlayer1Info(m_Player1Info);
		m_ChessBoard.GetPlayer2Info(m_Player2Info);
	}
	m_ChessBoard.CalcPos();
	m_ChessBoard.RefreshBoard(GetDC());
	m_ChessBoard.BeginGame();

	SetTimer(COUNT_TIME_TIMER, 1000, NULL);

	PlaySound(NULL, NULL, NULL);
}


void CPlayingDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	if (m_ChessBoard.IsGameBegin() && m_ChessBoard.GetPlayMode() != REPLAY_MAP)
	{
		if (m_ChessBoard.IsSelect())
		{
			m_ChessBoard.SetGoalPoint(point);
			m_ChessBoard.CancleSelect();
			m_ChessBoard.ClearPossibleGoalPoints();
		}
		else
		{
			m_ChessBoard.ClearPossibleGoalPoints();
			if (!m_ChessBoard.IsSetGoal())
				m_ChessBoard.SearchPossibleGoalPoints(point);
		}
		
		m_ChessBoard.RefreshBoard(GetDC());

		if (m_ChessBoard.IsSetGoal())
		{
			SetTimer(DRAW_TIMER, 1, NULL);
		}
	}
	
	CDialog::OnLButtonDown(nFlags, point);
}


void CPlayingDlg::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	switch (nIDEvent)
	{
	case DRAW_TIMER:
		if (m_ChessBoard.GetPlayMode() == REPLAY_MAP && m_ChessBoard.IsAutoPlayFinished()) break;
		m_ChessBoard.MoveChess(GetDC());
		if (!m_ChessBoard.IsSetGoal())
		{
			KillTimer(DRAW_TIMER);
			m_strHistorySteps = m_ChessBoard.GetStepInfo();
			UpdateData(false);
		}
		break;

	case COUNT_TIME_TIMER:

		if (m_ChessBoard.GetPlayMode() == REPLAY_MAP)
		{
			++m_nReplayCount;
			if (m_nReplayCount > m_SecondsEachStep - 1)
			{
				m_ChessBoard.AutoReplay();
				m_nReplayCount = 0;
				SetTimer(DRAW_TIMER, 1, NULL);
			}
		}

		/* 当前方显示 */
		ShowGameTerm();

		/**
		* 游戏时间显示：
		* 1. 全局计时——永远向上
		* 2. 每步最大时间倒计时——计时结束后交换棋权
		*/
		CountGameTime();
		ShowGameTime();
		ShowPlayerTime();
		if (m_ChessBoardParams.m_iIsLimtTime)
		{
			DecresePlayerTime();
			if (m_ChessBoard.GetRefreshPlayerTimeFlag() == false)
			{
				ResetPlayerTimer();
				m_ChessBoard.RefreshBoard(GetDC());
				m_ChessBoard.SetRefreshPlayerTimeFlag(true);
			}
		}
		
		/* 判断游戏是否已经结束 */
		if (!m_bIsShowRs) // 该标志位仅用来重新显示胜利标志
		{
			if (m_ChessBoard.GetGameResult() == BLACK_WIN)
			{
				m_GameOverDlg.SetMessage(_T("黑色方胜利"));
				m_GameOverDlg.ShowWindow(SW_SHOW);
				m_bIsShowRs = true;
			}
			else if (m_ChessBoard.GetGameResult() == RED_WIN)
			{
				m_GameOverDlg.SetMessage(_T("红色方胜利"));
				m_GameOverDlg.ShowWindow(SW_SHOW);
				m_bIsShowRs = true;
			}
		}
		
		break;
	default:
		break;
	}

	CDialog::OnTimer(nIDEvent);
}

void CPlayingDlg::ShowGameTerm()
{
	if (m_ChessBoard.GetTermState() == BLACK_TERM)
	{
		((CButton*)GetDlgItem(IDC_PLAYER2_RADIO))->SetCheck(TRUE);
		((CButton*)GetDlgItem(IDC_PLAYER1_RADIO))->SetCheck(FALSE);
	}
	else
	{
		((CButton*)GetDlgItem(IDC_PLAYER2_RADIO))->SetCheck(FALSE);
		((CButton*)GetDlgItem(IDC_PLAYER1_RADIO))->SetCheck(TRUE);
	}
}

void CPlayingDlg::CountGameTime()
{
	if (++m_GameTimeSec > 59)
	{
		m_GameTimeSec = 0;
		++m_GameTimeMin;
	}
}

void CPlayingDlg::ShowGameTime()
{
	m_GameTimeShow.Format(_T("%d分%d秒"), m_GameTimeMin, m_GameTimeSec);
	UpdateData(false);
}

void CPlayingDlg::ResetGameTimer()
{
	m_GameTimeMin = 0;
	m_GameTimeSec = 0;
}

void CPlayingDlg::ResetPlayerTimer()
{
	m_PlayerTimeMin = m_ChessBoardParams.m_iMaxMinutes;
	m_PlayerTimeSec = m_ChessBoardParams.m_iMaxSeconds;
}

void CPlayingDlg::DecresePlayerTime()
{
	if (--m_PlayerTimeSec < 0)
	{
		m_PlayerTimeSec = 59;
		if (m_PlayerTimeMin < 1) m_ChessBoard.SwichTerm();
		else --m_PlayerTimeMin;
	}
}

void CPlayingDlg::ShowPlayerTime()
{
	if (m_ChessBoardParams.m_iIsLimtTime)
	{
		PlayerTimeShow.Format(_T("%d分%d秒"), m_PlayerTimeMin, m_PlayerTimeSec);
	}
	else PlayerTimeShow.Format(_T("无限制"));

	UpdateData(false);
}

void CPlayingDlg::ResetDlg()
{
	ResetGameTimer();
	ResetPlayerTimer();
	ShowGameTime();
	ShowPlayerTime();
	KillTimer(DRAW_TIMER);
	KillTimer(COUNT_TIME_TIMER);
	m_bIsShowRs = false;
	m_ChessBoard.ResetChessBoard();
	m_ShowPlayer1NameEdit = _T("");
	m_ShowPlayer2NameEdit = _T("");
	m_strHistorySteps = _T("");
	UpdateData(false);
}

void CPlayingDlg::SetCreateMapMode()
{
	m_ChessBoard.SetCreateMapMode();
}

void CPlayingDlg::SetReadMapMode()
{
	m_ChessBoard.SetReadMapMode();
}

void CPlayingDlg::SetReplayMode()
{
	m_ChessBoard.SetReplayMode();
}

void CPlayingDlg::GetChessesPos(const std::map<int, CPoint> &chess_id_pos)
{
	m_ChessesIdPos = chess_id_pos;
}

void CPlayingDlg::GetChessesSteps(const std::queue<ChessesStepsStruct>& steps)
{
	m_ChessesSteps = steps;
}

void CPlayingDlg::GetSecondsEachStep(int secs)
{
	m_SecondsEachStep = secs;
}

void CPlayingDlg::OnBnClickedRetractFalseMoveButton()
{
	// TODO: 在此添加控件通知处理程序代码
	
	bool retract_flag;
	retract_flag = false;
	if (m_ChessBoard.GetTermState() == BLACK_TERM)
	{
		if (m_ChessBoard.GetBlackReleasedRetractTime() > 0)
		{
			m_ChessBoard.DecreaseBlackReleaseRetractTime();
			retract_flag = true;
		}
	}
	else
	{
		if (m_ChessBoard.GetRedReleasedRetractTime() > 0)
		{
			m_ChessBoard.DecreaseRedReleaseRetractTime();
			retract_flag = true;
		}
	}

	if (retract_flag && !m_ChessBoard.IsRetractStackEmpty())
	{
		m_ChessBoard.RetractChess();
		m_ChessBoard.SwichTerm();
		m_ChessBoard.RefreshBoard(GetDC());
	}
	
	if (m_ChessBoard.GetPlayMode() == REPLAY_MAP)
	{
		++m_nReplayCount;
		if (m_nReplayCount >= m_SecondsEachStep)
		{
			m_nReplayCount = 0;
		}
	}
}


void CPlayingDlg::OnBnClickedSavemapButton()
{
	// TODO: 在此添加控件通知处理程序代码
	m_ChessBoard.SetMapSaveInfo();
	m_SaveMapDlg.GetChessesInfo(m_ChessBoard.GetMapSaveInfo());
	m_SaveMapDlg.GetChessBoardParams(m_ChessBoardParams);
	m_SaveMapDlg.GetPlayer1Info(m_Player1Info);
	m_SaveMapDlg.GetPlayer2Info(m_Player2Info);
	m_SaveMapDlg.ShowWindow(SW_SHOW);
}

void CPlayingDlg::GetPlayer1Info(CPlayerInfoStruct info)
{
	m_Player1Info = info;
}

void CPlayingDlg::GetPlayer2Info(CPlayerInfoStruct info)
{
	m_Player2Info = info;
}

void CPlayingDlg::ShowPlayerName()
{
	m_ShowPlayer1NameEdit = m_Player1Info.name;
	m_ShowPlayer2NameEdit = m_Player2Info.name;
	UpdateData(false);
}


HBRUSH CPlayingDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  在此更改 DC 的任何特性
	if (pWnd->GetDlgCtrlID() == IDC_GAME_TOTAL_TIME_TEXT ||
		pWnd->GetDlgCtrlID() == IDC_STEP_RELEASE_TIME_TEXT ||
		pWnd->GetDlgCtrlID() == IDC_HISTORY_STEP_TEXT)
	{
		pDC->SetBkMode(TRANSPARENT);//设透明
		//pDC->SetTextColor(RGB(255, 255, 255));
		return HBRUSH(GetStockObject(HOLLOW_BRUSH));//这句话不能掉
	}
	// TODO:  如果默认的不是所需画笔，则返回另一个画笔
	return hbr;
}


BOOL CPlayingDlg::OnEraseBkgnd(CDC* pDC)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	CRect rect;
	GetClientRect(&rect);
	//加载背景位图
	CBitmap bmpBackground;
	bmpBackground.LoadBitmap(IDB_BITMAP4); //图片ID

	BITMAP bitmap;

	bmpBackground.GetBitmap(&bitmap);
	//选择位图
	//创建内存DC
	CDC dc;
	dc.CreateCompatibleDC(pDC);

	CBitmap* pOldBitmap = dc.SelectObject(&bmpBackground);
	//绘制位图
	SetStretchBltMode(pDC->m_hDC, STRETCH_HALFTONE);//设置指定设备环境中的位图拉伸模式。
	pDC->StretchBlt(0, 0, rect.Width(), rect.Height(), &dc, 0, 0, bitmap.bmWidth, bitmap.bmHeight, SRCCOPY);
	//恢复原有位图
	dc.SelectObject(pOldBitmap);
	return TRUE;
}
