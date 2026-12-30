#include "CppUnitTest.h"
#include "MessagePort.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
	struct TwoInts { int a; int b; };

	struct PortSet
	{
		PortSet(int n)	{ Assert::IsTrue(CMessagePort::InitPortSet(n)); }
		~PortSet()		{ CMessagePort::ClearPortSet(); }
		IMessagePort*	Port(int n)	{ IMessagePort* p = CMessagePort::GetInterface(n); Assert::IsNotNull(p); return p; }
	};
}

TEST_CLASS(MessagePortTests)
{
public:
	TEST_METHOD(SendAndReceiveBetweenPorts)
	{
		PortSet	set(3);
		IMessagePort*	p0 = set.Port(0);
		IMessagePort*	p2 = set.Port(2);
		Assert::IsTrue(p0->Open());
		Assert::IsTrue(p2->Open());
		Assert::AreEqual(2, p2->GetID());
		Assert::AreEqual(3, p2->GetSize());

		int	n = 12345;
		Assert::IsTrue(p0->Send(2, 7, VARTYPE_INT, &n));
		Assert::AreEqual(1, CMessagePort::GetQueueSize(2));
		Assert::IsTrue(p2->WaitMsg(0));

		int		nOut = 0;
		CMessageStatus	status;
		Assert::IsTrue(p2->Recv(PORT_ANY, PACKET_ANY, VARTYPE_INT, &nOut, &status));
		Assert::AreEqual(12345, nOut);
		Assert::AreEqual(0, status.m_nPortFrom);
		Assert::AreEqual(7, status.m_nPacket);
		Assert::AreEqual((int)VARTYPE_INT, (int)status.m_nVarType);
		Assert::AreEqual((int)STATUS_FLAG_OK, status.m_nError);
		Assert::IsFalse(p2->Recv(PORT_ANY, PACKET_ANY, VARTYPE_INT, &nOut, &status));
		Assert::IsFalse(p2->WaitMsg(0));
	}

	TEST_METHOD(StructsStringsAndPacketFilter)
	{
		PortSet	set(2);
		IMessagePort*	p0 = set.Port(0);
		IMessagePort*	p1 = set.Port(1);
		p0->Open();
		p1->Open();
		TwoInts	pair = { 3, 4 };
		const char*	psz = "hello";
		Assert::IsTrue(p0->Send(1, 1, STRUCT_TYPE(TwoInts), &pair));
		Assert::IsTrue(p0->Send(1, 2, STRING_TYPE(psz), psz));

		char	buf[32];
		CMessageStatus	status;
		Assert::IsTrue(p1->Recv(PORT_ANY, 2, STRING_TYPE("0123456789"), buf, &status));
		Assert::AreEqual("hello", buf);
		Assert::AreEqual(6, (int)status.m_nVarType);

		TwoInts	out = { 0, 0 };
		Assert::IsTrue(p1->Recv(0, 1, STRUCT_TYPE(TwoInts), &out, &status));
		Assert::AreEqual(3, out.a);
		Assert::AreEqual(4, out.b);
	}

	TEST_METHOD(OrderIsFirstInFirstOut)
	{
		PortSet	set(2);
		set.Port(0)->Open();
		set.Port(1)->Open();
		for(int i = 1; i <= 3; i++)
			set.Port(0)->Send(1, 5, VARTYPE_INT, &i);
		for(int i = 1; i <= 3; i++)
		{
			int	n = 0;
			Assert::IsTrue(set.Port(1)->Recv(PORT_ANY, PACKET_ANY, VARTYPE_INT, &n, NULL));
			Assert::AreEqual(i, n);
		}
	}

	TEST_METHOD(ClosedAndInvalidPorts)
	{
		PortSet	set(2);
		IMessagePort*	p0 = set.Port(0);
		IMessagePort*	p1 = set.Port(1);
		int	n = 1;
		Assert::IsFalse(p0->Send(1, 1, VARTYPE_INT, &n));
		p0->Open();
		Assert::IsFalse(p0->Send(1, 1, VARTYPE_INT, &n));
		Assert::IsTrue(p0->Send(INVALID_PORT, 1, VARTYPE_INT, &n));
		Assert::IsNull(CMessagePort::GetInterface(2));
		Assert::AreEqual(-1, CMessagePort::GetQueueSize(2));

		p1->Open();
		Assert::IsTrue(p0->Send(1, 1, VARTYPE_INT, &n));
		Assert::IsTrue(p1->Close());
		CMessageStatus	status;
		Assert::IsFalse(p1->Recv(PORT_ANY, PACKET_ANY, VARTYPE_INT, &n, &status));
		Assert::AreEqual((int)STATUS_FLAG_CLOSE, status.m_nError);
		Assert::IsTrue(p1->Open());
		Assert::IsFalse(p1->Recv(PORT_ANY, PACKET_ANY, VARTYPE_INT, &n, &status));
		Assert::AreEqual((int)STATUS_FLAG_OK, status.m_nError);
	}

	TEST_METHOD(ReceiverTypeTooSmall)
	{
		PortSet	set(2);
		set.Port(0)->Open();
		set.Port(1)->Open();
		double	d = 1.5;
		Assert::IsTrue(set.Port(0)->Send(1, 1, VARTYPE_DOUBLE, &d));
		char	buf[sizeof(double)] = { 0 };
		CMessageStatus	status;
		Assert::IsFalse(set.Port(1)->Recv(PORT_ANY, PACKET_ANY, VARTYPE_INT, buf, &status));
		Assert::AreEqual((int)STATUS_FLAG_ERROR, status.m_nError);
		Assert::AreEqual(0, CMessagePort::GetQueueSize(1));
	}

	TEST_METHOD(WaitMsgWakesOnAnotherThreadsSend)
	{
		PortSet	set(2);
		set.Port(0)->Open();
		set.Port(1)->Open();
		struct Sender
		{
			static DWORD WINAPI Run(LPVOID p) { ::Sleep(20); int n = 9; ((IMessagePort*)p)->Send(1, 3, VARTYPE_INT, &n); return 0; }
		};
		HANDLE	h = ::CreateThread(NULL, 0, Sender::Run, set.Port(0), 0, NULL);
		Assert::IsTrue(set.Port(1)->WaitMsg(10000));
		::WaitForSingleObject(h, INFINITE);
		::CloseHandle(h);
		int	n = 0;
		Assert::IsTrue(set.Port(1)->Recv(PORT_ANY, 3, VARTYPE_INT, &n, NULL));
		Assert::AreEqual(9, n);
	}
};
