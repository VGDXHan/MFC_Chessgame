#include "pch.h"
#include "CChessboard.h"

CChessboard::CChessboard()
{
	
}

void CChessboard::GetParams(const CChessBoardParams &cbp)
{
	if (cbp.m_iMaxSideLength > 50 && cbp.m_iMaxSideLength < 801)
	{
		m_ChessBoardParams.m_iMaxSideLength = cbp.m_iMaxSideLength;
	}
	m_ChessBoardParams.m_iMaxMinutes = cbp.m_iMaxMinutes;
	m_ChessBoardParams.m_iMaxSeconds = cbp.m_iMaxSeconds;
	m_ChessBoardParams.m_isAllowRetract = cbp.m_isAllowRetract;
	m_ChessBoardParams.m_iIsLimtTime = cbp.m_iIsLimtTime;
	m_ChessBoardParams.m_ChessFont = cbp.m_ChessFont;
}

void CChessboard::CalcPos()
{
	if (m_PlayMode != REPLAY_MAP)
	{
		SYSTEMTIME st;
		GetLocalTime(&st);
		m_strTime.Format(_T("%d-%d-%d-%d-%d-%d"), st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);

		m_AutoPlayFile.open(_T("./replay_map/") + m_strTime + _T(".txt"), std::ios::out | std::ios::app);
		if (!m_AutoPlayFile.is_open()) return;
		std::string font = CT2A(m_ChessBoardParams.m_ChessFont.GetString());
		m_AutoPlayFile << font << "\n"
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
	}
	m_AutoPlayFile.close();

	m_BoardBound.top = (c_MAX_Y / 2) - m_ChessBoardParams.m_iMaxSideLength / 2;
	m_BoardBound.bottom = (c_MAX_Y / 2) + m_ChessBoardParams.m_iMaxSideLength / 2;
	m_BoardBound.left = (c_MAX_X / 2) - m_ChessBoardParams.m_iMaxSideLength / 2;
	m_BoardBound.right = (c_MAX_X / 2) + m_ChessBoardParams.m_iMaxSideLength / 2;

	m_Net.left = m_BoardBound.left + m_ChessBoardParams.m_iMaxSideLength * 0.08;
	m_Net.right = m_BoardBound.right - m_ChessBoardParams.m_iMaxSideLength * 0.08;
	m_iXSideLen = (m_Net.right - m_Net.left) / 8;
	m_Net.top = m_BoardBound.top + m_ChessBoardParams.m_iMaxSideLength * 0.05;
	m_Net.bottom = m_BoardBound.bottom - m_ChessBoardParams.m_iMaxSideLength * 0.05;
	m_iYSideLen = (m_Net.bottom - m_Net.top) / 9;

	for (int i = 0; i < 9; ++i)
	{
		int y = i * m_iYSideLen + m_Net.top;
		m_NetHorizonLeftPoints.push_back(CPoint(m_Net.left, y));
		m_NetHorizonRightPoints.push_back(CPoint(m_Net.right, y));
	}
	m_NetHorizonLeftPoints.push_back(CPoint(m_Net.left, m_Net.bottom));
	m_NetHorizonRightPoints.push_back(CPoint(m_Net.right, m_Net.bottom));

	for (int i = 0; i < 8; ++i)
	{
		int x = i * m_iXSideLen + m_Net.left;
		m_NetVerticalTopPoints.push_back(CPoint(x, m_Net.top));
		m_NetVerticalBottomPoints.push_back(CPoint(x, m_Net.bottom));
	}
	m_NetVerticalTopPoints.push_back(CPoint(m_Net.right, m_Net.top));
	m_NetVerticalBottomPoints.push_back(CPoint(m_Net.right, m_Net.bottom));

	m_River.top = m_NetHorizonLeftPoints[4].y + 2;
	m_River.left = m_NetHorizonLeftPoints[4].x + 2;
	m_River.right = m_NetHorizonRightPoints[5].x - 2;
	m_River.bottom = m_NetHorizonRightPoints[5].y - 2;

	m_ChuHeFont.left = m_NetVerticalTopPoints[1].x;
	m_ChuHeFont.top = m_NetHorizonLeftPoints[4].y;
	m_ChuHeFont.right = m_NetVerticalTopPoints[3].x;
	m_ChuHeFont.bottom = m_NetHorizonLeftPoints[5].y;

	m_HanJieFont.left = m_NetVerticalTopPoints[5].x;
	m_HanJieFont.right = m_NetVerticalTopPoints[7].x;
	m_HanJieFont.top = m_NetHorizonLeftPoints[4].y;
	m_HanJieFont.bottom = m_NetHorizonLeftPoints[5].y;

	for (int i = 0; i < 9; ++i)
	{
		for (int j = 0; j < 10; ++j)
		{
			m_NetPoints[i][j] = CPoint(m_Net.left + m_iXSideLen * i, m_Net.top + m_iYSideLen * j);
		}
	}

	if (m_PlayMode == CREATE_MAP || m_PlayMode == REPLAY_MAP)
	{
		/* 黑方第一排 */
		m_pChesses.push_back(std::make_unique<CCheChess>(m_NetPoints[0][0], m_iYSideLen / 2.3, m_ChessBoardParams.m_ChessFont, c_BLACK_COLOR, 0));
		m_pChesses.push_back(std::make_unique<CMaChess>(m_NetPoints[1][0], m_iYSideLen / 2.3, m_ChessBoardParams.m_ChessFont, c_BLACK_COLOR, 1));
		m_pChesses.push_back(std::make_unique<CXiangChess>(m_NetPoints[2][0], m_iYSideLen / 2.3, m_ChessBoardParams.m_ChessFont, c_BLACK_COLOR, 2));
		m_pChesses.push_back(std::make_unique<CShiChess>(m_NetPoints[3][0], m_iYSideLen / 2.3, m_ChessBoardParams.m_ChessFont, c_BLACK_COLOR, 3));
		m_pChesses.push_back(std::make_unique<CJiangChess>(m_NetPoints[4][0], m_iYSideLen / 2.3, m_ChessBoardParams.m_ChessFont, c_BLACK_COLOR, 4));
		m_pChesses.push_back(std::make_unique<CShiChess>(m_NetPoints[5][0], m_iYSideLen / 2.3, m_ChessBoardParams.m_ChessFont, c_BLACK_COLOR, 5));
		m_pChesses.push_back(std::make_unique<CXiangChess>(m_NetPoints[6][0], m_iYSideLen / 2.3, m_ChessBoardParams.m_ChessFont, c_BLACK_COLOR, 6));
		m_pChesses.push_back(std::make_unique<CMaChess>(m_NetPoints[7][0], m_iYSideLen / 2.3, m_ChessBoardParams.m_ChessFont, c_BLACK_COLOR, 7));
		m_pChesses.push_back(std::make_unique<CCheChess>(m_NetPoints[8][0], m_iYSideLen / 2.3, m_ChessBoardParams.m_ChessFont, c_BLACK_COLOR, 8));

		/* 黑方两个炮 */
		m_pChesses.push_back(std::make_unique<CPaoChess>(m_NetPoints[1][2], m_iYSideLen / 2.3, m_ChessBoardParams.m_ChessFont, c_BLACK_COLOR, 9));
		m_pChesses.push_back(std::make_unique<CPaoChess>(m_NetPoints[7][2], m_iYSideLen / 2.3, m_ChessBoardParams.m_ChessFont, c_BLACK_COLOR, 10));

		/* 黑方五个兵 */
		for (int i = 0; i < 5; ++i)
			m_pChesses.push_back(std::make_unique<CBinChess>(m_NetPoints[0 + i * 2][3], m_iYSideLen / 2.3, m_ChessBoardParams.m_ChessFont, c_BLACK_COLOR, 11 + i));

		/* 红方第一排 */
		m_pChesses.push_back(std::make_unique<CCheChess>(m_NetPoints[0][9], m_iYSideLen / 2.3, m_ChessBoardParams.m_ChessFont, c_RED_COLOR, 16));
		m_pChesses.push_back(std::make_unique<CMaChess>(m_NetPoints[1][9], m_iYSideLen / 2.3, m_ChessBoardParams.m_ChessFont, c_RED_COLOR, 17));
		m_pChesses.push_back(std::make_unique<CXiangChess>(m_NetPoints[2][9], m_iYSideLen / 2.3, m_ChessBoardParams.m_ChessFont, c_RED_COLOR, 18));
		m_pChesses.push_back(std::make_unique<CShiChess>(m_NetPoints[3][9], m_iYSideLen / 2.3, m_ChessBoardParams.m_ChessFont, c_RED_COLOR, 19));
		m_pChesses.push_back(std::make_unique<CShuaiChess>(m_NetPoints[4][9], m_iYSideLen / 2.3, m_ChessBoardParams.m_ChessFont, c_RED_COLOR, 20));
		m_pChesses.push_back(std::make_unique<CShiChess>(m_NetPoints[5][9], m_iYSideLen / 2.3, m_ChessBoardParams.m_ChessFont, c_RED_COLOR, 21));
		m_pChesses.push_back(std::make_unique<CXiangChess>(m_NetPoints[6][9], m_iYSideLen / 2.3, m_ChessBoardParams.m_ChessFont, c_RED_COLOR, 22));
		m_pChesses.push_back(std::make_unique<CMaChess>(m_NetPoints[7][9], m_iYSideLen / 2.3, m_ChessBoardParams.m_ChessFont, c_RED_COLOR, 23));
		m_pChesses.push_back(std::make_unique<CCheChess>(m_NetPoints[8][9], m_iYSideLen / 2.3, m_ChessBoardParams.m_ChessFont, c_RED_COLOR, 24));

		/* 宏方两个炮 */
		m_pChesses.push_back(std::make_unique<CPaoChess>(m_NetPoints[1][7], m_iYSideLen / 2.3, m_ChessBoardParams.m_ChessFont, c_RED_COLOR, 25));
		m_pChesses.push_back(std::make_unique<CPaoChess>(m_NetPoints[7][7], m_iYSideLen / 2.3, m_ChessBoardParams.m_ChessFont, c_RED_COLOR, 26));

		/* 红方五个兵 */
		for (int i = 0; i < 5; ++i)
			m_pChesses.push_back(std::make_unique<CBinChess>(m_NetPoints[0 + i * 2][6], m_iYSideLen / 2.3, m_ChessBoardParams.m_ChessFont, c_RED_COLOR, 27 + i));
	}
	else if (m_PlayMode == READ_MAP)
	{
		for (auto it = m_MapReadInfo.begin(); it != m_MapReadInfo.end(); ++it)
		{
			this->createChessFromId(it->first, it->second, m_ChessBoardParams.m_ChessFont);
		}
	}
}

void CChessboard::DrawBackground(CDC* pDC)
{
	CBrush* oldBrush, myBrush;
	CPen* oldPen, myPen;

	myBrush.CreateSolidBrush(c_CHESSBOARD_BACKGROUD_COLOR);
	myPen.CreatePen(PS_SOLID, 2, c_CHESSBOARD_BACKGROUD_COLOR);

	oldBrush = pDC->SelectObject(&myBrush);
	oldPen = pDC->SelectObject(&myPen);

	pDC->Rectangle(m_BoardBound);

	pDC->SelectObject(oldBrush);
	pDC->SelectObject(oldPen);

	myPen.DeleteObject();
	myBrush.DeleteObject();
}

void CChessboard::DrawLine(CDC* pDC, CPoint start, CPoint end)
{
	CBrush* oldBrush, myBrush;
	CPen* oldPen, myPen;

	myBrush.CreateSolidBrush(c_NET_COLOR);
	myPen.CreatePen(PS_SOLID, 2, c_NET_COLOR);

	oldBrush = pDC->SelectObject(&myBrush);
	oldPen = pDC->SelectObject(&myPen);

	pDC->MoveTo(start);
	pDC->LineTo(end);

	pDC->SelectObject(oldBrush);
	pDC->SelectObject(oldPen);

	myPen.DeleteObject();
	myBrush.DeleteObject();
}

void CChessboard::DrawHorizonLine(CDC* pDC)
{
	for (int i = 0; i < 10; ++i)
	{
		this->DrawLine(pDC, m_NetHorizonLeftPoints[i], m_NetHorizonRightPoints[i]);
	}
}

void CChessboard::DrawVerticalLine(CDC* pDC)
{
	for (int i = 0; i < 9; ++i)
	{
		this->DrawLine(pDC, m_NetVerticalTopPoints[i], m_NetVerticalBottomPoints[i]);
	}
}

void CChessboard::DrawDiagonalLine(CDC* pDC)
{
	/* black */
	DrawLine(pDC, m_NetPoints[3][0], m_NetPoints[4][1]);
	DrawLine(pDC, m_NetPoints[5][0], m_NetPoints[4][1]);
	DrawLine(pDC, m_NetPoints[3][2], m_NetPoints[4][1]);
	DrawLine(pDC, m_NetPoints[5][2], m_NetPoints[4][1]);

	/* red */
	DrawLine(pDC, m_NetPoints[3][9], m_NetPoints[4][8]);
	DrawLine(pDC, m_NetPoints[5][9], m_NetPoints[4][8]);
	DrawLine(pDC, m_NetPoints[3][7], m_NetPoints[4][8]);
	DrawLine(pDC, m_NetPoints[5][7], m_NetPoints[4][8]);

}

void CChessboard::DrawRiver(CDC* pDC)
{
	CBrush* oldBrush, myBrush;
	CPen* oldPen, myPen;

	myBrush.CreateSolidBrush(c_CHESSBOARD_BACKGROUD_COLOR);
	myPen.CreatePen(PS_SOLID, 2, c_CHESSBOARD_BACKGROUD_COLOR);

	oldBrush = pDC->SelectObject(&myBrush);
	oldPen = pDC->SelectObject(&myPen);

	pDC->Rectangle(m_River);

	pDC->SelectObject(oldBrush);
	pDC->SelectObject(oldPen);

	myPen.DeleteObject();
	myBrush.DeleteObject();
}

void CChessboard::DrawNet(CDC* pDC)
{
	DrawHorizonLine(pDC);
	DrawVerticalLine(pDC);
	DrawDiagonalLine(pDC);
	DrawRiver(pDC);
}

void CChessboard::DrawBoardText(CDC* pDC)
{
	CFont new_font;	

	new_font.CreatePointFont(m_iXSideLen * 2.5, m_ChessBoardParams.m_ChessFont, pDC);

	CFont* default_font = pDC->SelectObject(&new_font);

	pDC->SetBkMode(TRANSPARENT);

	pDC->SetTextColor(RGB(0, 0, 0));

	pDC->DrawText(CString("楚河"), m_ChuHeFont,
		DT_SINGLELINE | DT_CENTER | DT_VCENTER);
	pDC->DrawText(CString("汉界"), m_HanJieFont,
		DT_SINGLELINE | DT_CENTER | DT_VCENTER);

	pDC->SelectObject(default_font);

	new_font.DeleteObject();
}

void CChessboard::DrawChessBoard(CDC* pDC)
{
	DrawBackground(pDC);
	DrawNet(pDC);
	DrawBoardText(pDC);
}

void CChessboard::DrawChesses(CDC* pDC)
{
	for (auto it = m_pChesses.begin(); it < m_pChesses.end(); ++it)
		(*it)->Draw(pDC);
}

bool CChessboard::IsSamePoint(CPoint now, CPoint click)
{
	return (((now.x - click.x) * (now.x - click.x) + (now.y - click.y) * (now.y - click.y)) < m_ChessBoardParams.m_iMaxSideLength);
}

void CChessboard::SearchPossibleGoalPoints(CPoint click)
{
	m_bIsSelect = false;
	for (auto it = m_pChesses.begin(); it < m_pChesses.end(); ++it)
	{
		CPoint chess_pos = (*it)->GetPos();
		if (IsSamePoint(chess_pos, click))
		{
			PlaySound(_T("select.wav"), NULL, SND_ALIAS | SND_ASYNC);
			if (m_TermState == BLACK_TERM && (*it)->GetID() > 15) return;
			if (m_TermState == RED_TERM && (*it)->GetID() < 16) return;
			m_bIsSelect = true;
			m_PointSelect = chess_pos;
			m_PointSelectID = (*it)->GetID();
			m_SelectChessIt = it;
			m_PointSelectIndex = PosToIndex(m_PointSelect);
			std::vector<CPoint> temp_possible_points = (*it)->CreatePossibleGoalPoint(m_PointSelectIndex, m_pChesses, m_NetPoints);
			for (auto it = temp_possible_points.begin(); it < temp_possible_points.end(); ++it)
				m_PosssibleMovePoints.push_back((*it));
			break;
		}
	}
}

void CChessboard::RefreshBoard(CDC* pDC)
{
	this->DrawChessBoard(pDC);
	this->DrawChesses(pDC);
	this->DrawPossibleGoalPoints(pDC);
}

CPoint CChessboard::PosToIndex(CPoint pos)
{
	for (int i = 0; i < 9; ++i)
	{
		for (int j = 0; j < 10; ++j)
		{
			if (pos.x == m_NetPoints[i][j].x && pos.y == m_NetPoints[i][j].y)
			{
				CPoint index(i, j);
				return index;
			}
		}
	}
}

void CChessboard::DrawPossibleGoalPoints(CDC *pDC)
{
	CBrush* oldBrush, myBrush;
	CPen* oldPen, myPen;

	myBrush.CreateSolidBrush(c_RED_COLOR);
	myPen.CreatePen(PS_SOLID, 2, c_RED_COLOR);

	oldBrush = pDC->SelectObject(&myBrush);
	oldPen = pDC->SelectObject(&myPen);

	CRect rect;
	int r = m_ChessBoardParams.m_iMaxSideLength / 100;
	for (auto it = m_PosssibleMovePoints.begin(); it < m_PosssibleMovePoints.end(); ++it)
	{
		CPoint point = m_NetPoints[it->x][it->y];
		rect.top = point.y - r;
		rect.bottom = point.y + r;
		rect.left = point.x - r;
		rect.right = point.x + r;
		pDC->Ellipse(rect);
	}
	
	pDC->SelectObject(oldBrush);
	pDC->SelectObject(oldPen);

	myPen.DeleteObject();
	myBrush.DeleteObject();
}

bool CChessboard::IsGameBegin()
{
	return m_bIsBegin;
}

void CChessboard::BeginGame()
{
	m_bIsBegin = true;
}

CPoint CChessboard::GetSelectPoint()
{
	return m_PointSelect;
}

void CChessboard::ClearPossibleGoalPoints()
{
	m_PosssibleMovePoints.clear();
}

void CChessboard::SetGoalPoint(CPoint click)
{
	m_bIsSetGoal = false;
	for (auto possible_points_it = m_PosssibleMovePoints.begin(); possible_points_it < m_PosssibleMovePoints.end(); ++possible_points_it)
	{
		if (this->IsSamePoint(m_NetPoints[possible_points_it->x][possible_points_it->y], click))
		{
			m_bIsSetGoal = true;
			for (auto chess_it = m_pChesses.begin(); chess_it < m_pChesses.end(); ++chess_it)
			{
				if ((*chess_it)->GetPos().x == m_PointSelect.x && (*chess_it)->GetPos().y == m_PointSelect.y)
				{
					m_MovingChessID = (*chess_it)->GetID();
				}
			}
			m_GoalPointIndex.x = possible_points_it->x;
			m_GoalPointIndex.y = possible_points_it->y;
			m_GoalPoint = m_NetPoints[possible_points_it->x][possible_points_it->y];
			break;
		}
	}
}

bool CChessboard::IsSelect()
{
	return m_bIsSelect;
}

bool CChessboard::IsSetGoal()
{
	return m_bIsSetGoal;
}

void CChessboard::CancleGoal()
{
	m_bIsSetGoal = false;
}

void CChessboard::CancleSelect()
{
	m_bIsSelect = false;
}

void CChessboard::SwichTerm()
{
	if (m_TermState == BLACK_TERM)
	{
		m_TermState = RED_TERM;
		PlaySound(_T("red_term.WAV"), NULL, SND_ALIAS | SND_ASYNC);
	}
	else
	{
		PlaySound(_T("black_term.WAV"), NULL, SND_ALIAS | SND_ASYNC);
		m_TermState = BLACK_TERM;
	}

	m_IsRefreshPlayerTime = false;
	ClearPossibleGoalPoints();
}

int CChessboard::GetTermState()
{
	return m_TermState;
}

void CChessboard::SetGameResult(int rs)
{
	if (!m_bIsSetResult)
	{
		m_GameResult = rs;

		COleVariant account_field_value, password_field_value;
		COleVariant win_times_value, failed_times_value;
		CString accout_str, password_str, name_str;
		int	win_times, fail_times;
		CString win_time_str, fail_time_str;
		m_PlayerDB = new CDaoDatabase(NULL);
		m_PlayerDB->Open(_T("./PlayerInfo.mdb"), 0, 0, _T(""));
		m_PlayersTb = new CDaoRecordset(m_PlayerDB);
		m_PlayersTb->Open(dbOpenDynaset, _T("select * from PlayerInfo"));

		m_PlayersTb->MoveFirst();
		while (!m_PlayersTb->IsEOF())
		{
			m_PlayersTb->GetFieldValue(_T("账号"), account_field_value);
			accout_str = account_field_value.bstrVal;
			m_PlayersTb->GetFieldValue(_T("密码"), password_field_value);
			password_str = password_field_value.bstrVal;
			if (accout_str == m_Player1Info.Account && password_str == m_Player1Info.Password)
			{
				m_PlayersTb->GetFieldValue(_T("胜利场数"), win_times_value);
				m_PlayersTb->GetFieldValue(_T("失败场数"), failed_times_value);
				win_times = win_times_value.intVal;
				fail_times = failed_times_value.intVal;
				if (rs == RED_WIN)
				{
					++win_times;
					m_PlayersTb->Edit();
					m_PlayersTb->SetFieldValue(_T("胜利场数"), (LONG)win_times);
					m_PlayersTb->Update();
				}
				else
				{
					++fail_times;
					m_PlayersTb->Edit();
					m_PlayersTb->SetFieldValue(_T("失败场数"), (LONG)fail_times);
					m_PlayersTb->Update();
				}
				break;
			}
			m_PlayersTb->MoveNext();
		}

		m_PlayersTb->MoveFirst();
		while (!m_PlayersTb->IsEOF())
		{
			m_PlayersTb->GetFieldValue(_T("账号"), account_field_value);
			accout_str = account_field_value.bstrVal;
			m_PlayersTb->GetFieldValue(_T("密码"), password_field_value);
			password_str = password_field_value.bstrVal;
			if (accout_str == m_Player2Info.Account && password_str == m_Player2Info.Password)
			{
				m_PlayersTb->GetFieldValue(_T("胜利场数"), win_times_value);
				m_PlayersTb->GetFieldValue(_T("失败场数"), failed_times_value);
				win_times = win_times_value.intVal;
				fail_times = failed_times_value.intVal;
				if (rs == BLACK_WIN)
				{
					++win_times;
					m_PlayersTb->Edit();
					m_PlayersTb->SetFieldValue(_T("胜利场数"), (LONG)win_times);
					m_PlayersTb->Update();
				}
				else
				{
					++fail_times;
					m_PlayersTb->Edit();
					m_PlayersTb->SetFieldValue(_T("失败场数"), (LONG)fail_times);
					m_PlayersTb->Update();
				}
				break;
			}
			m_PlayersTb->MoveNext();
		}

		m_PlayerDB->Close();
		m_bIsSetResult = true;
	}
}

int CChessboard::GetGameResult()
{
	return m_GameResult;
}

bool CChessboard::GetRefreshPlayerTimeFlag()
{
	return m_IsRefreshPlayerTime;
}

void CChessboard::SetRefreshPlayerTimeFlag(bool state)
{
	m_IsRefreshPlayerTime = state;
}

void CChessboard::ResetChessBoard()
{
	m_pChesses.clear();
	m_NetHorizonLeftPoints.clear();
	m_NetHorizonRightPoints.clear();
	m_NetVerticalTopPoints.clear();
	m_NetVerticalBottomPoints.clear();
	m_PosssibleMovePoints.clear();

	m_bIsBegin = false;
	m_bIsSelect = false;
	m_bIsSetGoal = false;
	m_TermState = RED_TERM;
	m_GameResult = NO_RESULT;
	m_IsRefreshPlayerTime = true;
	m_bIsReplayFinish = false;
	m_bIsSetResult = false;

	m_BlackReleaseRetractTimes = 3;
	m_RedReleaseRetractTimes = 3;
}

void CChessboard::RetractChess()
{
	auto last_step = m_stStorageStep.top();
	m_stStorageStep.pop();

	for (auto it = m_pChesses.begin(); it < m_pChesses.end(); ++it)
	{
		if ((*it)->GetID() == last_step.m_nOldChessId)
		{
			(*it)->SetPos(last_step.m_OldChessPoint);
			break;
		}
	}
	if (last_step.m_bIsEat)
	{
		int id = last_step.m_ChessBeEatId;
		CPoint point = last_step.m_ChessBeEat;
		CString font = m_ChessBoardParams.m_ChessFont;
		this->createChessFromId(id, point, font);
	}
}

int CChessboard::GetBlackReleasedRetractTime()
{
	return m_BlackReleaseRetractTimes;
}

int CChessboard::GetRedReleasedRetractTime()
{
	return m_RedReleaseRetractTimes;
}

void CChessboard::DecreaseBlackReleaseRetractTime()
{
	--m_BlackReleaseRetractTimes;
}

void CChessboard::DecreaseRedReleaseRetractTime()
{
	--m_RedReleaseRetractTimes;
}

bool CChessboard::IsRetractStackEmpty()
{
	return m_stStorageStep.empty();
}

void CChessboard::SetMapSaveInfo()
{
	for (auto it = m_pChesses.begin(); it < m_pChesses.end(); ++it)
	{
		m_MapSaveInfo[(*it)->GetID()] = (*it)->GetPos();
	}
}

std::map<int, CPoint> CChessboard::GetMapSaveInfo()
{
	return m_MapSaveInfo;
}

void CChessboard::createChessFromId(int id, CPoint point, CString font)
{
	if (id == 0 || id == 8)
		m_pChesses.push_back(std::make_unique<CCheChess>(point, m_iYSideLen / 2.3, font, c_BLACK_COLOR, id));
	else if (id == 16 || id == 24)
		m_pChesses.push_back(std::make_unique<CCheChess>(point, m_iYSideLen / 2.3, font, c_RED_COLOR, id));

	else if (id == 1 || id == 7)
		m_pChesses.push_back(std::make_unique<CMaChess>(point, m_iYSideLen / 2.3, font, c_BLACK_COLOR, id));
	else if (id == 17 || id == 23)
		m_pChesses.push_back(std::make_unique<CMaChess>(point, m_iYSideLen / 2.3, font, c_RED_COLOR, id));

	else if (id == 2 || id == 6)
		m_pChesses.push_back(std::make_unique<CXiangChess>(point, m_iYSideLen / 2.3, font, c_BLACK_COLOR, id));
	else if (id == 18 || id == 22)
		m_pChesses.push_back(std::make_unique<CXiangChess>(point, m_iYSideLen / 2.3, font, c_RED_COLOR, id));

	else if (id == 3 || id == 5)
		m_pChesses.push_back(std::make_unique<CShiChess>(point, m_iYSideLen / 2.3, font, c_BLACK_COLOR, id));
	else if (id == 19 || id == 21)
		m_pChesses.push_back(std::make_unique<CShiChess>(point, m_iYSideLen / 2.3, font, c_RED_COLOR, id));

	else if (id == 4)
		m_pChesses.push_back(std::make_unique<CJiangChess>(point, m_iYSideLen / 2.3, font, c_BLACK_COLOR, id));
	else if (id == 20)
		m_pChesses.push_back(std::make_unique<CShuaiChess>(point, m_iYSideLen / 2.3, font, c_RED_COLOR, id));

	else if (id == 9 || id == 10)
		m_pChesses.push_back(std::make_unique<CPaoChess>(point, m_iYSideLen / 2.3, font, c_BLACK_COLOR, id));
	else if (id == 25 || id == 26)
		m_pChesses.push_back(std::make_unique<CPaoChess>(point, m_iYSideLen / 2.3, font, c_RED_COLOR, id));

	else if (id == 11 || id == 12 || id == 13 || id == 14 || id == 15)
		m_pChesses.push_back(std::make_unique<CBinChess>(point, m_iYSideLen / 2.3, font, c_BLACK_COLOR, id));
	else if (id == 27 || id == 28 || id == 29 || id == 30 || id == 31)
		m_pChesses.push_back(std::make_unique<CBinChess>(point, m_iYSideLen / 2.3, font, c_RED_COLOR, id));
}

void CChessboard::SetReadMapMode()
{
	m_PlayMode = READ_MAP;
}

void CChessboard::SetCreateMapMode()
{
	m_PlayMode = CREATE_MAP;
}

void CChessboard::SetReplayMode()
{
	m_PlayMode = REPLAY_MAP;
}

void CChessboard::SetMap(std::map<int, CPoint> id_pos)
{
	m_MapReadInfo = id_pos;
}

int CChessboard::GetPlayMode()
{
	return m_PlayMode;
}

void CChessboard::SetSteps(std::queue<ChessesStepsStruct> steps)
{
	m_ChessesSteps = steps;
	if (!m_ChessesSteps.empty())
	{
		m_AutoReplayStep = m_ChessesSteps.front();
		m_ChessesSteps.pop();
	}
}

void CChessboard::AutoReplay()
{
	if (m_bIsReplayFinish) return;

	if (m_ChessesSteps.empty())
	{
		m_bIsReplayFinish = true;
		return;
	}

	m_bIsSetGoal = true;
	m_MovingChessID = m_AutoReplayStep.m_Id;
	m_GoalPoint = m_AutoReplayStep.m_GooalPoint;

	for (auto select_it = m_pChesses.begin(); select_it != m_pChesses.end(); ++select_it)
	{
		if (m_MovingChessID == (*select_it)->GetID())
		{
			m_SelectChessIt = select_it;
			m_PointSelect = (*select_it)->GetPos();
			break;
		}
	}
	
	m_AutoReplayStep = m_ChessesSteps.front();
	m_ChessesSteps.pop();

}

bool CChessboard::IsAutoPlayFinished()
{
	return m_bIsReplayFinish;
}

void CChessboard::GetPlayer1Info(CPlayerInfoStruct info)
{
	m_Player1Info = info;
}

void CChessboard::GetPlayer2Info(CPlayerInfoStruct info)
{
	m_Player2Info = info;
}

void CChessboard::SetStepInfo(int id, CPoint init_point, CPoint end_point)
{
	const std::string num_to_char[] = { "一", "二", "三", "四", "五", "六", "七", "八", "九" };

	int side, init_x, init_y, end_x, end_y;
	CString str_init_x, str_end, str_name, str_action;

	GetNameFromId(id, side, str_name); // 确定棋子名和颜色

	/* 确定动作词 */
	if (init_point.y - end_point.y != 0) // 沿纵轴动的情况
	{
		/* 对于不同方进退有不同的描述 */
		if (init_point.y - end_point.y > 0)
		{
			if (side == RED)str_action = _T("进");
			else str_action = _T("退");
		}
		else 
		{
			if (side == RED)str_action = _T("退");
			else str_action = _T("进");
		}
	}
	else str_action = _T("平"); // 沿横轴动的情况
	
	/* 获取起始纵轴与结束纵轴 */
	init_x = init_point.x;
	init_y = init_point.y;
	end_x = end_point.x;
	end_y = end_point.y;
	if (side == RED)
	{
		str_init_x = num_to_char[init_x].c_str();
		if (init_point.x - end_point.x != 0) str_end = num_to_char[end_x].c_str();
		else str_end = num_to_char[abs(end_y - init_y) - 1].c_str();
	}
	else
	{
		str_init_x.Format(_T("%d"), init_x + 1);
		if (init_point.x - end_point.x != 0) str_end.Format(_T("%d"), end_x + 1);
		else str_end.Format(_T("%d"), abs(end_y - init_y));
	}

	m_strHistoryInfo += _T("\r\n") + str_name + str_init_x + str_action + str_end;
}

void CChessboard::GetNameFromId(int id, int& side, CString& name)
{
	if (id == 0 || id == 8)
	{
		name = _T("车");
		side = BLACK;
	}
	else if (id == 16 || id == 24)
	{
		name = _T("车");
		side = RED;
	}
	else if (id == 1 || id == 7)
	{
		name = _T("马");
		side = BLACK;
	}
	else if (id == 17 || id == 23)
	{
		name = _T("马");
		side = RED;
	}
	else if (id == 2 || id == 6)
	{
		name = _T("象");
		side = BLACK;
	}
	else if (id == 18 || id == 22)
	{
		name = _T("象");
		side = RED;
	}
	else if (id == 3 || id == 5)
	{
		name = _T("士");
		side = BLACK;
	}
	else if (id == 19 || id == 21)
	{
		name = _T("士");
		side = RED;
	}
	else if (id == 4)
	{
		name = _T("将");
		side = BLACK;
	}
	else if (id == 20)
	{
		name = _T("帅");
		side = RED;
	}
	else if (id == 9 || id == 10)
	{
		name = _T("炮");
		side = BLACK;
	}
	else if (id == 25 || id == 26)
	{
		name = _T("炮");
		side = RED;
	}
	else if (id == 11 || id == 12 || id == 13 || id == 14 || id == 15)
	{
		name = _T("兵");
		side = BLACK;
	}
	else if (id == 27 || id == 28 || id == 29 || id == 30 || id == 31)
	{
		name = _T("兵");
		side = RED;
	}
}

CString CChessboard::GetStepInfo()
{
	return m_strHistoryInfo;
}

void CChessboard::MoveChess(CDC *pDC)
{
	std::string file_path;
	int x_err = (m_GoalPoint.x - m_PointSelect.x) / 5;
	int y_err = (m_GoalPoint.y - m_PointSelect.y) / 5;

	if (!this->IsSamePoint(m_GoalPoint, (*m_SelectChessIt)->GetPos()))
	{
		(*m_SelectChessIt)->SetPos(
			(*m_SelectChessIt)->GetPos().x + x_err,
			(*m_SelectChessIt)->GetPos().y + y_err);
	}
	else
	{
		this->SetStepInfo(m_MovingChessID, m_PointSelectIndex, m_GoalPointIndex);
		CStorageStepStruct temp_storage_step;
		if (m_PlayMode != REPLAY_MAP)
		{
			m_AutoPlayFile.open(_T("./replay_map/") + m_strTime + _T(".txt"), std::ios::out | std::ios::app);
			if (!m_AutoPlayFile.is_open()) return;
			m_AutoPlayFile << m_PointSelectID << " " << m_GoalPoint.x << " " << m_GoalPoint.y << "\n";

			temp_storage_step.m_nOldChessId = m_PointSelectID;
			temp_storage_step.m_OldChessPoint = m_PointSelect;
			temp_storage_step.m_bIsEat = false; // 先给成 false，吃子检测触发了再改成 true
		}

		(*m_SelectChessIt)->SetPos(m_GoalPoint);
		/* 吃子检测 */
		std::vector<std::unique_ptr<CChess>>::iterator it = m_pChesses.begin();
		while (it != m_pChesses.end())
		{
			if ((*it)->GetPos().x == m_GoalPoint.x && (*it)->GetPos().y == m_GoalPoint.y
				&& (*it)->GetID() != m_MovingChessID)
			{
				if (m_PlayMode != REPLAY_MAP)
				{
					temp_storage_step.m_bIsEat = true;
					temp_storage_step.m_ChessBeEatId = (*it)->GetID();
					temp_storage_step.m_ChessBeEat = (*it)->GetPos();
				}

				if ((*it)->GetID() == JIANG_ID) SetGameResult(RED_WIN);
				else if ((*it)->GetID() == SHUAI_ID) SetGameResult(BLACK_WIN);
				it = m_pChesses.erase(it);
			}
			else ++it;
		}
		this->SwichTerm();
		this->CancleGoal();

		if (m_PlayMode != REPLAY_MAP)
		{
			m_stStorageStep.push(temp_storage_step);
			m_AutoPlayFile.close();
		}
	}

	RefreshBoard(pDC);
}