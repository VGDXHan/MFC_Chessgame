#pragma once
#include <vector>
#include <memory>

#define c_CHESS_COLOR RGB(231,204,145)
#define c_BLACK_COLOR RGB(0, 0, 0)

typedef enum
{
	EMPTY,
	ENEMY,
	FRIEND
}OCCUPY_STATE_ENUM;

#define JIANG_ID 4
#define SHUAI_ID 20

class CChess
{
public:
	CPoint m_Pos;
	int m_iRadius;
	CString m_Font;
	int m_ID;
	COLORREF m_FontColor;
	void SetPos(CPoint point);
	void SetPos(int x, int y);
	void SetRadius(int r);
	COLORREF GetFontColor();
	CPoint GetPos();

	int GetOccupyState(const CPoint& index, 
		const std::vector<std::unique_ptr<CChess>>& pChesses,
		CPoint net_points[9][10]);

	bool IsOutBound(int x, int y);
	bool IsOutBound(CPoint point);

	int GetID();

	virtual void Draw(CDC* pDC) = 0;
	virtual std::vector<CPoint> CreatePossibleGoalPoint(
		const CPoint &index, 
		const std::vector<std::unique_ptr<CChess>> & pChesses,
		CPoint net_points[9][10]) = 0;
};

class CCheChess : public CChess
{
public:
	CCheChess(CPoint pos, int r, CString font, COLORREF font_color, int id);
	virtual void Draw(CDC* pDC);
	virtual std::vector<CPoint> CreatePossibleGoalPoint(const CPoint &index,
		const std::vector<std::unique_ptr<CChess>> & pChesses, 
		CPoint net_points[9][10]);
};

class CMaChess : public CChess
{
public:
	CMaChess(CPoint pos, int r, CString font, COLORREF font_color, int id);
	virtual std::vector<CPoint> CreatePossibleGoalPoint(const CPoint &index, 
		const std::vector<std::unique_ptr<CChess>> & pChesses, 
		CPoint net_points[9][10]);
	virtual void Draw(CDC* pDC);
};

class CXiangChess : public CChess
{
public:
	CXiangChess(CPoint pos, int r, CString font, COLORREF font_color, int id);
	virtual void Draw(CDC* pDC);
	virtual std::vector<CPoint> CreatePossibleGoalPoint(const CPoint &index, 
		const std::vector<std::unique_ptr<CChess>> & pChesses, 
		CPoint net_points[9][10]);
	bool IsOutBound(CPoint point);
};

class CShiChess : public CChess
{
public:
	CShiChess(CPoint pos, int r, CString font, COLORREF font_color, int id);
	virtual void Draw(CDC* pDC);
	virtual std::vector<CPoint> CreatePossibleGoalPoint(const CPoint &index, 
		const std::vector<std::unique_ptr<CChess>> & pChesses, 
		CPoint net_points[9][10]);
	bool IsOutBound(int x, int y);
	bool IsOutBound(CPoint point);
};

class CJiangChess : public CChess
{
public:
	CJiangChess(CPoint pos, int r, CString font, COLORREF font_color, int id);
	virtual void Draw(CDC* pDC);
	virtual std::vector<CPoint> CreatePossibleGoalPoint(const CPoint &index, 
		const std::vector<std::unique_ptr<CChess>> & pChesses, 
		CPoint net_points[9][10]);
	bool IsOutBound(CPoint point);
};

class CShuaiChess : public CChess
{
public:
	CShuaiChess(CPoint pos, int r, CString font, COLORREF font_color, int id);
	virtual void Draw(CDC* pDC);
	virtual std::vector<CPoint> CreatePossibleGoalPoint(const CPoint& index,
		const std::vector<std::unique_ptr<CChess>>& pChesses,
		CPoint net_points[9][10]);
	bool IsOutBound(CPoint point);
};

class CPaoChess : public CChess
{
public:
	CPaoChess(CPoint pos, int r, CString font, COLORREF font_color, int id);
	virtual void Draw(CDC* pDC);
	virtual std::vector<CPoint> CreatePossibleGoalPoint(const CPoint &index, 
		const std::vector<std::unique_ptr<CChess>> & pChesses, 
		CPoint net_points[9][10]);
};

class CBinChess : public CChess
{
public:
	CBinChess(CPoint pos, int r, CString font, COLORREF font_color, int id);
	virtual void Draw(CDC* pDC);
	virtual std::vector<CPoint> CreatePossibleGoalPoint(const CPoint &index, 
		const std::vector<std::unique_ptr<CChess>> & pChesses, 
		CPoint net_points[9][10]);
};
