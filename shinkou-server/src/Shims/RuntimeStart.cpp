#include "RuntimeStart.h"

#pragma warning(disable:4073)
#pragma init_seg(lib)

namespace
{
	struct RuntimeStartAtLoad
	{
		RuntimeStartAtLoad()	{ RuntimeStart(); }
	};
	RuntimeStartAtLoad	s_objRuntimeStart;
}

extern "C" int	RuntimeStartLinked = 1;
