// CGameOverDlg.cpp: 实现文件
//

#include "pch.h"
#include "ChessGame.h"
#include "afxdialogex.h"
#include "CGameOverDlg.h"


// CGameOverDlg 对话框

IMPLEMENT_DYNAMIC(CGameOverDlg, CDialog)

CGameOverDlg::CGameOverDlg(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_CGameOverDlg, pParent)
{
	m_bIsInit = false;
}

CGameOverDlg::~CGameOverDlg()
{
}

void CGameOverDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_GAME_RESULT_TEXT, m_GameOverText);
}


BEGIN_MESSAGE_MAP(CGameOverDlg, CDialog)
	ON_WM_ACTIVATE()
END_MESSAGE_MAP()


// CGameOverDlg 消息处理程序


void CGameOverDlg::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized)
{
	CDialog::OnActivate(nState, pWndOther, bMinimized);

	// TODO: 在此处添加消息处理程序代码
	if (!m_bIsInit)
	{
		m_MessageFont.CreatePointFont(220, _T("楷体"));
		m_GameOverText.SetFont(&m_MessageFont);
		m_bIsInit = true;
	}
	
}

void CGameOverDlg::SetMessage(CString msg)
{
	m_GameOverText.SetWindowTextW(msg);
}
