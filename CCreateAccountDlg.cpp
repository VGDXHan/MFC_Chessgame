// CCreateAccountDlg.cpp: 实现文件
//

#include "pch.h"
#include "ChessGame.h"
#include "afxdialogex.h"
#include "CCreateAccountDlg.h"


// CCreateAccountDlg 对话框

IMPLEMENT_DYNAMIC(CCreateAccountDlg, CDialog)

CCreateAccountDlg::CCreateAccountDlg(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_CCreateAccountDlg, pParent)
	, m_bIsInit(false)
	, m_AccountEditValue(_T(""))
	, m_NameEditValue(_T(""))
	, m_AgeEditValue(_T(""))
	, m_PasswordEditValue(_T(""))
{

}

CCreateAccountDlg::~CCreateAccountDlg()
{
}

void CCreateAccountDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CREATE_ACCOUNT_TEXT, m_CreateAccountText);
	DDX_Control(pDX, IDC_ACCOUNT_TEXT, m_AccountText);
	DDX_Control(pDX, IDC_NAME_TEXT, m_NameText);
	DDX_Control(pDX, IDC_GENDER_TEX, m_GenderText);
	DDX_Control(pDX, IDC_PASSWORD_TEXT, m_PassWordText);
	DDX_Control(pDX, IDC_AGE_TEXT, m_AgeText);
	DDX_Control(pDX, IDC_GENDER_COMBO, m_GenderCombo);
	DDX_Text(pDX, IDC_EDIT1, m_AccountEditValue);
	DDX_Text(pDX, IDC_EDIT2, m_NameEditValue);
	DDX_Text(pDX, IDC_EDIT3, m_AgeEditValue);
	DDX_Text(pDX, IDC_EDIT5, m_PasswordEditValue);
}


BEGIN_MESSAGE_MAP(CCreateAccountDlg, CDialog)
	ON_WM_ACTIVATE()
	ON_BN_CLICKED(IDC_SET_BUTTON, &CCreateAccountDlg::OnBnClickedSetButton)
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()


// CCreateAccountDlg 消息处理程序


void CCreateAccountDlg::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized)
{
	CDialog::OnActivate(nState, pWndOther, bMinimized);

	// TODO: 在此处添加消息处理程序代码
	if (!m_bIsInit)
	{
		m_TitleFont.CreatePointFont(200, _T("楷体"));
		m_ItemFont.CreatePointFont(150, _T("楷体"));
		m_CreateAccountText.SetFont(&m_TitleFont);
		m_AccountText.SetFont(&m_ItemFont);
		m_AgeText.SetFont(&m_ItemFont);
		m_NameText.SetFont(&m_ItemFont);
		m_GenderText.SetFont(&m_ItemFont);
		m_PassWordText.SetFont(&m_ItemFont);

		m_GenderCombo.AddString(_T("男"));
		m_GenderCombo.AddString(_T("女"));

		m_bIsInit = true;
	}
}

void CCreateAccountDlg::OnBnClickedSetButton()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateData(true);

	int nIndex = m_GenderCombo.GetCurSel();
	if (m_AccountEditValue == _T(""))
		MessageBox(_T("请输入账户"), _T("消息"), MB_OK | MB_ICONINFORMATION);
	else if (m_NameEditValue == _T(""))
		MessageBox(_T("请输入姓名"), _T("消息"), MB_OK | MB_ICONINFORMATION);
	else if (m_AgeEditValue == _T(""))
		MessageBox(_T("请输入年龄"), _T("消息"), MB_OK | MB_ICONINFORMATION);
	else if (m_PasswordEditValue == _T(""))
		MessageBox(_T("请输入密码"), _T("消息"), MB_OK | MB_ICONINFORMATION);
	else if (nIndex == CB_ERR)
		MessageBox(_T("请选择性别"), _T("消息"), MB_OK | MB_ICONINFORMATION);

	else 
	{
		m_GenderCombo.GetLBText(nIndex, m_GenderComboValue);

		m_PlayerDB = new CDaoDatabase(NULL);
		m_PlayerDB->Open(_T("./PlayerInfo.mdb"), 0, 0, _T(""));
		m_PlayersTb = new CDaoRecordset(m_PlayerDB);
		m_PlayersTb->Open(dbOpenDynaset, _T("select * from PlayerInfo"));
		m_nItems = m_PlayersTb->GetRecordCount();

		m_PlayersTb->AddNew();
		m_PlayersTb->SetFieldValue(_T("账号"), (LPCTSTR)m_AccountEditValue);
		m_PlayersTb->SetFieldValue(_T("密码"), (LPCTSTR)m_PasswordEditValue);
		m_PlayersTb->SetFieldValue(_T("姓名"), (LPCTSTR)m_NameEditValue);
		m_PlayersTb->SetFieldValue(_T("性别"), (LPCTSTR)m_GenderComboValue);
		m_PlayersTb->SetFieldValue(_T("年龄"), (LPCTSTR)m_AgeEditValue);   
		m_PlayersTb->Update();
		m_PlayerDB->Close();

		this->OnCancel();
	}
}

void CCreateAccountDlg::ResetData()
{
	m_AccountEditValue = _T("");
	m_NameEditValue = _T("");
	m_AgeEditValue = _T("");
	m_PasswordEditValue = _T("");
	m_GenderComboValue = _T("");
	m_GenderCombo.SetCurSel(CB_ERR);

	UpdateData(false);
}


BOOL CCreateAccountDlg::OnEraseBkgnd(CDC* pDC)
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


HBRUSH CCreateAccountDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  在此更改 DC 的任何特性
	if ((pWnd->GetDlgCtrlID() == IDC_CREATE_ACCOUNT_TEXT) ||
		(pWnd->GetDlgCtrlID() == IDC_ACCOUNT_TEXT) ||
		(pWnd->GetDlgCtrlID() == IDC_NAME_TEXT) ||
		(pWnd->GetDlgCtrlID() == IDC_GENDER_TEX) ||
		(pWnd->GetDlgCtrlID() == IDC_PASSWORD_TEXT) ||
		(pWnd->GetDlgCtrlID() == IDC_AGE_TEXT))
	{
		pDC->SetBkMode(TRANSPARENT);//设透明
		//pDC->SetTextColor(RGB(255, 255, 255));
		return HBRUSH(GetStockObject(HOLLOW_BRUSH));//这句话不能掉
	}

	//if (pWnd->GetDlgCtrlID() == IDC_GENDER_COMBO)
	//{
	//	//pDC->SetBkMode(OPAQUE);
	//	pDC->SetBkMode(TRANSPARENT);
	//	pDC->SetBkColor(RGB(255, 255, 255));
	//	return HBRUSH(GetStockObject(HOLLOW_BRUSH));//这句话不能掉
	//}
	// TODO:  如果默认的不是所需画笔，则返回另一个画笔
	return hbr;
}
