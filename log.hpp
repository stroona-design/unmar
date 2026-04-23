#ifndef _MAR_LOG_
#define _MAR_LOG_

void InitLogOptions(const std::wstring &LogFileName,MAR_CHARSET CSet);
void CloseLogOptions();

#ifdef SILENT
inline void Log(const wchar *ArcName,const wchar *fmt,...) {}
#else
void Log(const wchar *ArcName,const wchar *fmt,...);
#endif

#endif
