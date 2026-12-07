#pragma once
#include <windows.h>
#include <commdlg.h>
#include <shobjidl.h>
#include <bcrypt.h>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
#include <array>
#include <stdexcept>
#include <algorithm>
#include <cctype>
#pragma comment(lib,"bcrypt.lib")
#pragma comment(lib,"comdlg32.lib")
#pragma comment(lib,"ole32.lib")
#pragma comment(lib,"uuid.lib")
#pragma comment(lib,"user32.lib")
namespace raskulls_setup {
namespace fs=std::filesystem;
inline fs::path root;
struct Handle { HANDLE h=INVALID_HANDLE_VALUE; ~Handle(){if(h && h!=INVALID_HANDLE_VALUE) CloseHandle(h);} };
struct HashAlg { BCRYPT_ALG_HANDLE h{}; ~HashAlg(){if(h) BCryptCloseAlgorithmProvider(h,0);} };
struct HashObj { BCRYPT_HASH_HANDLE h{}; ~HashObj(){if(h) BCryptDestroyHash(h);} };
void check(NTSTATUS s){if(s<0) throw std::runtime_error("SHA-256 operation failed.");}
std::string hashFile(const fs::path& p){
    std::ifstream in(p,std::ios::binary); if(!in) throw std::runtime_error("Cannot read file for verification.");
    HashAlg alg; check(BCryptOpenAlgorithmProvider(&alg.h,BCRYPT_SHA256_ALGORITHM,nullptr,0));
    DWORD n=0,used=0; check(BCryptGetProperty(alg.h,BCRYPT_OBJECT_LENGTH,reinterpret_cast<PUCHAR>(&n),sizeof(n),&used,0));
    std::vector<unsigned char> obj(n); HashObj hash;
    check(BCryptCreateHash(alg.h,&hash.h,obj.data(),n,nullptr,0,0));
    std::vector<unsigned char> buf(256*1024);
    while(in.read(reinterpret_cast<char*>(buf.data()),buf.size()) || in.gcount()){
        check(BCryptHashData(hash.h,buf.data(),static_cast<ULONG>(in.gcount()),0));
    }
    if(in.bad() || !in.eof()) throw std::runtime_error("File read failed during verification.");
    std::array<unsigned char,32> bytes{}; check(BCryptFinishHash(hash.h,bytes.data(),static_cast<ULONG>(bytes.size()),0));
    std::string out; for(auto b:bytes){out += "0123456789ABCDEF"[b>>4];out += "0123456789ABCDEF"[b&15];} return out;
}
std::string expectedHash(){
    std::ifstream f(root/L"expected_xex.sha256"); std::string s; f>>s;
    if(s.size()!=64 || !std::all_of(s.begin(),s.end(),[](unsigned char c){return std::isxdigit(c)!=0;}))
        throw std::runtime_error("Missing or invalid expected_xex.sha256.");
    for(char& c:s)c=static_cast<char>(std::toupper(static_cast<unsigned char>(c))); return s;
}
void verifyAssets(const fs::path& dir,const std::string& expected){
    if(!fs::is_regular_file(dir/L"default.xex") || hashFile(dir/L"default.xex")!=expected)
        throw std::runtime_error("Game executable is missing or does not match this build.");
    for(const wchar_t* name:{L"Levels",L"Characters",L"Engine",L"SFX",L"Bundles",L"Menu"})
        if(!fs::is_directory(dir/name)) throw std::runtime_error("Required asset directory missing; existing assets will not be overwritten.");
}
std::wstring quote(const std::wstring& s){
    std::wstring out=L"\""; size_t slashes=0;
    for(wchar_t c:s){if(c==L'\\'){++slashes;continue;} if(c==L'\"')out.append(slashes*2+1,L'\\');else out.append(slashes,L'\\');slashes=0;out+=c;}
    out.append(slashes*2,L'\\');out+=L'\"';return out;
}
fs::path pick(const wchar_t* title,const wchar_t* filter){
    std::vector<wchar_t> filename(32768,0); OPENFILENAMEW of{}; of.lStructSize=sizeof(of);of.hwndOwner=nullptr;of.lpstrFile=filename.data();of.nMaxFile=static_cast<DWORD>(filename.size());of.lpstrTitle=title;of.lpstrFilter=filter;of.Flags=OFN_FILEMUSTEXIST|OFN_PATHMUSTEXIST|OFN_NOCHANGEDIR|OFN_EXPLORER;
    if(GetOpenFileNameW(&of))return fs::path(filename.data());return {};
}
void runExtractor(const fs::path& exe,const fs::path& source,const fs::path& dest){
    SECURITY_ATTRIBUTES sa{sizeof(sa),nullptr,TRUE}; Handle log;log.h=CreateFileW((root/L"setup-extraction.log").c_str(),GENERIC_WRITE,FILE_SHARE_READ,&sa,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
    if(log.h==INVALID_HANDLE_VALUE)throw std::runtime_error("Cannot create setup-extraction.log.");
    Handle input;input.h=CreateFileW(L"NUL",GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE,&sa,OPEN_EXISTING,0,nullptr);
    if(input.h==INVALID_HANDLE_VALUE)throw std::runtime_error("Cannot open extractor input.");
    STARTUPINFOW si{};si.cb=sizeof(si);si.dwFlags=STARTF_USESTDHANDLES;si.hStdOutput=log.h;si.hStdError=log.h;si.hStdInput=input.h;
    PROCESS_INFORMATION pi{};
    std::wstring cmd=quote(exe.wstring())+L" vfs dump "+quote(source.wstring())+L" "+quote(dest.wstring());
    if(!CreateProcessW(exe.c_str(),cmd.data(),nullptr,nullptr,TRUE,CREATE_NO_WINDOW,nullptr,exe.parent_path().c_str(),&si,&pi))throw std::runtime_error("Cannot start ReXGlue extractor.");
    Handle process{pi.hProcess},thread{pi.hThread};
    if(WaitForSingleObject(process.h,INFINITE)!=WAIT_OBJECT_0)throw std::runtime_error("Waiting for extractor failed.");
    DWORD code=1;if(!GetExitCodeProcess(process.h,&code)||code!=0)throw std::runtime_error("Extraction failed. See setup-extraction.log.");
}
struct Stage {fs::path path; ~Stage(){if(!path.empty()){std::error_code ec;fs::remove_all(path,ec);}}};

fs::path exeRoot(){
    std::vector<wchar_t> b(32768); auto n=GetModuleFileNameW(nullptr,b.data(),static_cast<DWORD>(b.size()));
    if(!n || n>=b.size()) throw std::runtime_error("Cannot locate skull.exe.");
    return fs::path(std::wstring(b.data(),n)).parent_path();
}
std::string utf8(const fs::path& p){ auto s=p.u8string();return std::string(s.begin(),s.end()); }
std::wstring wide(const char* s){std::wstring w;while(*s)w+=static_cast<unsigned char>(*s++);return w;}
fs::path pickFolder(){
    auto hr=CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED|COINIT_DISABLE_OLE1DDE);
    if(FAILED(hr))throw std::runtime_error("Cannot initialize the folder picker.");
    struct Com {~Com(){CoUninitialize();}} com;
    IFileDialog* d=nullptr;
    if(FAILED(CoCreateInstance(CLSID_FileOpenDialog,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&d)))) throw std::runtime_error("Cannot open the folder picker.");
    struct Release {IFileDialog* p;~Release(){p->Release();}} release{d};
    FILEOPENDIALOGOPTIONS opt{}; d->GetOptions(&opt);
    d->SetOptions(opt|FOS_PICKFOLDERS|FOS_FORCEFILESYSTEM|FOS_PATHMUSTEXIST);
    d->SetTitle(L"Select the folder containing default.xex");
    hr=d->Show(nullptr);if(hr==HRESULT_FROM_WIN32(ERROR_CANCELLED))return {};if(FAILED(hr))throw std::runtime_error("Folder picker failed.");
    IShellItem* item=nullptr;if(FAILED(d->GetResult(&item)))throw std::runtime_error("Cannot read selected folder.");
    PWSTR path=nullptr; hr=item->GetDisplayName(SIGDN_FILESYSPATH,&path);item->Release();if(FAILED(hr))throw std::runtime_error("Cannot resolve selected folder.");
    fs::path out(path);CoTaskMemFree(path);return out;
}
void copyTree(const fs::path& from,const fs::path& to){
    if(GetFileAttributesW(from.c_str())&FILE_ATTRIBUTE_REPARSE_POINT)throw std::runtime_error("Choose a real folder, not a junction or link.");
    for(auto const& entry:fs::recursive_directory_iterator(from)){
        auto attrs=GetFileAttributesW(entry.path().c_str());
        if(attrs==INVALID_FILE_ATTRIBUTES || (attrs&FILE_ATTRIBUTE_REPARSE_POINT))throw std::runtime_error("Linked or inaccessible assets are not supported.");
        auto dest=to/entry.path().lexically_relative(from);
        if(entry.is_directory())fs::create_directories(dest);
        else if(entry.is_regular_file())fs::copy_file(entry.path(),dest);
        else throw std::runtime_error("Unexpected entry in asset directory.");
    }
}
fs::path import(const fs::path& source,const std::string& expected){
    auto dest=root/L"assets";auto package=root/L"raskulls_package";
    if(fs::exists(dest)){verifyAssets(dest,expected);return dest;}
    auto staging=root/(L".setup-stage-"+std::to_wstring(GetCurrentProcessId())+L"-"+std::to_wstring(GetTickCount64()));
    if(fs::is_directory(source)){
        verifyAssets(source,expected);
        auto canonicalSource=fs::canonical(source);auto canonicalRoot=fs::canonical(root);
        for(auto ancestor=canonicalRoot;;ancestor=ancestor.parent_path()){
            if(fs::equivalent(ancestor,canonicalSource))throw std::runtime_error("Choose an asset folder that does not contain the installation folder.");
            if(ancestor==ancestor.parent_path())break;
        }
    }
    if(!fs::create_directory(staging))throw std::runtime_error("Cannot create setup staging directory.");
    Stage stage{staging};auto extracted=stage.path/L"assets";fs::create_directory(extracted);
    bool packageInput=fs::is_regular_file(source);
    if(packageInput){
        auto tool=root/L"tools"/L"rexglue.exe";
        if(!fs::is_regular_file(tool))throw std::runtime_error("Missing tools/rexglue.exe. Install the matching extraction tool beside the game.");
        if(fs::exists(package)&&hashFile(package)!=hashFile(source))throw std::runtime_error("A different original package exists. It will not be overwritten.");
        runExtractor(tool,source,extracted);
    }else if(fs::is_directory(source)){copyTree(source,extracted);}
    else throw std::runtime_error("Choose a valid original package or extracted game folder.");
    verifyAssets(extracted,expected);
    bool added=false;
    if(packageInput&&!fs::exists(package)){auto temp=stage.path/L"package";fs::copy_file(source,temp);fs::rename(temp,package);added=true;}
    try{fs::rename(extracted,dest);}catch(...){if(added){std::error_code ec;fs::remove(package,ec);}throw;}
    return dest;
}
fs::path prompt(){
    int answer=MessageBoxW(nullptr,L"Game files not found.\n\nYes: select your original XBLA package.\nNo: select an extracted game folder.\nCancel: exit.",L"Raskulls PC - First-time setup",MB_YESNOCANCEL|MB_ICONINFORMATION|MB_SETFOREGROUND);
    if(answer==IDYES)return pick(L"Select your original Raskulls XBLA package",L"All files\0*.*\0\0");
    if(answer==IDNO)return pickFolder();return {};
}
// Portable assets take priority; fallback supports the original development tree.
fs::path locate(const std::string& expected,bool allowDev){
    auto local=root/L"assets";
    if(fs::exists(local)){verifyAssets(local,expected);return local;}
    if(allowDev && root.parent_path().filename()==L"build" && root.parent_path().parent_path().filename()==L"out"){auto dev=(root/L".."/L".."/L".."/L"assets").lexically_normal();if(fs::is_regular_file(dev/L"default.xex")){verifyAssets(dev,expected);return dev;}}
    return {};
}
} // namespace raskulls_setup
