#ifndef _CELL_H
#define _CELL_H

#include "BaseFunc.h"
#include "Layer.h"
#include "MyHeap.h"

const int	LAYER_TOP			= -1;

const int	MASK_SEARCHED		= 0x80;
const int	MASK_ROLECOUNT		= 0x7F;
const int	MASK_MASK			= 0x0001;
const int	MASK_ALTITUDE		= 0xFFFE;
const int	MAX_IDXLAYER		= 0xFFFF;
const int	IDXLAYER_NONE		= USHORT(-1);
const int	DEFAULT_FLOORATTR	= 0;
const int	ALTITUDE_LIMIT		= 32767;

#pragma pack(push)
#pragma pack(1)
class CCell
{
private:
	USHORT		m_idxLayer;
	SHORT		m_nAlt2Mask;
	UCHAR		m_nCountFlag;
public:
	CCell(CLayer* pLayer);
	~CCell();
	static CCell*	CreateNew(CLayer* pLayer);
	bool	Create(int nAlt, DWORD dwMask);

	void    Destory();

public:
	ULONG	Release()							{ delete this; return 0; }
public:
	int		GetFloorAttr(DEQUE2_LAYER& set2Layer);
	DWORD	GetFloorMask(DEQUE2_LAYER& set2Layer);
	int		GetFloorAlt(DEQUE2_LAYER& set2Layer);
	int		GetSurfaceAlt();
	void	FullMask()							{ m_nAlt2Mask |= MASK_MASK; }
	void	IncRole(int nVal = 1)				{ if ((m_nCountFlag&MASK_ROLECOUNT)+nVal<=MASK_ROLECOUNT) m_nCountFlag = (m_nCountFlag&MASK_ROLECOUNT) + nVal; }
	void	DecRole(int nVal = 1)				{ if ((m_nCountFlag&MASK_ROLECOUNT)>=nVal) m_nCountFlag = (m_nCountFlag&MASK_ROLECOUNT) - nVal; }
	int		GetRoleAmount()						{ return (m_nCountFlag&MASK_ROLECOUNT); }

public:
	int             GetLayerAmount(DEQUE2_LAYER& set2Layer);
	CLayer*         Getlayer(DEQUE2_LAYER& set2Layer, int nIndex);

	void            AddLayer(DEQUE2_LAYER& set2Layer, CLayer* pLayer);
	bool            DelLayer(DEQUE2_LAYER& set2Layer, int nIndex = LAYER_TOP);

	BOOL            BeSearched(){return (m_nCountFlag&MASK_SEARCHED) != 0;}
	void            SetSearchFlag(bool bSearched){if(bSearched) m_nCountFlag |= MASK_SEARCHED; else m_nCountFlag &= (~MASK_SEARCHED);}

protected:
	MYHEAP_DECLARATION(s_heap)
};
#pragma pack(pop)

#endif
