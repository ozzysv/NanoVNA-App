#ifndef PortablePathsH
#define PortablePathsH
#include <System.SysUtils.hpp>
#include <Winapi.Windows.hpp>
#include <stdio.h>
#include <string>
#include <sstream>
namespace PortablePaths {
inline String root() {
 wchar_t path[32768]; DWORD n = ::GetModuleFileNameW(NULL,path,32768);
 if (!n || n >= 32768) return String();
 return IncludeTrailingPathDelimiter(ExtractFilePath(String(path)));
}
inline String folder(const String name) { return root()+name+L"\\"; }
inline bool ensure(const String path) { return DirectoryExists(path) || ForceDirectories(path); }
inline String absolute(String path) {
 path=path.Trim(); if(path.IsEmpty()) return root();
 if (ExtractFileDrive(path).IsEmpty() && path[1]!=L'\\' && path[1]!=L'/') path=root()+path;
 return ExpandFileName(path);
}
inline String stored(const String path) {
 String base=root(), full=absolute(path);
 if (full.LowerCase().Pos(base.LowerCase())==1) return full.SubString(base.Length()+1,full.Length());
 return full;
}
inline String &lastOpen() { static String value; return value; }
inline String &lastSave() { static String value; return value; }
inline String dialogDir(bool save, const String fallback=String()) {
 String p=save?lastSave():lastOpen();
 if (!p.IsEmpty() && DirectoryExists(p)) return p;
 return !fallback.IsEmpty() && DirectoryExists(fallback)?fallback:root();
}
inline void remember(bool save,const String file) {
 String p=ExtractFilePath(file); if (!p.IsEmpty()) { if(save) lastSave()=p; else lastOpen()=p; }
}
inline bool migrate(const String name,const String destination) {
 String src=root()+name, dst=folder(destination)+name;
 if (!FileExists(src)||FileExists(dst)) return true;
 return ::CopyFileW(src.c_str(),dst.c_str(),TRUE)!=0;
}
inline String settingsFile() { return folder(L"Config")+ChangeFileExt(ExtractFileName(ParamStr(0)),L".ini"); }
// Read the existing UTF-8 bytes unchanged; this is not a Windows sectioned INI.
inline bool readStorage(const String path, std::string &bytes) {
 bytes.clear(); if(!FileExists(path)) return true;
 FILE *f = _wfopen(path.c_str(), L"rb"); if(!f) return false;
 char buf[4096]; size_t n;
 while((n=fread(buf,1,sizeof(buf),f))!=0) bytes.append(buf,n);
 bool ok=!ferror(f); fclose(f); return ok;
}
inline int storageVersion(const std::string &bytes) {
 std::string text=bytes;
 if(text.compare(0,3,"\xef\xbb\xbf")==0) text.erase(0,3);
 std::istringstream input(text); std::string line; int version=0;
 while(std::getline(input,line)) {
  std::istringstream fields(line); std::string key,extra; int v;
  if(fields>>key && key=="storage_version") {
   if(!(fields>>v) || v<1 || (fields>>extra)) return -1;
   if(version && version!=v) return -1;
   version=v;
  }
 }
 return version;
}
inline bool writeStorageVersion(const String path) {
 std::string bytes; if(!readStorage(path,bytes) || storageVersion(bytes)!=0) return false;
 // Append without re-encoding or dropping unknown legacy settings.
 bytes += "\r\nstorage_version 1\r\n";
 wchar_t tmp[MAX_PATH];
 if(!::GetTempFileNameW(folder(L"Config").c_str(),L"nva",0,tmp)) return false;
 FILE *f=_wfopen(tmp,L"wb");
 if(!f) { ::DeleteFileW(tmp); return false; }
 bool ok=fwrite(bytes.data(),1,bytes.size(),f)==bytes.size();
 if(fflush(f)!=0) ok=false;
 if(fclose(f)!=0) ok=false;
 if(ok) ok=::MoveFileExW(tmp,path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)!=0;
 if(!ok) ::DeleteFileW(tmp);
 return ok;
}
inline bool prepare() {
 try {
 const wchar_t *names[]={L"Config",L"Memory",L"Calibrations",L"Recordings",L"Commands",L"Logs"};
 for(int i=0;i<6;i++) {
 String dir=folder(names[i]); if(!ensure(dir)) return false;
 wchar_t tmp[MAX_PATH]; if(!::GetTempFileNameW(dir.c_str(),L"nva",0,tmp)) return false;
 if(!::DeleteFileW(tmp)) return false;
 }
 String marker=folder(L"Config")+L"migration-v1.2.8.done";
 String config=settingsFile(); std::string bytes;
 if(!readStorage(config,bytes)) return false;
 int version=storageVersion(bytes);
 // Do not open or downgrade an unknown future storage layout.
 if(version<0 || version>1) return false;
 if(version==1) { if(FileExists(marker)) ::DeleteFileW(marker.c_str()); return true; }
 // An older v1.2.8 marker is trusted only with its existing settings file.
 if(FileExists(marker) && FileExists(config)) {
  if(!writeStorageVersion(config)) return false;
  ::DeleteFileW(marker.c_str()); return true;
 }
 String ini=ChangeFileExt(ExtractFileName(ParamStr(0)),L".ini");
 if(!migrate(ini,L"Config")||!migrate(L"norm.s2p",L"Memory")) return false;
 for(int i=0;i<5;i++) if(!migrate(String(L"mem_")+IntToStr(i)+L".s2p",L"Memory")) return false;
 if(!migrate(L"vna_comms_command_history.txt",L"Commands")||!migrate(L"vna_usart_comms_command_history.txt",L"Commands")) return false;
 for(int i=0;i<4;i++) {
 if(!migrate(String(L"user_command_")+IntToStr(i)+L".txt",L"Commands")) return false;
 if(!migrate(String(L"vna_usart_user_command_")+IntToStr(i)+L".txt",L"Commands")) return false;
 }
 if(!migrate(L"log.txt",L"Logs")||!migrate(L"log.bin",L"Logs")) return false;
 if(!readStorage(config,bytes)) return false;
 version=storageVersion(bytes);
 if(version<0 || version>1) return false;
 if(version==0 && !writeStorageVersion(config)) return false;
 if(FileExists(marker)) ::DeleteFileW(marker.c_str());
 return true;
 } catch (...) { return false; }
}
inline String readSettingsFile() { return settingsFile(); }
}
#endif
