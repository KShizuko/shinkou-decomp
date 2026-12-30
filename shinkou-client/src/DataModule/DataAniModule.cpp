#include "DataAniModule.h"
#include "AniFileManager.h"

DATAANI_API IDai*	IDai::CreateNew()
{
	CAniFileManager* pObj = new CAniFileManager;
	return pObj;
}

IFrameSet* IFrameSet::CreateNew()
{
	CFrameSet* pFrameSet = new CFrameSet;
	return pFrameSet;
}
