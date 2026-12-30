#include "TaskDialog.h"

CTaskDialog::CTaskDialog()
{
	m_bCreate = false;
}

CTaskDialog::~CTaskDialog()
{
	this->Destroy();
}
void CTaskDialog::Destroy()
{
	int nAmount = m_setTaskDialogLine.size();
	for(int i = 0; i < nAmount; i++)
	{
		TaskDialogLine* pLine = m_setTaskDialogLine[i];
		SAFE_DELETE(pLine);
	}
	m_setTaskDialogLine.clear();
	m_bCreate = false;
}
TaskDialogLine*	CTaskDialog::GetLineByIndex(int nIndex)
{
	int nAmount = m_setTaskDialogLine.size();
	if((nIndex >= nAmount) || (nIndex < 0))
		return NULL;

	return m_setTaskDialogLine[nIndex];
}
void CTaskDialog::AddLine(TaskDialogLine* pLine)
{
	if(m_bCreate)
	{
		m_bCreate = false;
		this->Destroy();
	}

	if(pLine)
		m_setTaskDialogLine.push_back(pLine);
}
