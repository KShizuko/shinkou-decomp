#include "AllHeads.h"
#include "MyHeap.h"

#define		CHECK	ASSERT
#define		CHECKF	ASSERT

CMyHeap::CMyHeap(LPCTSTR pszClassName)
{
	m_hHeap	=::HeapCreate(0, 0, 0);

	m_uNumAllocsInHeap = 0;
	if(pszClassName)
		SafeCopy(m_szClassName, pszClassName, CLASSNAME_SIZE);
}

CMyHeap::~CMyHeap()
{
	if (m_hHeap)
	{
		::HeapDestroy(m_hHeap);
	}
	if(m_uNumAllocsInHeap != 0)
	{
		if(strlen(m_szClassName) > 0)
			LOGWARNING("CMyHeap::~CMyHeap() of [%s]: [%d] memory blocks not freed", m_szClassName, m_uNumAllocsInHeap);
		else
			LOGWARNING("CMyHeap::~CMyHeap(): [%d] memory blocks not freed", m_uNumAllocsInHeap);
	}
}

void * CMyHeap::Alloc(size_t size)
{
	CHECKF(m_hHeap);
	if(size == 0)
		return false;

	void* p	=::HeapAlloc(m_hHeap, HEAP_ZERO_MEMORY, size);
	if (p)
	{
		m_uNumAllocsInHeap++;
	}
	
	return p;
}

void CMyHeap::Free(void* p)
{
	CHECK(m_hHeap && m_uNumAllocsInHeap > 0);
	
	if (::HeapFree(m_hHeap, 0, p))
	{
		m_uNumAllocsInHeap--;
	}
}

BOOL CMyHeap::IsValidPt(void* p)
{
	if (!m_hHeap || !p)
		return false;
	
	if ((DWORD)p < 0x00010000 || (DWORD)p >= 0x7FFEFFFF)
		return false;
	
	if (::IsBadCodePtr((FARPROC)p))
		return false;
	
	return ::HeapValidate(m_hHeap, 0, p);
}
