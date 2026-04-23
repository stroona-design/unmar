#ifndef _MAR_FILESTR_
#define _MAR_FILESTR_

bool ReadTextFile(
  const std::wstring &Name,
  StringList *List,
  bool Config,
  bool AbortOnError=false,
  MAR_CHARSET SrcCharset=RCH_DEFAULT,
  bool Unquote=false,
  bool SkipComments=false,
  bool ExpandEnvStr=false
);

MAR_CHARSET DetectTextEncoding(const byte *Data,size_t DataSize);

#endif
