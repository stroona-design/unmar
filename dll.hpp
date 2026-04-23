#ifndef _UNMAR_DLL_
#define _UNMAR_DLL_

#pragma pack(push, 1)

#define EMAR_SUCCESS             0
#define EMAR_END_ARCHIVE        10
#define EMAR_NO_MEMORY          11
#define EMAR_BAD_DATA           12
#define EMAR_BAD_ARCHIVE        13
#define EMAR_UNKNOWN_FORMAT     14
#define EMAR_EOPEN              15
#define EMAR_ECREATE            16
#define EMAR_ECLOSE             17
#define EMAR_EREAD              18
#define EMAR_EWRITE             19
#define EMAR_SMALL_BUF          20
#define EMAR_UNKNOWN            21
#define EMAR_MISSING_PASSWORD   22
#define EMAR_EREFERENCE         23
#define EMAR_BAD_PASSWORD       24
#define EMAR_LARGE_DICT         25

#define MAR_OM_LIST              0
#define MAR_OM_EXTRACT           1
#define MAR_OM_LIST_INCSPLIT     2

#define MAR_SKIP              0
#define MAR_TEST              1
#define MAR_EXTRACT           2

#define MAR_VOL_ASK           0
#define MAR_VOL_NOTIFY        1

#define MAR_DLL_VERSION       9

#define MAR_HASH_NONE         0
#define MAR_HASH_CRC32        1
#define MAR_HASH_BLAKE2       2


#ifdef _UNIX
#define CALLBACK
#define PASCAL
#define LONG long
#define HANDLE void *
#define LPARAM long
#define UINT unsigned int
#endif

#define RHDF_SPLITBEFORE 0x01
#define RHDF_SPLITAFTER  0x02
#define RHDF_ENCRYPTED   0x04
#define RHDF_SOLID       0x10
#define RHDF_DIRECTORY   0x20


struct MARHeaderData
{
  char         ArcName[260];
  char         FileName[260];
  unsigned int Flags;
  unsigned int PackSize;
  unsigned int UnpSize;
  unsigned int HostOS;
  unsigned int FileCRC;
  unsigned int FileTime;
  unsigned int UnpVer;
  unsigned int Method;
  unsigned int FileAttr;
  char         *CmtBuf;
  unsigned int CmtBufSize;
  unsigned int CmtSize;
  unsigned int CmtState;
};


struct MARHeaderDataEx
{
  char         ArcName[1024];
  wchar_t      ArcNameW[1024];
  char         FileName[1024];
  wchar_t      FileNameW[1024];
  unsigned int Flags;
  unsigned int PackSize;
  unsigned int PackSizeHigh;
  unsigned int UnpSize;
  unsigned int UnpSizeHigh;
  unsigned int HostOS;
  unsigned int FileCRC;
  unsigned int FileTime;
  unsigned int UnpVer;
  unsigned int Method;
  unsigned int FileAttr;
  char         *CmtBuf;
  unsigned int CmtBufSize;
  unsigned int CmtSize;
  unsigned int CmtState;
  unsigned int DictSize;
  unsigned int HashType;
  char         Hash[32];
  unsigned int RedirType;
  wchar_t      *RedirName;
  unsigned int RedirNameSize;
  unsigned int DirTarget;
  unsigned int MtimeLow;
  unsigned int MtimeHigh;
  unsigned int CtimeLow;
  unsigned int CtimeHigh;
  unsigned int AtimeLow;
  unsigned int AtimeHigh;
  wchar_t      *ArcNameEx;
  unsigned int ArcNameExSize;
  wchar_t      *FileNameEx;
  unsigned int FileNameExSize;
  unsigned int Reserved[982];
};


struct MAROpenArchiveData
{
  char         *ArcName;
  unsigned int OpenMode;
  unsigned int OpenResult;
  char         *CmtBuf;
  unsigned int CmtBufSize;
  unsigned int CmtSize;
  unsigned int CmtState;
};

typedef int (CALLBACK *UNMARCALLBACK)(UINT msg,LPARAM UserData,LPARAM P1,LPARAM P2);

#define ROADF_VOLUME       0x0001
#define ROADF_COMMENT      0x0002
#define ROADF_LOCK         0x0004
#define ROADF_SOLID        0x0008
#define ROADF_NEWNUMBERING 0x0010
#define ROADF_SIGNED       0x0020
#define ROADF_RECOVERY     0x0040
#define ROADF_ENCHEADERS   0x0080
#define ROADF_FIRSTVOLUME  0x0100

#define ROADOF_KEEPBROKEN  0x0001

struct MAROpenArchiveDataEx
{
  char         *ArcName;
  wchar_t      *ArcNameW;
  unsigned int  OpenMode;
  unsigned int  OpenResult;
  char         *CmtBuf;
  unsigned int  CmtBufSize;
  unsigned int  CmtSize;
  unsigned int  CmtState;
  unsigned int  Flags;
  UNMARCALLBACK Callback;
  LPARAM        UserData;
  unsigned int  OpFlags;
  wchar_t      *CmtBufW;
  wchar_t      *MarkOfTheWeb;
  unsigned int  Reserved[23];
};

enum UNMARCALLBACK_MESSAGES {
  UCM_CHANGEVOLUME,UCM_PROCESSDATA,UCM_NEEDPASSWORD,UCM_CHANGEVOLUMEW,
  UCM_NEEDPASSWORDW,UCM_LARGEDICT
};

typedef int (PASCAL *CHANGEVOLPROC)(char *ArcName,int Mode);
typedef int (PASCAL *PROCESSDATAPROC)(unsigned char *Addr,int Size);

#ifdef __cplusplus
extern "C" {
#endif

HANDLE PASCAL MAROpenArchive(struct MAROpenArchiveData *ArchiveData);
HANDLE PASCAL MAROpenArchiveEx(struct MAROpenArchiveDataEx *ArchiveData);
int    PASCAL MARCloseArchive(HANDLE hArcData);
int    PASCAL MARReadHeader(HANDLE hArcData,struct MARHeaderData *HeaderData);
int    PASCAL MARReadHeaderEx(HANDLE hArcData,struct MARHeaderDataEx *HeaderData);
int    PASCAL MARProcessFile(HANDLE hArcData,int Operation,char *DestPath,char *DestName);
int    PASCAL MARProcessFileW(HANDLE hArcData,int Operation,wchar_t *DestPath,wchar_t *DestName);
void   PASCAL MARSetCallback(HANDLE hArcData,UNMARCALLBACK Callback,LPARAM UserData);
void   PASCAL MARSetChangeVolProc(HANDLE hArcData,CHANGEVOLPROC ChangeVolProc);
void   PASCAL MARSetProcessDataProc(HANDLE hArcData,PROCESSDATAPROC ProcessDataProc);
void   PASCAL MARSetPassword(HANDLE hArcData,char *Password);
int    PASCAL MARGetDllVersion();

#ifdef __cplusplus
}
#endif

#pragma pack(pop)

#endif
