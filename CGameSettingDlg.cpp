// CGameSettingDlg.cpp: 实现文件
//

#include "pch.h"
#include "ChessGame.h"
#include "afxdialogex.h"
#include "CGameSettingDlg.h"


// CGameSettingDlg 对话框

IMPLEMENT_DYNAMIC(CGameSettingDlg, CDialog)

CGameSettingDlg::CGameSettingDlg(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_CGameSettingDlg, pParent)
	, m_iMaxThinkMins(2)
	, m_iMaxThinkSecs(0)
	, m_ChessboardSideLength(750)
	, m_bIsInit(false)
	, m_iLimitTimeCheckBoxState(0)
	, m_iRetractCheckBoxState(1)
	, m_bIsCreatePlayingDlg(false)
{
}

CGameSettingDlg::~CGameSettingDlg()
{
}

void CGameSettingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_MAX_THINK_TIME_TEXT, m_MaxThinkTime);
	DDX_Control(pDX, IDC_IF_LIMIT_TIME_CHECK, m_IfLimitTimeCheck);
	DDX_Control(pDX, IDC_GAME_SETTING_TEXT, m_GameSettingText);
	DDX_Control(pDX, IDC_MINUTE_TEXT, m_MinuteText);
	DDX_Control(pDX, IDC_SECOND_TEXT, m_SecondText);
	DDX_Control(pDX, IDC_CHESSBOARD_SIZE_SETTING_TEXT, m_ChessboardSizeSettingText);
	DDX_Control(pDX, IDC_SIDE_LENGTH_TEXT, m_SideLengthText);
	DDX_Control(pDX, IDC_OK_BUTTON, m_OKButton);
	DDX_Control(pDX, IDC_BACK_BUTTON, m_BackButton);
	DDX_Control(pDX, IDC_MAX_MINUTE_EDIT, m_MinuteEdit);
	DDX_Control(pDX, IDC_MAX_SECOND_EDIT, m_SecondEdit);
	DDX_Text(pDX, IDC_MAX_MINUTE_EDIT, m_iMaxThinkMins);
	DDX_Text(pDX, IDC_MAX_SECOND_EDIT, m_iMaxThinkSecs);
	DDX_Text(pDX, IDC_SIDE_LENGTH_EDIT, m_ChessboardSideLength);
	DDX_Control(pDX, IDC_CHESS_FONT_SELECT_TEXT, m_ChessFontSelect);
	DDX_Control(pDX, IDC_CHESS_FONT_SELECT_COMBO, m_FontSelectCombo);
	DDX_Control(pDX, IDC_IF_ALLOW_RETRACT_CHECK, m_IfAllowRetract);
}


BEGIN_MESSAGE_MAP(CGameSettingDlg, CDialog)
	ON_WM_ACTIVATE()
	ON_BN_CLICKED(IDC_BACK_BUTTON, &CGameSettingDlg::OnBnClickedBackButton)
	ON_BN_CLICKED(IDC_IF_LIMIT_TIME_CHECK, &CGameSettingDlg::OnBnClickedIfLimitTimeCheck)
	ON_BN_CLICKED(IDC_OK_BUTTON, &CGameSettingDlg::OnBnClickedOkButton)
	ON_BN_CLICKED(IDC_IF_ALLOW_RETRACT_CHECK, &CGameSettingDlg::OnBnClickedIfAllowRetractCheck)
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()


// CGameSettingDlg 消息处理程序


void CGameSettingDlg::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized)
{
	CDialog::OnActivate(nState, pWndOther, bMinimized);

	// TODO: 在此处添加消息处理程序代码
	if (!m_bIsInit)
	{
		m_SettingFont.CreatePointFont(120, _T("楷体"));
		m_TitleFont.CreatePointFont(220, _T("楷体"));
		m_GameSettingText.SetFont(&m_TitleFont);
		m_MaxThinkTime.SetFont(&m_SettingFont);
		m_IfLimitTimeCheck.SetFont(&m_SettingFont);
		m_SecondText.SetFont(&m_SettingFont);
		m_MinuteText.SetFont(&m_SettingFont);
		m_ChessboardSizeSettingText.SetFont(&m_SettingFont);
		m_SideLengthText.SetFont(&m_SettingFont);
		m_OKButton.SetFont(&m_SettingFont);
		m_BackButton.SetFont(&m_SettingFont);
		m_ChessFontSelect.SetFont(&m_SettingFont);
		m_IfAllowRetract.SetFont(&m_SettingFont);
		m_FontSelectCombo.SetFont(&m_SettingFont);

		m_FontSelectCombo.AddString(_T("楷体"));
		m_FontSelectCombo.AddString(_T("宋体"));
		m_FontSelectCombo.AddString(_T("黑体"));
		m_FontSelectCombo.SetCurSel(1);

		m_IfAllowRetract.SetCheck(1);

		GetDlgItem(IDC_MAX_MINUTE_EDIT)->EnableWindow(FALSE);
		GetDlgItem(IDC_MAX_SECOND_EDIT)->EnableWindow(FALSE);

		UpdateData(FALSE);

		m_bIsInit = true;
	}
}


void CGameSettingDlg::OnBnClickedBackButton()
{
	// TODO: 在此添加控件通知处理程序代码
	this->OnCancel();
}


void CGameSettingDlg::OnBnClickedIfLimitTimeCheck()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateData(TRUE);
	m_iLimitTimeCheckBoxState = ((CButton*)GetDlgItem(IDC_IF_LIMIT_TIME_CHECK))->GetCheck();

	if (m_iLimitTimeCheckBoxState == TRUE)
	{
		GetDlgItem(IDC_MAX_MINUTE_EDIT)->EnableWindow(TRUE);
		GetDlgItem(IDC_MAX_SECOND_EDIT)->EnableWindow(TRUE);
	}
	else
	{
		GetDlgItem(IDC_MAX_MINUTE_EDIT)->EnableWindow(FALSE);
		GetDlgItem(IDC_MAX_SECOND_EDIT)->EnableWindow(FALSE);
	}
}


void CGameSettingDlg::OnBnClickedOkButton()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateData(TRUE);
	CChessBoardParams cbp;
	cbp.m_iMaxMinutes = m_iMaxThinkMins;
	cbp.m_iMaxSeconds = m_iMaxThinkSecs;
	cbp.m_iMaxSideLength = m_ChessboardSideLength;
	cbp.m_isAllowRetract = m_iRetractCheckBoxState;
	cbp.m_iIsLimtTime = m_iLimitTimeCheckBoxState;
	m_FontSelectCombo.GetLBText(m_FontSelectCombo.GetCurSel(), cbp.m_ChessFont);
	if (!m_bIsCreatePlayingDlg)
	{
		m_PlayingDlg.Create(IDD_CPlayingDlg, &m_PlayingDlg);
		m_bIsCreatePlayingDlg = true;
	}
	m_PlayingDlg.ResetDlg();
	m_PlayingDlg.GetParams(cbp);
	m_PlayingDlg.SetCreateMapMode();
	m_PlayingDlg.GetPlayer1Info(m_Player1Info);
	m_PlayingDlg.GetPlayer2Info(m_Player2Info);
	m_PlayingDlg.ShowWindow(SW_SHOW);
}


void CGameSettingDlg::OnBnClickedIfAllowRetractCheck()
{
	// TODO: 在此添加控件通知处理程序代码
	m_iRetractCheckBoxState = ((CButton*)GetDlgItem(IDC_IF_ALLOW_RETRACT_CHECK))->GetCheck();
}

void CGameSettingDlg::SetCreateMapMode()
{
	m_PlayingDlg.SetCreateMapMode();
}

void CGameSettingDlg::GetPlayer1Info(CPlayerInfoStruct info)
{
	m_Player1Info = info;
}

void CGameSettingDlg::GetPlayer2Info(CPlayerInfoStruct info)
{
	m_Player2Info = info;
}


BOOL CGameSettingDlg::OnEraseBkgnd(CDC* pDC)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	CRect rect;
	GetClientRect(&rect);
	//加载背景位图
	CBitmap bmpBackground;
	bmpBackground.LoadBitmap(IDB_BITMAP5); //图片ID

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


HBRUSH CGameSettingDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  在此更改 DC 的任何特性
	if (pWnd->GetDlgCtrlID() == IDC_MAX_THINK_TIME_TEXT ||
		pWnd->GetDlgCtrlID() == IDC_GAME_SETTING_TEXT ||
		pWnd->GetDlgCtrlID() == IDC_MINUTE_TEXT ||
		pWnd->GetDlgCtrlID() == IDC_SECOND_TEXT ||
		pWnd->GetDlgCtrlID() == IDC_CHESSBOARD_SIZE_SETTING_TEXT ||
		pWnd->GetDlgCtrlID() == IDC_SIDE_LENGTH_TEXT ||
		pWnd->GetDlgCtrlID() == IDC_CHESS_FONT_SELECT_TEXT ||
		pWnd->GetDlgCtrlID() == IDC_CHESS_FONT_SELECT_COMBO)
	{
		pDC->SetBkMode(TRANSPARENT);//设透明
		//pDC->SetTextColor(RGB(255, 255, 255));
		return HBRUSH(GetStockObject(HOLLOW_BRUSH));//这句话不能掉
	}
	// TODO:  如果默认的不是所需画笔，则返回另一个画笔
	return hbr;
}
