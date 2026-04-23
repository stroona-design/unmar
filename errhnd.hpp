#ifndef _MAR_ERRHANDLER_
#define _MAR_ERRHANDLER_

enum MAR_EXIT // MAR exit code.
{ 
  MARX_SUCCESS   =   0,
  MARX_WARNING   =   1,
  MARX_FATAL     =   2,
  MARX_CRC       =   3,
  MARX_LOCK      =   4,
  MARX_WRITE     =   5,
  MARX_OPEN      =   6,
  MARX_USERERROR =   7,
  MARX_MEMORY    =   8,
  MARX_CREATE    =   9,
  MARX_NOFILES   =  10,
  MARX_BADPWD    =  11,
  MARX_READ      =  12,
  MARX_BADARC    =  13,
  MARX_USERBREAK = 255
};


class ErrorHandler
{
  private:
    MAR_EXIT ExitCode;
    uint ErrCount;
    bool EnableBreak;
    bool Silent;
    bool DisableShutdown; // Shutdown is not suitable after last error.
    bool ReadErrIgnoreAll;
  public:
    ErrorHandler();
    void Clean();
    void MemoryError();
    void OpenError(const std::wstring &FileName);
    void CloseError(const std::wstring &FileName);
    void ReadError(const std::wstring &FileName);
    void AskRepeatRead(const std::wstring &FileName,bool &Ignore,bool &Retry,bool &Quit);
    void WriteError(const std::wstring &ArcName,const std::wstring &FileName);
    void WriteErrorFAT(const std::wstring &FileName);
    bool AskRepeatWrite(const std::wstring &FileName,bool DiskFull);
    void SeekError(const std::wstring &FileName);
    void GeneralErrMsg(const wchar *fmt,...);
    void MemoryErrorMsg();
    void OpenErrorMsg(const std::wstring &FileName);
    void OpenErrorMsg(const std::wstring &ArcName,const std::wstring &FileName);
    void CreateErrorMsg(const std::wstring &FileName);
    void CreateErrorMsg(const std::wstring &ArcName,const std::wstring &FileName);
    void ReadErrorMsg(const std::wstring &FileName);
    void ReadErrorMsg(const std::wstring &ArcName,const std::wstring &FileName);
    void WriteErrorMsg(const std::wstring &ArcName,const std::wstring &FileName);
    void ArcBrokenMsg(const std::wstring &ArcName);
    void ChecksumFailedMsg(const std::wstring &ArcName,const std::wstring &FileName);
    void UnknownMethodMsg(const std::wstring &ArcName,const std::wstring &FileName);
    void Exit(MAR_EXIT ExitCode);
    void SetErrorCode(MAR_EXIT Code);
    MAR_EXIT GetErrorCode() {return ExitCode;}
    uint GetErrorCount() {return ErrCount;}
    void SetSignalHandlers(bool Enable);
    void Throw(MAR_EXIT Code);
    void SetSilent(bool Mode) {Silent=Mode;}
    bool GetSysErrMsg(std::wstring &Msg);
    void SysErrMsg();
    int GetSystemErrorCode();
    void SetSystemErrorCode(int Code);
    void SetDisableShutdown() {DisableShutdown=true;}
    bool IsShutdownEnabled() {return !DisableShutdown;}

    bool UserBreak; // Ctrl+Break is pressed.
    bool MainExit; // main() is completed.
};


#endif
