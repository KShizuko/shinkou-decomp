#include "CppUnitTest.h"
#include "Common_tests.h"
#include "ThreadBase.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
	class CountingThread : public CThreadBase
	{
	public:
		CountingThread(int nStopAt) : m_nStopAt(nStopAt), m_nInit(0), m_nProcess(0), m_nDestroy(0) {}
		HANDLE	Handle()	{ return m_hThread; }
	protected:
		virtual void	OnInit()		{ m_nInit++; }
		virtual bool	OnProcess()		{ m_nProcess++; if(m_nStopAt && m_nProcess >= m_nStopAt) return false; ::Sleep(1); return true; }
		virtual void	OnDestroy()		{ m_nDestroy++; }
	public:
		int		m_nStopAt;
		volatile long	m_nInit, m_nProcess, m_nDestroy;
	};
}

TEST_CLASS(ThreadBaseTests)
{
public:
	TEST_METHOD(RunsUntilOnProcessSaysStop)
	{
		CountingThread	thread(3);
		Assert::IsTrue(thread.CreateThread());
		Assert::IsFalse(thread.CreateThread());
		Assert::AreEqual((DWORD)WAIT_OBJECT_0, ::WaitForSingleObject(thread.Handle(), 10000));
		DWORD	nExit = 0;
		::GetExitCodeThread(thread.Handle(), &nExit);
		Assert::AreEqual((DWORD)2, nExit);
		Assert::AreEqual(1L, (long)thread.m_nInit);
		Assert::AreEqual(3L, (long)thread.m_nProcess);
		Assert::AreEqual(1L, (long)thread.m_nDestroy);
		Assert::IsTrue(thread.CloseThread(1000));
	}

	TEST_METHOD(CloseThreadStopsTheLoop)
	{
		CountingThread	thread(0);
		Assert::IsTrue(thread.CreateThread(false));
		Assert::AreEqual(0L, (long)thread.m_nInit);
		Assert::IsTrue(thread.ResumeThread());
		while(thread.m_nProcess < 2)
			::Sleep(1);
		Assert::IsTrue(thread.CloseThread(10000));
		Assert::AreEqual(1L, (long)thread.m_nDestroy);
		Assert::IsNull(thread.Handle());
	}
};
