#include "mar.hpp"

MAROptions::MAROptions()
{
  Init();
}


void MAROptions::Init()
{
  memset(this,0,sizeof(MAROptions));
  WinSize=0x2000000;
  WinSizeLimit=0x100000000;
  Overwrite=OVERWRITE_DEFAULT;
  Method=3;
  MsgStream=MSG_STDOUT;
  ConvertNames=NAMES_ORIGINALCASE;
  xmtime=EXTTIME_MAX;
  FileSizeLess=INT64NDF;
  FileSizeMore=INT64NDF;
  HashType=HASH_CRC32;
#ifdef MAR_SMP
  Threads=GetNumberOfThreads();
#endif
#ifdef USE_QOPEN
  QOpenMode=QOPEN_AUTO;
#endif
}
