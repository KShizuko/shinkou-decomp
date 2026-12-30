#ifndef _LAYER_H
#define _LAYER_H

#pragma	warning(disable:4786)
#include "BaseFunc.h"
#include "MyHeap.h"
#include <vector>
using namespace std;

class CLayer
{
public:
	unsigned short		nTerrian;
	short				nAltitude;
	unsigned short		dwMask;

public:
	CLayer();
	virtual ~CLayer();
	static CLayer*	CreateNew() { return new CLayer; }

public:
	MYHEAP_DECLARATION(s_heap)
};

#include <vector>
using namespace std;
typedef vector<CLayer* >  DEQUE_LAYER;
typedef vector<DEQUE_LAYER>  DEQUE2_LAYER;

#endif
