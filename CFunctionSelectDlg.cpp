// CFunctionSelectDlg.cpp: 实现文件
//

#include "pch.h"
#include "ChessGame.h"
#include "afxdialogex.h"
#include "CFunctionSelectDlg.h"


// CFunctionSelectDlg 对话框

IMPLEMENT_DYNAMIC(CFunctionSelectDlg, CDialog)

CFunctionSelectDlg::CFunctionSelectDlg(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_CFunctionSelectDlg, pParent)
{
	m_bIsInit = false;
	m_bIsCreateGameSettingDlg = false;
	m_bIsCreateSelectEndGameDlg = false;
	m_bIsCreateSelectReplayGameDlg = false;
}

CFunctionSelectDlg::~CFunctionSelectDlg()
{
}

void CFunctionSelectDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_FUNCTION_SELECT_PROMT_TEXT, m_SelectFunctionText);
	DDX_Control(pDX, IDC_COUPLE_OFFLINE_GAME_TWO, m_CoupleOfflineGameButton);
	DDX_Control(pDX, IDC_COUPLE_ON_LINE_GAME_BUTTON, m_CoupleOnlineGameButton);
	DDX_Control(pDX, IDC_PVE_BUTTON, m_PVEGameButton);
	DDX_Control(pDX, IDC_GAME_HISTORY_BUTTON, m_HistoryGameButton);
	DDX_Control(pDX, IDC_EXIT_BUTTON, m_ExitButton);
	DDX_Control(pDX, IDC_OPEN_ENDGAME_BUTTON, m_OpenEndGameButton);
}


BEGIN_MESSAGE_MAP(CFunctionSelectDlg, CDialog)
	ON_WM_ACTIVATE()
	ON_WM_CLOSE()
	ON_BN_CLICKED(IDC_COUPLE_OFFLINE_GAME_TWO, &CFunctionSelectDlg::OnBnClickedCoupleOfflineGameTwo)
	ON_BN_CLICKED(IDC_EXIT_BUTTON, &CFunctionSelectDlg::OnBnClickedExitButton)
	ON_BN_CLICKED(IDC_OPEN_ENDGAME_BUTTON, &CFunctionSelectDlg::OnBnClickedOpenEndgameButton)
	ON_BN_CLICKED(IDC_GAME_HISTORY_BUTTON, &CFunctionSelectDlg::OnBnClickedGameHistoryButton)
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()


// CFunctionSelectDlg 消息处理程序


void CFunctionSelectDlg::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized)
{
	CDialog::OnActivate(nState, pWndOther, bMinimized);

	// TODO: 在此处添加消息处理程序代码
	if (!m_bIsInit)
	{
		m_TitleFont.CreatePointFont(220, _T("楷体"));
		m_ButtonFont.CreatePointFont(140, _T("楷体"));
		m_SelectFunctionText.SetFont(&m_TitleFont);
		m_CoupleOfflineGameButton.SetFont(&m_ButtonFont);
		m_CoupleOnlineGameButton.SetFont(&m_ButtonFont);
		m_PVEGameButton.SetFont(&m_ButtonFont);
		m_HistoryGameButton.SetFont(&m_ButtonFont);
		m_ExitButton.SetFont(&m_ButtonFont);
		m_OpenEndGameButton.SetFont(&m_ButtonFont);

		m_bIsInit = true;
	}
}


void CFunctionSelectDlg::OnBnClickedCoupleOfflineGameTwo()
{
	// TODO: 在此添加控件通知处理程序代码
	if (!m_bIsCreateGameSettingDlg)
	{
		m_GameSettingDlg.Create(IDD_CGameSettingDlg, &m_GameSettingDlg);
		m_bIsCreateGameSettingDlg = true;
	}
	
	m_GameSettingDlg.GetPlayer1Info(m_Player1Info);
	m_GameSettingDlg.GetPlayer2Info(m_Player2Info);
	m_GameSettingDlg.ShowWindow(SW_SHOW);
}


void CFunctionSelectDlg::OnBnClickedExitButton()
{
	// TODO: 在此添加控件通知处理程序代码
	this->OnCancel();
}


void CFunctionSelectDlg::OnBnClickedOpenEndgameButton()
{
	// TODO: 在此添加控件通知处理程序代码
	if (!m_bIsCreateSelectEndGameDlg)
	{
		m_SelectEndGameDlg.Create(IDD_CSelectEndGameDlg, &m_SelectEndGameDlg);
		m_bIsCreateSelectEndGameDlg = true;
	}
	m_SelectEndGameDlg.GetFiles();
	m_SelectEndGameDlg.ShowFiles();
	m_SelectEndGameDlg.ShowWindow(SW_SHOW);
}


void CFunctionSelectDlg::OnBnClickedGameHistoryButton()
{
	// TODO: 在此添加控件通知处理程序代码
	if (!m_bIsCreateSelectReplayGameDlg)
	{
		m_SelectReplayGameDlg.Create(IDD_CSelectReplayGame, this);
		m_bIsCreateSelectReplayGameDlg = true;
	}
	m_SelectReplayGameDlg.GetFiles();
	m_SelectReplayGameDlg.ShowFiles();
	m_SelectReplayGameDlg.ShowWindow(SW_SHOW);
}

void CFunctionSelectDlg::GetPlayer1Info(CPlayerInfoStruct info)
{
	m_Player1Info = info;
}

void CFunctionSelectDlg::GetPlayer2Info(CPlayerInfoStruct info)
{
	m_Player2Info = info;
}


BOOL CFunctionSelectDlg::OnEraseBkgnd(CDC* pDC)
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


HBRUSH CFunctionSelectDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  在此更改 DC 的任何特性
	if (pWnd->GetDlgCtrlID() == IDC_FUNCTION_SELECT_PROMT_TEXT)
	{
		pDC->SetBkMode(TRANSPARENT);//设透明
		//pDC->SetTextColor(RGB(255, 255, 255));
		return HBRUSH(GetStockObject(HOLLOW_BRUSH));//这句话不能掉
	}
	// TODO:  如果默认的不是所需画笔，则返回另一个画笔
	return hbr;
}
