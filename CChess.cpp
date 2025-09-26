#include "pch.h"
#include "CChess.h"

void CChess::SetPos(CPoint point)
{
	m_Pos.x = point.x;
	m_Pos.y = point.y;
}

void CChess::SetPos(int x, int y)
{
	m_Pos.x = x;
	m_Pos.y = y;
}

void CChess::SetRadius(int r)
{
	m_iRadius = r;
}

COLORREF CChess::GetFontColor()
{
	return m_FontColor;
}

CPoint CChess::GetPos()
{
	return m_Pos;
}

int CChess::GetOccupyState(const CPoint& index, const std::vector<std::unique_ptr<CChess>>& pChesses, CPoint net_points[9][10])
{
	CPoint possible_pos = net_points[index.x][index.y];
	for (auto it = pChesses.begin(); it < pChesses.end(); ++it)
	{
		CPoint occupied_pos = (*it)->GetPos();
		if (occupied_pos.x == possible_pos.x && occupied_pos.y == possible_pos.y)
		{
			if ((*it)->GetFontColor() == m_FontColor) return FRIEND;
			else return ENEMY;
		}
	}
	return EMPTY;
}

bool CChess::IsOutBound(int x, int y)
{
	return (x > 8 || x < 0 || y > 9 || y < 0);
}

bool CChess::IsOutBound(CPoint point)
{
	return (point.x > 8 || point.x < 0 || point.y > 9 || point.y < 0);
}

int CChess::GetID()
{
	return m_ID;
}

CCheChess::CCheChess(CPoint pos, int r, CString font, COLORREF font_color, int id)
{
	m_Pos.x = pos.x;
	m_Pos.y = pos.y;
	m_iRadius = r;
	m_Font = font;
	m_FontColor = font_color;
	m_ID = id;
}

void CCheChess::Draw(CDC *pDC)
{
	CBrush* oldBrush, myBrush;
	CPen* oldPen, myPen;

	myBrush.CreateSolidBrush(c_CHESS_COLOR);
	myPen.CreatePen(PS_SOLID, 2.5, c_BLACK_COLOR);

	oldBrush = pDC->SelectObject(&myBrush);
	oldPen = pDC->SelectObject(&myPen);

	CRect ExRect;
	CRect InterRect;
	ExRect.top = m_Pos.y - m_iRadius;
	ExRect.bottom = m_Pos.y + m_iRadius;
	ExRect.left = m_Pos.x - m_iRadius;
	ExRect.right = m_Pos.x + m_iRadius;

	InterRect.top = m_Pos.y - m_iRadius * 0.85;
	InterRect.bottom = m_Pos.y + m_iRadius * 0.85;
	InterRect.left = m_Pos.x - m_iRadius * 0.85;
	InterRect.right = m_Pos.x + m_iRadius * 0.85;

	pDC->Ellipse(ExRect);
	pDC->Ellipse(InterRect);
	pDC->SelectObject(oldBrush);
	pDC->SelectObject(oldPen);
	myPen.DeleteObject();
	myBrush.DeleteObject();

	CFont new_font;
	new_font.CreatePointFont(m_iRadius * 6, m_Font, pDC);
	CFont* default_font = pDC->SelectObject(&new_font);
	pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(m_FontColor);
	pDC->DrawText(CString("车"), ExRect,
		DT_SINGLELINE | DT_CENTER | DT_VCENTER);
	pDC->SelectObject(default_font);
	new_font.DeleteObject();
}

std::vector<CPoint> CCheChess::CreatePossibleGoalPoint(const CPoint &index, 
	const std::vector<std::unique_ptr<CChess>> & pChesses, 
	CPoint net_points[9][10])
{
	std::vector<CPoint> possible_move_points;
	int i;
	for (i = index.x + 1; i <= 8; ++i)
	{
		CPoint possible_index(i, index.y);
		if (this->GetOccupyState(possible_index, pChesses, net_points) == FRIEND) break;
		else if (this->GetOccupyState(possible_index, pChesses, net_points) == ENEMY)
		{
			possible_move_points.push_back(possible_index);
			break;
		}
		else possible_move_points.push_back(possible_index);
	}
	for (i = index.x - 1; i >= 0; --i)
	{
		CPoint possible_index(i, index.y);
		if (this->GetOccupyState(possible_index, pChesses, net_points) == FRIEND) break;
		else if (this->GetOccupyState(possible_index, pChesses, net_points) == ENEMY)
		{
			possible_move_points.push_back(possible_index);
			break;
		}
		else possible_move_points.push_back(possible_index);
	}
	for (i = index.y + 1; i <= 9; ++i)
	{
		CPoint possible_index(index.x, i);
		if (this->GetOccupyState(possible_index, pChesses, net_points) == FRIEND) break;
		else if (this->GetOccupyState(possible_index, pChesses, net_points) == ENEMY)
		{
			possible_move_points.push_back(possible_index);
			break;
		}
		else possible_move_points.push_back(possible_index);
	}
	for (i = index.y - 1; i >= 0; --i)
	{
		CPoint possible_index(index.x, i);
		if (this->GetOccupyState(possible_index, pChesses, net_points) == FRIEND) break;
		else if (this->GetOccupyState(possible_index, pChesses, net_points) == ENEMY)
		{
			possible_move_points.push_back(possible_index);
			break;
		}
		else possible_move_points.push_back(possible_index);
	}
	
	return possible_move_points;
}

CMaChess::CMaChess(CPoint pos, int r, CString font, COLORREF font_color, int id)
{
	m_Pos.x = pos.x;
	m_Pos.y = pos.y;
	m_iRadius = r;
	m_Font = font;
	m_FontColor = font_color;
	m_ID = id;
}

std::vector<CPoint> CMaChess::CreatePossibleGoalPoint(const CPoint &index, 
	const std::vector<std::unique_ptr<CChess>> &pChesses, 
	CPoint net_points[9][10])
{
	std::vector<CPoint> possible_move_points;

	CPoint temp_index;
	temp_index.x = index.x - 1;
	temp_index.y = index.y;
	if (this->GetOccupyState(temp_index, pChesses, net_points) == EMPTY)
	{
		--temp_index.x;
		--temp_index.y;
		if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
			&& !this->IsOutBound(temp_index))
			possible_move_points.push_back(temp_index);

		temp_index.y += 2;
		if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
			&& !this->IsOutBound(temp_index))
			possible_move_points.push_back(temp_index);
	}
	temp_index.x = index.x + 1;
	temp_index.y = index.y;
	if (this->GetOccupyState(temp_index, pChesses, net_points) == EMPTY)
	{
		++temp_index.x;
		--temp_index.y;
		if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
			&& !this->IsOutBound(temp_index))
			possible_move_points.push_back(temp_index);

		temp_index.y += 2;
		if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
			&& !this->IsOutBound(temp_index))
			possible_move_points.push_back(temp_index);
	}

	temp_index.x = index.x;
	temp_index.y = index.y + 1;
	if (this->GetOccupyState(temp_index, pChesses, net_points) == EMPTY)
	{
		++temp_index.x;
		++temp_index.y;
		if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
			&& !this->IsOutBound(temp_index))
			possible_move_points.push_back(temp_index);

		temp_index.x -= 2;
		if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
			&& !this->IsOutBound(temp_index))
			possible_move_points.push_back(temp_index);
	}

	temp_index.x = index.x;
	temp_index.y = index.y - 1;
	if (this->GetOccupyState(temp_index, pChesses, net_points) == EMPTY)
	{
		++temp_index.x;
		--temp_index.y;
		if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
			&& !this->IsOutBound(temp_index))
			possible_move_points.push_back(temp_index);

		temp_index.x -= 2;
		if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
			&& !this->IsOutBound(temp_index))
			possible_move_points.push_back(temp_index);
	}

	return possible_move_points;
}

void CMaChess::Draw(CDC* pDC)
{
	CBrush* oldBrush, myBrush;
	CPen* oldPen, myPen;

	myBrush.CreateSolidBrush(c_CHESS_COLOR);
	myPen.CreatePen(PS_SOLID, 2.5, c_BLACK_COLOR);

	oldBrush = pDC->SelectObject(&myBrush);
	oldPen = pDC->SelectObject(&myPen);

	CRect ExRect;
	CRect InterRect;
	ExRect.top = m_Pos.y - m_iRadius;
	ExRect.bottom = m_Pos.y + m_iRadius;
	ExRect.left = m_Pos.x - m_iRadius;
	ExRect.right = m_Pos.x + m_iRadius;

	InterRect.top = m_Pos.y - m_iRadius * 0.85;
	InterRect.bottom = m_Pos.y + m_iRadius * 0.85;
	InterRect.left = m_Pos.x - m_iRadius * 0.85;
	InterRect.right = m_Pos.x + m_iRadius * 0.85;

	pDC->Ellipse(ExRect);
	pDC->Ellipse(InterRect);
	pDC->SelectObject(oldBrush);
	pDC->SelectObject(oldPen);
	myPen.DeleteObject();
	myBrush.DeleteObject();

	CFont new_font;
	new_font.CreatePointFont(m_iRadius * 6, m_Font, pDC);
	CFont* default_font = pDC->SelectObject(&new_font);
	pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(m_FontColor);
	pDC->DrawText(CString("马"), ExRect,
		DT_SINGLELINE | DT_CENTER | DT_VCENTER);
	pDC->SelectObject(default_font);
	new_font.DeleteObject();
}

CXiangChess::CXiangChess(CPoint pos, int r, CString font, COLORREF font_color, int id)
{
	m_Pos.x = pos.x;
	m_Pos.y = pos.y;
	m_iRadius = r;
	m_Font = font;
	m_FontColor = font_color;
	m_ID = id;
}

void CXiangChess::Draw(CDC* pDC)
{
	CBrush* oldBrush, myBrush;
	CPen* oldPen, myPen;

	myBrush.CreateSolidBrush(c_CHESS_COLOR);
	myPen.CreatePen(PS_SOLID, 2.5, c_BLACK_COLOR);

	oldBrush = pDC->SelectObject(&myBrush);
	oldPen = pDC->SelectObject(&myPen);

	CRect ExRect;
	CRect InterRect;
	ExRect.top = m_Pos.y - m_iRadius;
	ExRect.bottom = m_Pos.y + m_iRadius;
	ExRect.left = m_Pos.x - m_iRadius;
	ExRect.right = m_Pos.x + m_iRadius;

	InterRect.top = m_Pos.y - m_iRadius * 0.85;
	InterRect.bottom = m_Pos.y + m_iRadius * 0.85;
	InterRect.left = m_Pos.x - m_iRadius * 0.85;
	InterRect.right = m_Pos.x + m_iRadius * 0.85;

	pDC->Ellipse(ExRect);
	pDC->Ellipse(InterRect);
	pDC->SelectObject(oldBrush);
	pDC->SelectObject(oldPen);
	myPen.DeleteObject();
	myBrush.DeleteObject();

	CFont new_font;
	new_font.CreatePointFont(m_iRadius * 6, m_Font, pDC);
	CFont* default_font = pDC->SelectObject(&new_font);
	pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(m_FontColor);
	pDC->DrawText(CString("象"), ExRect,
		DT_SINGLELINE | DT_CENTER | DT_VCENTER);
	pDC->SelectObject(default_font);
	new_font.DeleteObject();
}

std::vector<CPoint> CXiangChess::CreatePossibleGoalPoint(const CPoint &index, 
	const std::vector<std::unique_ptr<CChess>> &pChesses, 
	CPoint net_points[9][10])
{
	std::vector<CPoint> possible_move_points;
	CPoint temp_index;
	/* 4 situation */
	temp_index.x = index.x - 1;
	temp_index.y = index.y - 1;
	if (this->GetOccupyState(temp_index, pChesses, net_points) == EMPTY)
	{
		--temp_index.x;
		--temp_index.y;
		if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
			&& !this->IsOutBound(temp_index))
			possible_move_points.push_back(temp_index);
	}

	temp_index.x = index.x + 1;
	temp_index.y = index.y + 1;
	if (this->GetOccupyState(temp_index, pChesses, net_points) == EMPTY)
	{
		++temp_index.x;
		++temp_index.y;
		if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
			&& !this->IsOutBound(temp_index))
			possible_move_points.push_back(temp_index);
	}

	temp_index.x = index.x + 1;
	temp_index.y = index.y - 1;
	if (this->GetOccupyState(temp_index, pChesses, net_points) == EMPTY)
	{
		++temp_index.x;
		--temp_index.y;
		if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
			&& !this->IsOutBound(temp_index))
			possible_move_points.push_back(temp_index);
	}

	temp_index.x = index.x - 1;
	temp_index.y = index.y + 1;
	if (this->GetOccupyState(temp_index, pChesses, net_points) == EMPTY)
	{
		--temp_index.x;
		++temp_index.y;
		if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
			&& !this->IsOutBound(temp_index))
			possible_move_points.push_back(temp_index);
	}
	return possible_move_points;
}

bool CXiangChess::IsOutBound(CPoint point)
{
	/* Xiang is not allowed to pass the river */
	if (m_FontColor == c_BLACK_COLOR)
	{
		return (point.x > 8 || point.x < 0 || point.y < 0 || point.y > 4);
	}
	else
	{
		return (point.x > 8 || point.x < 0 || point.y > 9 || point.y < 5);
	}
}

CShiChess::CShiChess(CPoint pos, int r, CString font, COLORREF font_color, int id)
{
	m_Pos.x = pos.x;
	m_Pos.y = pos.y;
	m_iRadius = r;
	m_Font = font;
	m_FontColor = font_color;
	m_ID = id;
}

void CShiChess::Draw(CDC* pDC)
{
	CBrush* oldBrush, myBrush;
	CPen* oldPen, myPen;

	myBrush.CreateSolidBrush(c_CHESS_COLOR);
	myPen.CreatePen(PS_SOLID, 2.5, c_BLACK_COLOR);

	oldBrush = pDC->SelectObject(&myBrush);
	oldPen = pDC->SelectObject(&myPen);

	CRect ExRect;
	CRect InterRect;
	ExRect.top = m_Pos.y - m_iRadius;
	ExRect.bottom = m_Pos.y + m_iRadius;
	ExRect.left = m_Pos.x - m_iRadius;
	ExRect.right = m_Pos.x + m_iRadius;

	InterRect.top = m_Pos.y - m_iRadius * 0.85;
	InterRect.bottom = m_Pos.y + m_iRadius * 0.85;
	InterRect.left = m_Pos.x - m_iRadius * 0.85;
	InterRect.right = m_Pos.x + m_iRadius * 0.85;

	pDC->Ellipse(ExRect);
	pDC->Ellipse(InterRect);
	pDC->SelectObject(oldBrush);
	pDC->SelectObject(oldPen);
	myPen.DeleteObject();
	myBrush.DeleteObject();

	CFont new_font;
	new_font.CreatePointFont(m_iRadius * 6, m_Font, pDC);
	CFont* default_font = pDC->SelectObject(&new_font);
	pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(m_FontColor);
	pDC->DrawText(CString("士"), ExRect,
		DT_SINGLELINE | DT_CENTER | DT_VCENTER);
	pDC->SelectObject(default_font);
	new_font.DeleteObject();
}

std::vector<CPoint> CShiChess::CreatePossibleGoalPoint(const CPoint &index, 
	const std::vector<std::unique_ptr<CChess>> &pChesses, 
	CPoint net_points[9][10])
{
	std::vector<CPoint> possible_move_points;
	CPoint temp_index;
	/* 4 situation */
	temp_index.x = index.x - 1;
	temp_index.y = index.y - 1;
	if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
		&& !this->IsOutBound(temp_index))
		possible_move_points.push_back(temp_index);

	temp_index.x = index.x + 1;
	temp_index.y = index.y + 1;
	if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
		&& !this->IsOutBound(temp_index))
		possible_move_points.push_back(temp_index);

	temp_index.x = index.x + 1;
	temp_index.y = index.y - 1;
	if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
		&& !this->IsOutBound(temp_index))
		possible_move_points.push_back(temp_index);

	temp_index.x = index.x - 1;
	temp_index.y = index.y + 1;
	if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
		&& !this->IsOutBound(temp_index))
		possible_move_points.push_back(temp_index);

	return possible_move_points;
}

bool CShiChess::IsOutBound(int x, int y)
{
	bool rs;
	if (m_FontColor == c_BLACK_COLOR) rs = (x < 3 || x > 5 || y < 0 || y > 2);
	else rs = (x < 3 || x > 5 || y < 7 || y > 9);
	return rs;
}

bool CShiChess::IsOutBound(CPoint point)
{
	bool rs;
	if (m_FontColor == c_BLACK_COLOR) rs = (point.x < 3 || point.x > 5 || point.y < 0 || point.y > 2);
	else rs = (point.x < 3 || point.x > 5 || point.y < 7 || point.y > 9);
	return rs;
}

CJiangChess::CJiangChess(CPoint pos, int r, CString font, COLORREF font_color, int id)
{
	m_Pos.x = pos.x;
	m_Pos.y = pos.y;
	m_iRadius = r;
	m_Font = font;
	m_FontColor = font_color;
	m_ID = id;
}

void CJiangChess::Draw(CDC* pDC)
{
	CBrush* oldBrush, myBrush;
	CPen* oldPen, myPen;

	myBrush.CreateSolidBrush(c_CHESS_COLOR);
	myPen.CreatePen(PS_SOLID, 2.5, c_BLACK_COLOR);

	oldBrush = pDC->SelectObject(&myBrush);
	oldPen = pDC->SelectObject(&myPen);

	CRect ExRect;
	CRect InterRect;
	ExRect.top = m_Pos.y - m_iRadius;
	ExRect.bottom = m_Pos.y + m_iRadius;
	ExRect.left = m_Pos.x - m_iRadius;
	ExRect.right = m_Pos.x + m_iRadius;

	InterRect.top = m_Pos.y - m_iRadius * 0.85;
	InterRect.bottom = m_Pos.y + m_iRadius * 0.85;
	InterRect.left = m_Pos.x - m_iRadius * 0.85;
	InterRect.right = m_Pos.x + m_iRadius * 0.85;

	pDC->Ellipse(ExRect);
	pDC->Ellipse(InterRect);
	pDC->SelectObject(oldBrush);
	pDC->SelectObject(oldPen);
	myPen.DeleteObject();
	myBrush.DeleteObject();

	CFont new_font;
	new_font.CreatePointFont(m_iRadius * 6, m_Font, pDC);
	CFont* default_font = pDC->SelectObject(&new_font);
	pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(m_FontColor);
	pDC->DrawText(CString("将"), ExRect,
		DT_SINGLELINE | DT_CENTER | DT_VCENTER);
	pDC->SelectObject(default_font);
	new_font.DeleteObject();
}

std::vector<CPoint> CJiangChess::CreatePossibleGoalPoint(const CPoint &index, 
	const std::vector<std::unique_ptr<CChess>> &pChesses, 
	CPoint net_points[9][10])
{
	std::vector<CPoint> possible_move_points;
	CPoint temp_index;
	/* 4 situation */
	temp_index.x = index.x - 1;
	temp_index.y = index.y;
	if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
		&& !this->IsOutBound(temp_index))
		possible_move_points.push_back(temp_index);

	temp_index.x = index.x + 1;
	temp_index.y = index.y;
	if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
		&& !this->IsOutBound(temp_index))
		possible_move_points.push_back(temp_index);

	temp_index.x = index.x;
	temp_index.y = index.y - 1;
	if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
		&& !this->IsOutBound(temp_index))
		possible_move_points.push_back(temp_index);

	temp_index.x = index.x;
	temp_index.y = index.y + 1;
	if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
		&& !this->IsOutBound(temp_index))
		possible_move_points.push_back(temp_index);

	/* Jiang can directly kill the Shuai if no other object between them */
	auto it = pChesses.begin();
	auto shuai_iter = it;
	for (; it < pChesses.end(); ++it)
	{
		if ((*it)->m_Font == _T("帅"))
		{
			shuai_iter = it;
			break;
		}
	}
	int i;
	for (i = index.x + 1; i <= 8; ++i)
	{
		CPoint possible_index(i, index.y);
		if (this->GetOccupyState(possible_index, pChesses, net_points) != FRIEND)
		{
			if (net_points[possible_index.x][possible_index.y].x ==  (*shuai_iter)->GetPos().x
				&& net_points[possible_index.x][possible_index.y].y ==  (*shuai_iter)->GetPos().y)
				possible_move_points.push_back(possible_index);
			break;
		}
	}
	for (i = index.x - 1; i >= 0; --i)
	{
		CPoint possible_index(i, index.y);
		if (this->GetOccupyState(possible_index, pChesses, net_points) != FRIEND)
		{
			if (net_points[possible_index.x][possible_index.y].x ==  (*shuai_iter)->GetPos().x
				&& net_points[possible_index.x][possible_index.y].y ==  (*shuai_iter)->GetPos().y)
				possible_move_points.push_back(possible_index);
			break;
		}
	}
	for (i = index.y + 1; i <= 9; ++i)
	{
		CPoint possible_index(index.x, i);
		if (this->GetOccupyState(possible_index, pChesses, net_points) != FRIEND)
		{
			if (net_points[possible_index.x][possible_index.y].x ==  (*shuai_iter)->GetPos().x
				&& net_points[possible_index.x][possible_index.y].y ==  (*shuai_iter)->GetPos().y)
				possible_move_points.push_back(possible_index);
			break;
		}
	}
	for (i = index.y - 1; i >= 0; --i)
	{
		CPoint possible_index(index.x, i);
		if (this->GetOccupyState(possible_index, pChesses, net_points) != FRIEND)
		{
			if (net_points[possible_index.x][possible_index.y].x ==  (*shuai_iter)->GetPos().x
				&& net_points[possible_index.x][possible_index.y].y ==  (*shuai_iter)->GetPos().y)
				possible_move_points.push_back(possible_index);
			break;
		}
	}

	return possible_move_points;
}

bool CJiangChess::IsOutBound(CPoint point)
{
	bool rs;
	if (m_FontColor == c_BLACK_COLOR) rs = (point.x < 3 || point.x > 5 || point.y < 0 || point.y > 2);
	else rs = (point.x < 3 || point.x > 5 || point.y < 7 || point.y > 9);
	return rs;
}

CPaoChess::CPaoChess(CPoint pos, int r, CString font, COLORREF font_color, int id)
{
	m_Pos.x = pos.x;
	m_Pos.y = pos.y;
	m_iRadius = r;
	m_Font = font;
	m_FontColor = font_color;
	m_ID = id;
}

void CPaoChess::Draw(CDC* pDC)
{
	CBrush* oldBrush, myBrush;
	CPen* oldPen, myPen;

	myBrush.CreateSolidBrush(c_CHESS_COLOR);
	myPen.CreatePen(PS_SOLID, 2.5, c_BLACK_COLOR);

	oldBrush = pDC->SelectObject(&myBrush);
	oldPen = pDC->SelectObject(&myPen);

	CRect ExRect;
	CRect InterRect;
	ExRect.top = m_Pos.y - m_iRadius;
	ExRect.bottom = m_Pos.y + m_iRadius;
	ExRect.left = m_Pos.x - m_iRadius;
	ExRect.right = m_Pos.x + m_iRadius;

	InterRect.top = m_Pos.y - m_iRadius * 0.85;
	InterRect.bottom = m_Pos.y + m_iRadius * 0.85;
	InterRect.left = m_Pos.x - m_iRadius * 0.85;
	InterRect.right = m_Pos.x + m_iRadius * 0.85;

	pDC->Ellipse(ExRect);
	pDC->Ellipse(InterRect);
	pDC->SelectObject(oldBrush);
	pDC->SelectObject(oldPen);
	myPen.DeleteObject();
	myBrush.DeleteObject();

	CFont new_font;
	new_font.CreatePointFont(m_iRadius * 6, m_Font, pDC);
	CFont* default_font = pDC->SelectObject(&new_font);
	pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(m_FontColor);
	pDC->DrawText(CString("炮"), ExRect,
		DT_SINGLELINE | DT_CENTER | DT_VCENTER);
	pDC->SelectObject(default_font);
	new_font.DeleteObject();
}

std::vector<CPoint> CPaoChess::CreatePossibleGoalPoint(const CPoint &index, 
	const std::vector<std::unique_ptr<CChess>> &pChesses, 
	CPoint net_points[9][10])
{
	/**
	* seperate Pao's possible goal into 2 part
	* 1. which can be moved to directly
	* 2, which can be jump to 
	*/

	/* 1st part */
	std::vector<CPoint> possible_move_points;
	int i;
	for (i = index.x + 1; i <= 8; ++i)
	{
		CPoint possible_index(i, index.y);
		if (this->GetOccupyState(possible_index, pChesses, net_points) == EMPTY)
			possible_move_points.push_back(possible_index);
		else break;
	}
	for (i = index.x - 1; i >= 0; --i)
	{
		CPoint possible_index(i, index.y);
		if (this->GetOccupyState(possible_index, pChesses, net_points) == EMPTY)
			possible_move_points.push_back(possible_index);
		else break;
	}
	for (i = index.y + 1; i <= 9; ++i)
	{
		CPoint possible_index(index.x, i);
		if (this->GetOccupyState(possible_index, pChesses, net_points) == EMPTY)
			possible_move_points.push_back(possible_index);
		else break;
	}
	for (i = index.y - 1; i >= 0; --i)
	{
		CPoint possible_index(index.x, i);
		if (this->GetOccupyState(possible_index, pChesses, net_points) == EMPTY)
			possible_move_points.push_back(possible_index);
		else break;
	}

	/* 2rd part */
	CPoint temp_index;
	bool fire_flag;

	/* 4 directions */
	temp_index.x = index.x;
	temp_index.y = index.y;
	fire_flag = false;
	do {
		++temp_index.x;
		if (fire_flag)
		{
			if (this->GetOccupyState(temp_index, pChesses, net_points) == ENEMY)
			{
				possible_move_points.push_back(temp_index);
				break;
			}
			else if (this->GetOccupyState(temp_index, pChesses, net_points) == FRIEND) break;
		}
		if (this->GetOccupyState(temp_index, pChesses, net_points) != EMPTY) fire_flag = true;
	} while (temp_index.x < 8);

	temp_index.x = index.x;
	temp_index.y = index.y;
	fire_flag = false;
	do {
		--temp_index.x;
		if (fire_flag)
		{
			if (this->GetOccupyState(temp_index, pChesses, net_points) == ENEMY)
			{
				possible_move_points.push_back(temp_index);
				break;
			}
			else if (this->GetOccupyState(temp_index, pChesses, net_points) == FRIEND) break;
		}
		if (this->GetOccupyState(temp_index, pChesses, net_points) != EMPTY) fire_flag = true;
	} while (temp_index.x > 0);

	temp_index.x = index.x;
	temp_index.y = index.y;
	fire_flag = false;
	do {
		--temp_index.y;
		if (fire_flag)
		{
			if (this->GetOccupyState(temp_index, pChesses, net_points) == ENEMY)
			{
				possible_move_points.push_back(temp_index);
				break;
			}
			else if (this->GetOccupyState(temp_index, pChesses, net_points) == FRIEND) break;
		}
		if (this->GetOccupyState(temp_index, pChesses, net_points) != EMPTY) fire_flag = true;
	} while (temp_index.y > 0);

	temp_index.x = index.x;
	temp_index.y = index.y;
	fire_flag = false;
	do {
		++temp_index.y;
		if (fire_flag)
		{
			if (this->GetOccupyState(temp_index, pChesses, net_points) == ENEMY)
			{
				possible_move_points.push_back(temp_index);
				break;
			}
			else if (this->GetOccupyState(temp_index, pChesses, net_points) == FRIEND) break;
		}
		if (this->GetOccupyState(temp_index, pChesses, net_points) != EMPTY) fire_flag = true;
	} while (temp_index.y < 9);

	return possible_move_points;
}


CBinChess::CBinChess(CPoint pos, int r, CString font, COLORREF font_color, int id)
{
	m_Pos.x = pos.x;
	m_Pos.y = pos.y;
	m_iRadius = r;
	m_Font = font;
	m_FontColor = font_color;
	m_ID = id;
}

void CBinChess::Draw(CDC* pDC)
{
	CBrush* oldBrush, myBrush;
	CPen* oldPen, myPen;

	myBrush.CreateSolidBrush(c_CHESS_COLOR);
	myPen.CreatePen(PS_SOLID, 2.5, c_BLACK_COLOR);

	oldBrush = pDC->SelectObject(&myBrush);
	oldPen = pDC->SelectObject(&myPen);

	CRect ExRect;
	CRect InterRect;
	ExRect.top = m_Pos.y - m_iRadius;
	ExRect.bottom = m_Pos.y + m_iRadius;
	ExRect.left = m_Pos.x - m_iRadius;
	ExRect.right = m_Pos.x + m_iRadius;

	InterRect.top = m_Pos.y - m_iRadius * 0.85;
	InterRect.bottom = m_Pos.y + m_iRadius * 0.85;
	InterRect.left = m_Pos.x - m_iRadius * 0.85;
	InterRect.right = m_Pos.x + m_iRadius * 0.85;

	pDC->Ellipse(ExRect);
	pDC->Ellipse(InterRect);
	pDC->SelectObject(oldBrush);
	pDC->SelectObject(oldPen);
	myPen.DeleteObject();
	myBrush.DeleteObject();

	CFont new_font;
	new_font.CreatePointFont(m_iRadius * 6, m_Font, pDC);
	CFont* default_font = pDC->SelectObject(&new_font);
	pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(m_FontColor);
	pDC->DrawText(CString("兵"), ExRect,
		DT_SINGLELINE | DT_CENTER | DT_VCENTER);
	pDC->SelectObject(default_font);
	new_font.DeleteObject();
}

std::vector<CPoint> CBinChess::CreatePossibleGoalPoint(const CPoint &index, 
	const std::vector<std::unique_ptr<CChess>> &pChesses, 
	CPoint net_points[9][10])
{
	std::vector<CPoint> possible_move_points;
	CPoint temp_index;

	/**
	* different group, different strategy
	* attention: Bin is not allowed to go back in any situation
	*/

	/* black group */
	if (m_FontColor == c_BLACK_COLOR)
	{
		/* haven't passed river */
		if (index.y < 5)
		{
			temp_index.x = index.x;
			temp_index.y = index.y + 1;
			if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
				&& !this->IsOutBound(temp_index))
				possible_move_points.push_back(temp_index);
		}
		else // have passed river
		{
			/* 3 situation */
			temp_index.x = index.x + 1;
			temp_index.y = index.y;
			if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
				&& !this->IsOutBound(temp_index))
				possible_move_points.push_back(temp_index);

			temp_index.x = index.x - 1;
			temp_index.y = index.y;
			if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
				&& !this->IsOutBound(temp_index))
				possible_move_points.push_back(temp_index);

			temp_index.x = index.x;
			temp_index.y = index.y + 1;
			if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
				&& !this->IsOutBound(temp_index))
				possible_move_points.push_back(temp_index);
		}
	}
	/* red group */
	else 
	{
		/* haven't passed river */
		if (index.y > 4)
		{
			temp_index.x = index.x;
			temp_index.y = index.y - 1;
			if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
				&& !this->IsOutBound(temp_index))
				possible_move_points.push_back(temp_index);
		}
		else // have passed river
		{
			/* 3 situation */
			temp_index.x = index.x + 1;
			temp_index.y = index.y;
			if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
				&& !this->IsOutBound(temp_index))
				possible_move_points.push_back(temp_index);

			temp_index.x = index.x - 1;
			temp_index.y = index.y;
			if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
				&& !this->IsOutBound(temp_index))
				possible_move_points.push_back(temp_index);

			temp_index.x = index.x;
			temp_index.y = index.y - 1;
			if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
				&& !this->IsOutBound(temp_index))
				possible_move_points.push_back(temp_index);
		}
	}
	return possible_move_points;
}

CShuaiChess::CShuaiChess(CPoint pos, int r, CString font, COLORREF font_color, int id)
{
	m_Pos.x = pos.x;
	m_Pos.y = pos.y;
	m_iRadius = r;
	m_Font = font;
	m_FontColor = font_color;
	m_ID = id;
}

void CShuaiChess::Draw(CDC* pDC)
{
	CBrush* oldBrush, myBrush;
	CPen* oldPen, myPen;

	myBrush.CreateSolidBrush(c_CHESS_COLOR);
	myPen.CreatePen(PS_SOLID, 2.5, c_BLACK_COLOR);

	oldBrush = pDC->SelectObject(&myBrush);
	oldPen = pDC->SelectObject(&myPen);

	CRect ExRect;
	CRect InterRect;
	ExRect.top = m_Pos.y - m_iRadius;
	ExRect.bottom = m_Pos.y + m_iRadius;
	ExRect.left = m_Pos.x - m_iRadius;
	ExRect.right = m_Pos.x + m_iRadius;

	InterRect.top = m_Pos.y - m_iRadius * 0.85;
	InterRect.bottom = m_Pos.y + m_iRadius * 0.85;
	InterRect.left = m_Pos.x - m_iRadius * 0.85;
	InterRect.right = m_Pos.x + m_iRadius * 0.85;

	pDC->Ellipse(ExRect);
	pDC->Ellipse(InterRect);
	pDC->SelectObject(oldBrush);
	pDC->SelectObject(oldPen);
	myPen.DeleteObject();
	myBrush.DeleteObject();

	CFont new_font;
	new_font.CreatePointFont(m_iRadius * 6, m_Font, pDC);
	CFont* default_font = pDC->SelectObject(&new_font);
	pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(m_FontColor);
	pDC->DrawText(CString("帅"), ExRect,
		DT_SINGLELINE | DT_CENTER | DT_VCENTER);
	pDC->SelectObject(default_font);
	new_font.DeleteObject();
}

std::vector<CPoint> CShuaiChess::CreatePossibleGoalPoint(const CPoint& index, 
	const std::vector<std::unique_ptr<CChess>>& pChesses, 
	CPoint net_points[9][10])
{
	std::vector<CPoint> possible_move_points;
	CPoint temp_index;
	/* 4 situation */
	temp_index.x = index.x - 1;
	temp_index.y = index.y;
	if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
		&& !this->IsOutBound(temp_index))
		possible_move_points.push_back(temp_index);

	temp_index.x = index.x + 1;
	temp_index.y = index.y;
	if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
		&& !this->IsOutBound(temp_index))
		possible_move_points.push_back(temp_index);

	temp_index.x = index.x;
	temp_index.y = index.y - 1;
	if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
		&& !this->IsOutBound(temp_index))
		possible_move_points.push_back(temp_index);

	temp_index.x = index.x;
	temp_index.y = index.y + 1;
	if (this->GetOccupyState(temp_index, pChesses, net_points) != FRIEND
		&& !this->IsOutBound(temp_index))
		possible_move_points.push_back(temp_index);

	/* Shuai can directly kill the Jiang if no other object between them */
	auto it = pChesses.begin();
	auto jiang_iter = it;
	for (; it < pChesses.end(); ++it)
	{
		if ((*it)->m_Font == _T("将"))
		{
			jiang_iter = it;
			break;
		}
	}
	int i;
	for (i = index.x + 1; i <= 8; ++i)
	{
		CPoint possible_index(i, index.y);
		if (this->GetOccupyState(possible_index, pChesses, net_points) != FRIEND)
		{
			if (net_points[possible_index.x][possible_index.y].x == (*jiang_iter)->GetPos().x
				&& net_points[possible_index.x][possible_index.y].y ==  (*jiang_iter)->GetPos().y)
				possible_move_points.push_back(possible_index);
			break;
		}
	}
	for (i = index.x - 1; i >= 0; --i)
	{
		CPoint possible_index(i, index.y);
		if (this->GetOccupyState(possible_index, pChesses, net_points) != FRIEND)
		{
			if (net_points[possible_index.x][possible_index.y].x ==  (*jiang_iter)->GetPos().x
				&& net_points[possible_index.x][possible_index.y].y ==  (*jiang_iter)->GetPos().y)
				possible_move_points.push_back(possible_index);
			break;
		}
	}
	for (i = index.y + 1; i <= 9; ++i)
	{
		CPoint possible_index(index.x, i);
		if (this->GetOccupyState(possible_index, pChesses, net_points) != FRIEND)
		{
			if (net_points[possible_index.x][possible_index.y].x ==  (*jiang_iter)->GetPos().x
				&& net_points[possible_index.x][possible_index.y].y ==  (*jiang_iter)->GetPos().y)
				possible_move_points.push_back(possible_index);
			break;
		}
	}
	for (i = index.y - 1; i >= 0; --i)
	{
		CPoint possible_index(index.x, i);
		if (this->GetOccupyState(possible_index, pChesses, net_points) != FRIEND)
		{
			if (net_points[possible_index.x][possible_index.y].x ==  (*jiang_iter)->GetPos().x
				&& net_points[possible_index.x][possible_index.y].y ==  (*jiang_iter)->GetPos().y)
				possible_move_points.push_back(possible_index);
			break;
		}
	}

	return possible_move_points;
}

bool CShuaiChess::IsOutBound(CPoint point)
{
	bool rs;
	if (m_FontColor == c_BLACK_COLOR) rs = (point.x < 3 || point.x > 5 || point.y < 0 || point.y > 2);
	else rs = (point.x < 3 || point.x > 5 || point.y < 7 || point.y > 9);
	return rs;
}
