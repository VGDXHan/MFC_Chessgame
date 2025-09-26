// CSaveMapDlg.cpp: 实现文件
//

#include "pch.h"
#include "ChessGame.h"
#include "afxdialogex.h"
#include "CSaveMapDlg.h"
#include "afx.h"


// CSaveMapDlg 对话框

IMPLEMENT_DYNAMIC(CSaveMapDlg, CDialog)

CSaveMapDlg::CSaveMapDlg(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_CSaveMapDlg, pParent)
	, m_bIsInit(false)
	, m_MapNameInput(_T(""))
{

}

CSaveMapDlg::~CSaveMapDlg()
{
}

void CSaveMapDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_PLEASE_GIVE_NAME_TEXT, m_SaveMapText);
	DDX_Text(pDX, IDC_INPUT_MAP_NAME_EDIT, m_MapNameInput);
}


BEGIN_MESSAGE_MAP(CSaveMapDlg, CDialog)
	ON_WM_ACTIVATE()
	ON_BN_CLICKED(IDOK, &CSaveMapDlg::OnBnClickedOk)
END_MESSAGE_MAP()


// CSaveMapDlg 消息处理程序


void CSaveMapDlg::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized)
{
	CDialog::OnActivate(nState, pWndOther, bMinimized);

	// TODO: 在此处添加消息处理程序代码
	if (!m_bIsInit)
	{
		m_Font.CreatePointFont(170, _T("楷体"));
		m_SaveMapText.SetFont(&m_Font);
		m_bIsInit = true;
	}
}


void CSaveMapDlg::OnBnClickedOk()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateData(true);
	this->StorageChessBoard();

	CDialog::OnOK();
}

void CSaveMapDlg::GetChessesInfo(std::map<int, CPoint> chesses)
{
	m_ChessesInfo = chesses;
}

void CSaveMapDlg::GetChessBoardParams(CChessBoardParams cbp)
{
	m_ChessBoardParams.m_ChessFont = cbp.m_ChessFont;
	m_ChessBoardParams.m_iIsLimtTime = cbp.m_iIsLimtTime;
	m_ChessBoardParams.m_iMaxMinutes = cbp.m_iMaxMinutes;
	m_ChessBoardParams.m_iMaxSeconds = cbp.m_iMaxSeconds;
	m_ChessBoardParams.m_iMaxSideLength = cbp.m_iMaxSideLength;
	m_ChessBoardParams.m_isAllowRetract = cbp.m_isAllowRetract;
}

void CSaveMapDlg::StorageChessBoard()
{
	// TODO: m_ChessesInfo 是存储了棋子信息的键值对，将这些键值对写入文件
	std::ofstream input_map_info_file(_T("./end_game_maps/") + m_MapNameInput + _T(".txt"));
	if (!input_map_info_file.is_open()) return;
	std::string font = CT2A(m_ChessBoardParams.m_ChessFont.GetString());
	input_map_info_file << font << "\n"
		<< m_ChessBoardParams.m_iIsLimtTime << "\n"
		<< m_ChessBoardParams.m_iMaxMinutes << "\n"
		<< m_ChessBoardParams.m_iMaxSeconds << "\n"
		<< m_ChessBoardParams.m_iMaxSideLength << "\n"
		<< m_ChessBoardParams.m_isAllowRetract << "\n\n"
		<< CT2A(m_Player1Info.name.GetString()) << "\n"
		<< CT2A(m_Player1Info.Account.GetString()) << "\n"
		<< CT2A(m_Player1Info.Password.GetString()) << "\n"
		<< CT2A(m_Player2Info.name.GetString()) << "\n"
		<< CT2A(m_Player2Info.Account.GetString()) << "\n"
		<< CT2A(m_Player2Info.Password.GetString()) << "\n\n";

	for (auto it = m_ChessesInfo.begin(); it != m_ChessesInfo.end(); ++it)
	{
		input_map_info_file << it->first << " " << it->second.x << " " << it->second.y << "\n";
	}
	input_map_info_file.close();
}

void CSaveMapDlg::GetPlayer1Info(CPlayerInfoStruct info)
{
	m_Player1Info = info;
}

void CSaveMapDlg::GetPlayer2Info(CPlayerInfoStruct info)
{
	m_Player2Info = info;
}
