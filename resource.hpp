#ifndef _MAR_RESOURCE_
#define _MAR_RESOURCE_

#ifdef MARDLL
#define St(x) (L"")
#else
const wchar *St(MSGID StringId);
#endif


#endif
