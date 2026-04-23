#ifndef _MAR_FILECREATE_
#define _MAR_FILECREATE_

bool FileCreate(CommandData *Cmd,File *NewFile,std::wstring &Name,
                bool *UserReject,int64 FileSize=INT64NDF,
                MarTime *FileTime=NULL,bool WriteOnly=false);

#if defined(_WIN_ALL)
bool UpdateExistingShortName(const std::wstring &Name);
#endif

#endif
