
// ChessGameDlg.cpp: 实现文件
//

#include "pch.h"
#include "framework.h"
#include "ChessGame.h"
#include "ChessGameDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CChessGameDlg 对话框



CChessGameDlg::CChessGameDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_CHESSGAME_DIALOG, pParent)
	, m_AccountEditValue(_T(""))
	, m_PassWordEditValue(_T(""))
	, m_Player2AccountEditValue(_T(""))
	, m_Player2PasswordEditValue(_T(""))
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CChessGameDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ACCOUNT_TEXT, m_AccountText);
	DDX_Control(pDX, IDC_PASSWORD_TEXT, m_PassWordText);
	DDX_Control(pDX, IDC_WELCOME_TEXT, m_WelcomeText);
	DDX_Text(pDX, IDC_ACCOUNT_EDIT, m_AccountEditValue);
	DDX_Text(pDX, IDC_PASSWORD_EDIT, m_PassWordEditValue);
	DDX_Control(pDX, IDC_ACCOUNT_TEXT2, m_Player2AccountText);
	DDX_Control(pDX, IDC_PASSWORD_TEXT2, m_Player2PassWordText);
	DDX_Text(pDX, IDC_ACCOUNT_EDIT2, m_Player2AccountEditValue);
	DDX_Text(pDX, IDC_PASSWORD_EDIT2, m_Player2PasswordEditValue);
	DDX_Control(pDX, IDC_TWOP_PLAY_CHECK, m_TwoPPlayCheck);
	DDX_Control(pDX, IDC_PLAYER1_TEXT, m_Player1Group);
	DDX_Control(pDX, IDC_PLAYER2_TEXT, m_Player2Group);
}

BEGIN_MESSAGE_MAP(CChessGameDlg, CDialogEx)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_TOURIST_PATTERN_BUTTON, &CChessGameDlg::OnBnClickedTouristPatternButton)
	ON_BN_CLICKED(IDC_LOGIN_BUTTON, &CChessGameDlg::OnBnClickedLoginButton)
	ON_BN_CLICKED(IDC_CREATE_ACCOUNT_BUTTON, &CChessGameDlg::OnBnClickedCreateAccountButton)
	ON_BN_CLICKED(IDC_REQUIRE_RESULT_BUTTON, &CChessGameDlg::OnBnClickedRequireResultButton)
	ON_BN_CLICKED(IDC_TWOP_PLAY_CHECK, &CChessGameDlg::OnBnClickedTwopPlayCheck)
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()


// CChessGameDlg 消息处理程序

BOOL CChessGameDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 设置此对话框的图标。  当应用程序主窗口不是对话框时，框架将自动
	//  执行此操作
	SetIcon(m_hIcon, TRUE);			// 设置大图标
	SetIcon(m_hIcon, FALSE);		// 设置小图标

	// TODO: 在此添加额外的初始化代码
	m_FontBig.CreatePointFont(230, _T("楷体"));
	m_FontMedium.CreatePointFont(150, _T("楷体"));
	m_AccountText.SetFont(&m_FontMedium);
	m_PassWordText.SetFont(&m_FontMedium);
	m_Player2AccountText.SetFont(&m_FontMedium);
	m_Player2PassWordText.SetFont(&m_FontMedium);
	m_WelcomeText.SetFont(&m_FontBig);

	m_FuncSelectDlg.Create(IDD_CFunctionSelectDlg, &m_FuncSelectDlg);
	m_CreateAccountDlg.Create(IDD_CCreateAccountDlg, &m_CreateAccountDlg);

	((CEdit*)GetDlgItem(IDC_ACCOUNT_EDIT2))->EnableWindow(FALSE);
	((CEdit*)GetDlgItem(IDC_PASSWORD_EDIT2))->EnableWindow(FALSE);
	m_TwoPPlayCheck.SetCheck(0);

	PlaySound(_T("bg_music.WAV"), NULL, SND_ALIAS | SND_ASYNC | SND_LOOP);

	return TRUE;  // 除非将焦点设置到控件，否则返回 TRUE
}

// 如果向对话框添加最小化按钮，则需要下面的代码
//  来绘制该图标。  对于使用文档/视图模型的 MFC 应用程序，
//  这将由框架自动完成。

void CChessGameDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 用于绘制的设备上下文

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 使图标在工作区矩形中居中
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 绘制图标
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CPaintDC   dc(this);
		CRect rect;
		GetClientRect(&rect);
		CDC   dcMem;
		dcMem.CreateCompatibleDC(&dc);
		CBitmap   bmpBackground;
		bmpBackground.LoadBitmap(IDB_BITMAP1);  //对话框的背景图片  

		BITMAP   bitmap;
		bmpBackground.GetBitmap(&bitmap);
		CBitmap* pbmpOld = dcMem.SelectObject(&bmpBackground);
		dc.StretchBlt(0, 0, rect.Width(), rect.Height(), &dcMem, 0, 0, bitmap.bmWidth, bitmap.bmHeight, SRCCOPY);
		CDialogEx::OnPaint();
	}
}

//当用户拖动最小化窗口时系统调用此函数取得光标
//显示。
HCURSOR CChessGameDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}



void CChessGameDlg::OnBnClickedTouristPatternButton()
{
	// TODO: 在此添加控件通知处理程序代码
	m_FuncSelectDlg.ShowWindow(SW_SHOW);
}


void CChessGameDlg::OnBnClickedLoginButton()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateData(true);

	bool is_find_player1_account = false,
		is_find_player2_account = false;
	bool is_to_find_player2_accout = true;
	bool find_player1_pass_word = false,
		find_player2_pass_word = false;

	m_PlayerDB = new CDaoDatabase(NULL);
	m_PlayerDB->Open(_T("./PlayerInfo.mdb"), 0, 0, _T(""));
	m_PlayersTb = new CDaoRecordset(m_PlayerDB);
	m_PlayersTb->Open(dbOpenDynaset, _T("select * from PlayerInfo"));
	m_nItems = m_PlayersTb->GetRecordCount();
	m_PlayersTb->MoveFirst();

	while (!m_PlayersTb->IsEOF())
	{
		COleVariant account_field_value, password_field_value, name_field_value;
		CString accout_str, password_str, name_str;
		m_PlayersTb->GetFieldValue(_T("账号"), account_field_value);
		m_PlayersTb->GetFieldValue(_T("密码"), password_field_value);
		accout_str = account_field_value.bstrVal;
		password_str = password_field_value.bstrVal;

		if (accout_str == m_AccountEditValue)
		{
			is_find_player1_account = true;
			if (password_str == m_PassWordEditValue)
			{
				CPlayerInfoStruct player1_info;
				find_player1_pass_word = true;
				player1_info.Account = accout_str;
				player1_info.Password = password_str;
				m_PlayersTb->GetFieldValue(_T("姓名"), name_field_value);
				name_str = name_field_value.bstrVal;
				player1_info.name = name_str;
				m_FuncSelectDlg.GetPlayer1Info(player1_info);
				break;
			}
			else
			{
				MessageBox(_T("玩家1密码错误"), _T("消息"), MB_OK | MB_ICONINFORMATION);
			}
		}
		m_PlayersTb->MoveNext();
	}
	if (!is_find_player1_account) MessageBox(_T("玩家1账号错误"), _T("消息"), MB_OK | MB_ICONINFORMATION);

	if (m_bIsTwoOfflinePlay)
	{
		m_PlayersTb->MoveFirst();
		while (!m_PlayersTb->IsEOF())
		{
			COleVariant account_field_value, password_field_value, name_field_value;
			CString accout_str, password_str, name_str;
			m_PlayersTb->GetFieldValue(_T("账号"), account_field_value);
			m_PlayersTb->GetFieldValue(_T("密码"), password_field_value);
			accout_str = account_field_value.bstrVal;
			password_str = password_field_value.bstrVal;

			if (accout_str == m_Player2AccountEditValue)
			{
				is_find_player2_account = true;
				if (password_str == m_Player2PasswordEditValue)
				{
					find_player2_pass_word = true;
					CPlayerInfoStruct player2_info;
					player2_info.Account = accout_str;
					player2_info.Password = password_str;
					m_PlayersTb->GetFieldValue(_T("姓名"), name_field_value);
					name_str = name_field_value.bstrVal;
					player2_info.name = name_str;
					m_FuncSelectDlg.GetPlayer2Info(player2_info);
					break;
				}
				else
				{
					MessageBox(_T("玩家2密码错误"), _T("消息"), MB_OK | MB_ICONINFORMATION);
				}
			}
			m_PlayersTb->MoveNext();
		}
		if (!is_find_player2_account) MessageBox(_T("玩家2账号错误"), _T("消息"), MB_OK | MB_ICONINFORMATION);
		if (m_bIsTwoOfflinePlay)
		{
			if (is_find_player1_account && is_find_player2_account && find_player2_pass_word && find_player1_pass_word)
				m_FuncSelectDlg.ShowWindow(SW_SHOW);
		}
		else
		{
			if (is_find_player1_account) m_FuncSelectDlg.ShowWindow(SW_SHOW);
		}

		m_PlayerDB->Close();
	}
}


void CChessGameDlg::OnBnClickedCreateAccountButton()
{
	// TODO: 在此添加控件通知处理程序代码
	m_CreateAccountDlg.ResetData();
	m_CreateAccountDlg.ShowWindow(SW_SHOW);
}


void CChessGameDlg::OnBnClickedRequireResultButton()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateData(true);

	bool is_find_account = false;

	m_PlayerDB = new CDaoDatabase(NULL);
	m_PlayerDB->Open(_T("./PlayerInfo.mdb"), 0, 0, _T(""));
	m_PlayersTb = new CDaoRecordset(m_PlayerDB);
	m_PlayersTb->Open(dbOpenDynaset, _T("select * from PlayerInfo"));
	m_nItems = m_PlayersTb->GetRecordCount();
	m_PlayersTb->MoveFirst();

	while (!m_PlayersTb->IsEOF())
	{
		COleVariant account_field_value, password_field_value;
		CString accout_str, password_str;
		m_PlayersTb->GetFieldValue(_T("账号"), account_field_value);
		m_PlayersTb->GetFieldValue(_T("密码"), password_field_value);
		accout_str = account_field_value.bstrVal;
		password_str = password_field_value.bstrVal;

		if (accout_str == m_AccountEditValue)
		{
			is_find_account = true;
			if (password_str == m_PassWordEditValue)
			{
				COleVariant name_field_value, gender_field_value, age_filed_value,
					win_times_field_value, fail_times_field_value;
				CString name, gender, age, win_times, fail_times;
				m_PlayersTb->GetFieldValue(_T("姓名"), name_field_value);
				m_PlayersTb->GetFieldValue(_T("性别"), gender_field_value);
				m_PlayersTb->GetFieldValue(_T("年龄"), age_filed_value);
				m_PlayersTb->GetFieldValue(_T("胜利场数"), win_times_field_value);
				m_PlayersTb->GetFieldValue(_T("失败场数"), fail_times_field_value);
				name = name_field_value.bstrVal;
				gender = gender_field_value.bstrVal;
				age = age_filed_value.bstrVal;
				win_times.Format(_T("%d"), win_times_field_value.intVal);
				fail_times.Format(_T("%d"), fail_times_field_value.intVal) ;

				CString info_show;
				info_show = name + _T(", ") + gender + _T(", ") + age + _T("岁\n")
					+ _T("胜利场次：") + win_times + _T("\n失败场次：") + fail_times;
				MessageBox(info_show, _T("信息查询"), MB_OK | MB_ICONINFORMATION);
				break;
			}
			else
			{
				MessageBox(_T("密码错误"), _T("消息"), MB_OK | MB_ICONINFORMATION);
			}
		}
		m_PlayersTb->MoveNext();
	}
	if (!is_find_account) MessageBox(_T("账号错误"), _T("消息"), MB_OK | MB_ICONINFORMATION);

	m_PlayerDB->Close();
}


void CChessGameDlg::OnBnClickedTwopPlayCheck()
{
	// TODO: 在此添加控件通知处理程序代码
	m_bIsTwoOfflinePlay = m_TwoPPlayCheck.GetCheck();
	if (m_bIsTwoOfflinePlay == 1)
	{
		((CEdit*)GetDlgItem(IDC_ACCOUNT_EDIT2))->EnableWindow(TRUE);
		((CEdit*)GetDlgItem(IDC_PASSWORD_EDIT2))->EnableWindow(TRUE);
	}
	else
	{
		((CEdit*)GetDlgItem(IDC_ACCOUNT_EDIT2))->EnableWindow(FALSE);
		((CEdit*)GetDlgItem(IDC_PASSWORD_EDIT2))->EnableWindow(FALSE);
	}
}


HBRUSH CChessGameDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);
	if (pWnd->GetDlgCtrlID() == IDC_ACCOUNT_TEXT ||
		pWnd->GetDlgCtrlID() == IDC_PASSWORD_TEXT ||
		pWnd->GetDlgCtrlID() == IDC_WELCOME_TEXT ||
		pWnd->GetDlgCtrlID() == IDC_ACCOUNT_TEXT2 ||
		pWnd->GetDlgCtrlID() == IDC_PASSWORD_TEXT2 ||
		pWnd->GetDlgCtrlID() == IDC_PLAYER1_TEXT ||
		pWnd->GetDlgCtrlID() == IDC_PLAYER2_TEXT ||
		pWnd->GetDlgCtrlID() ==  IDC_TWOP_PLAY_CHECK)
	{
		pDC->SetBkMode(TRANSPARENT);//设透明
		//pDC->SetTextColor(RGB(255, 255, 255));
		return HBRUSH(GetStockObject(HOLLOW_BRUSH));//这句话不能掉
	}

	// TODO:  在此更改 DC 的任何特性

	// TODO:  如果默认的不是所需画笔，则返回另一个画笔
	return hbr;
}
