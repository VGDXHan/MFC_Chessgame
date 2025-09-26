// CSelectEndGameDlg.cpp: 实现文件
//

#include "pch.h"
#include "ChessGame.h"
#include "afxdialogex.h"
#include "CSelectEndGameDlg.h"


// CSelectEndGameDlg 对话框

IMPLEMENT_DYNAMIC(CSelectEndGameDlg, CDialog)

CSelectEndGameDlg::CSelectEndGameDlg(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_CSelectEndGameDlg, pParent)
{
	m_FileName = "./end_game_maps";
	m_bIsInit = false;
	m_bIsCreatePlayingDlg = false;
}

CSelectEndGameDlg::~CSelectEndGameDlg()
{
}

void CSelectEndGameDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_FILES_LIST, m_FilesList);
	DDX_Control(pDX, IDC_SHOW_ENDGAME_TEXT, m_ShowEndGameText);
}

void CSelectEndGameDlg::GetFiles()
{
	m_Files.clear();
	intptr_t Handle;
	struct _finddata_t FileInfo;
	std::string p;
	std::string path = m_FileName;
	if ((Handle = _findfirst(p.assign(path).append("\\*").c_str(), &FileInfo)) == -1) return;
	else
	{
		m_Files.push_back(CString(FileInfo.name));
		while (_findnext(Handle, &FileInfo) == 0)
			m_Files.push_back(CString(FileInfo.name));
		_findclose(Handle);
	}
}


BEGIN_MESSAGE_MAP(CSelectEndGameDlg, CDialog)
	ON_WM_ACTIVATE()
	ON_BN_CLICKED(IDOK, &CSelectEndGameDlg::OnBnClickedOk)
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()


// CSelectEndGameDlg 消息处理程序


void CSelectEndGameDlg::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized)
{
	CDialog::OnActivate(nState, pWndOther, bMinimized);

	// TODO: 在此处添加消息处理程序代码
	if (!m_bIsInit)
	{
		m_TitleFont.CreatePointFont(200, _T("楷体"));
		m_ItemFont.CreatePointFont(170, _T("楷体"));
		m_FilesList.SetFont(&m_ItemFont);
		m_ShowEndGameText.SetFont(&m_TitleFont);
		m_bIsInit = true;
	}
}

void CSelectEndGameDlg::ShowFiles()
{
	m_FilesList.ResetContent();
	for (auto it = m_Files.begin(); it != m_Files.end(); ++it)
	{
		if ((*it != "." && *it != ".."))
		{
			int len = (*it).GetLength();
			m_FilesList.AddString((*it).Mid(0, len - 4));
		}
	}
}


void CSelectEndGameDlg::OnBnClickedOk()
{
	// TODO: 在此添加控件通知处理程序代码
	this->ReadMap();
	if (!m_bIsCreatePlayingDlg)
	{
		m_PlayingDlg.Create(IDD_CPlayingDlg, &m_PlayingDlg);
		m_bIsCreatePlayingDlg = true;
	}
	m_PlayingDlg.SetReadMapMode();
	m_PlayingDlg.ShowWindow(SW_SHOW);

	CDialog::OnOK();
}

void CSelectEndGameDlg::ReadMap()
{
	using namespace std;
	CString filename, filepath;
	m_FilesList.GetText(m_FilesList.GetCurSel(), filename);
	filepath = _T("./end_game_maps/") + filename + _T(".txt");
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

	m_PlayingDlg.GetParams(params);

	getline(file, buffer);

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

	std::map<int, CPoint> chess_id_pos;
	int id;
	CPoint pos;
	while (!file.eof())
	{
		getline(file, buffer);
		istringstream line_str(buffer);
		line_str >> id;
		line_str >> pos.x;
		line_str >> pos.y;
		chess_id_pos[id] = pos;
	}
	m_PlayingDlg.GetChessesPos(chess_id_pos);
	file.close();
}




BOOL CSelectEndGameDlg::OnEraseBkgnd(CDC* pDC)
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


HBRUSH CSelectEndGameDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  在此更改 DC 的任何特性
	if (pWnd->GetDlgCtrlID() == IDC_SHOW_ENDGAME_TEXT)
	{
		pDC->SetBkMode(TRANSPARENT);//设透明
		//pDC->SetTextColor(RGB(255, 255, 255));
		return HBRUSH(GetStockObject(HOLLOW_BRUSH));//这句话不能掉
	}
	// TODO:  如果默认的不是所需画笔，则返回另一个画笔
	return hbr;
}
