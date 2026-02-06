#include "CTCBase.h"
#include "../core.h"

void CTCBase::AddTC(CCharString* name)
{
	CallMethod<0x686A50, CTCBase*, CCharString*>(this, name);
}