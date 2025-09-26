// CSelectReplayGame.cpp: 实现文件
//

#include "pch.h"
#include "ChessGame.h"
#include "afxdialogex.h"
#include "CSelectReplayGame.h"


// CSelectReplayGame 对话框

IMPLEMENT_DYNAMIC(CSelectReplayGame, CDialog)

CSelectReplayGame::CSelectReplayGame(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_CSelectReplayGame, pParent)
	, m_bIsInit(false)
	, m_bIsCreatePlayingDlg(false)
	, m_SecondsEachStep(0)
{
	
}

CSelectReplayGame::~CSelectReplayGame()
{
}

void CSelectReplayGame::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_SELECT_REPLAY_GAME_TEXT, m_SelectReplayGameText);
	DDX_Control(pDX, IDC_GAMES_LIST, m_ReplayGamesList);
	DDX_Control(pDX, IDC_HOW_SECONDS_EACH_STEP_TEXT, m_SecondsEachStepText);
	DDX_Control(pDX, IDC_SET_AUTOPLAY_SPEED_TEXT, m_SetAutoPlaySpeedText);
	//  DDX_Text(pDX, IDC_HOW_SECONDS_EACH_STEP_TEXT, m_nSecondsEachStep);
	DDX_Text(pDX, IDC_SPEED_EDIT, m_SecondsEachStep);
}


BEGIN_MESSAGE_MAP(CSelectReplayGame, CDialog)
	ON_WM_ACTIVATE()
	ON_BN_CLICKED(IDOK, &CSelectReplayGame::OnBnClickedOk)
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()


// CSelectReplayGame 消息处理程序


void CSelectReplayGame::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized)
{
	CDialog::OnActivate(nState, pWndOther, bMinimized);

	// TODO: 在此处添加消息处理程序代码
	if (!m_bIsInit)
	{
		m_TitleFont.CreatePointFont(180, _T("楷体"));
		m_ItemFont.CreatePointFont(150, _T("楷体"));
		m_SelectReplayGameText.SetFont(&m_TitleFont);
		m_ReplayGamesList.SetFont(&m_ItemFont);
		m_SetAutoPlaySpeedText.SetFont(&m_ItemFont);
		m_SecondsEachStepText.SetFont(&m_ItemFont);
		m_bIsInit = true;
	}
	
}

void CSelectReplayGame::GetFiles()
{
	m_Files.clear();
	intptr_t Handle;
	struct _finddata_t FileInfo;
	std::string p;
	std::string path = "./replay_map";
	if ((Handle = _findfirst(p.assign(path).append("\\*").c_str(), &FileInfo)) == -1) return;
	else
	{
		m_Files.push_back(CString(FileInfo.name));
		while (_findnext(Handle, &FileInfo) == 0)
			m_Files.push_back(CString(FileInfo.name));
		_findclose(Handle);
	}
}

void CSelectReplayGame::ShowFiles()
{
	m_ReplayGamesList.ResetContent();
	for (auto it = m_Files.begin(); it != m_Files.end(); ++it)
	{
		if ((*it != "." && *it != ".."))
		{
			int len = (*it).GetLength();
			m_ReplayGamesList.AddString((*it).Mid(0, len - 4));
		}
	}
}


void CSelectReplayGame::OnBnClickedOk()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateData(true);
	this->ReadSteps();
	if (!m_bIsCreatePlayingDlg)
	{
		m_PlayingDlg.Create(IDD_CPlayingDlg, &m_PlayingDlg);
		m_bIsCreatePlayingDlg = true;
	}
	m_PlayingDlg.SetReplayMode();
	m_PlayingDlg.GetSecondsEachStep(m_SecondsEachStep);
	m_PlayingDlg.ShowWindow(SW_SHOW);

	CDialog::OnOK();
}

void CSelectReplayGame::ReadSteps()
{
	using namespace std;
	CString filename, filepath;
	m_ReplayGamesList.GetText(m_ReplayGamesList.GetCurSel(), filename);
	filepath = _T("./replay_map/") + filename + _T(".txt");
	ifstream file(filepath);
	if (!file.is_open()) return;

	string buffer;
	CChessBoardParams params;
	getline(file, buffer);
	params.m_ChessFont = buffer.c_str();
	getline(file, buffer);
	params.m_iIsLimtTime = stoi(buffer);
	getline(file, buffer);
	params.m_iMaxMinutes = stoi(buffer);
	getline(file, buffer);
	params.m_iMaxSeconds = stoi(buffer);
	getline(file, buffer);
	params.m_iMaxSideLength = stoi(buffer);
	getline(file, buffer);
	params.m_isAllowRetract = stoi(buffer);

	getline(file, buffer);

	m_PlayingDlg.GetParams(params);

	CPlayerInfoStruct player1, player2;
	getline(file, buffer);
	player1.name = buffer.c_str();
	getline(file, buffer);
	player1.Account = buffer.c_str();
	getline(file, buffer);
	player1.Password = buffer.c_str();

	getline(file, buffer);
	player2.name = buffer.c_str();
	getline(file, buffer);
	player2.Account = buffer.c_str();
	getline(file, buffer);
	player2.Password = buffer.c_str();

	m_PlayingDlg.GetPlayer1Info(player1);
	m_PlayingDlg.GetPlayer2Info(player2);

	getline(file, buffer);

	std::queue<ChessesStepsStruct> steps;
	ChessesStepsStruct step;
	while (!file.eof())
	{
		getline(file, buffer);
		istringstream line_str(buffer);
		line_str >> step.m_Id;
		line_str >> step.m_GooalPoint.x;
		line_str >> step.m_GooalPoint.y;
		steps.push(step);
	}
	m_PlayingDlg.GetChessesSteps(steps);
	file.close();
}


BOOL CSelectReplayGame::OnEraseBkgnd(CDC* pDC)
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


HBRUSH CSelectReplayGame::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  在此更改 DC 的任何特性
	if (pWnd->GetDlgCtrlID() == IDC_SELECT_REPLAY_GAME_TEXT ||
		pWnd->GetDlgCtrlID() == IDC_HOW_SECONDS_EACH_STEP_TEXT ||
		pWnd->GetDlgCtrlID() == IDC_SET_AUTOPLAY_SPEED_TEXT)
	{
		pDC->SetBkMode(TRANSPARENT);//设透明
		//pDC->SetTextColor(RGB(255, 255, 255));
		return HBRUSH(GetStockObject(HOLLOW_BRUSH));//这句话不能掉
	}
	// TODO:  如果默认的不是所需画笔，则返回另一个画笔
	return hbr;
}
