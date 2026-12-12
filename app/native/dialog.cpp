// Подмена системных окон «Открыть» и «Сохранить».
// COM-обёртка вокруг настоящего диалога из comdlg32: все настройки передаются настоящему объекту,
// а Show() вместо него запускает MacExplorer.exe --pick. При любом сбое открывается обычное окно Windows.
#include <windows.h>
#include <shobjidl.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <new>
#include <string>
#include <vector>

static long g_objects = 0;

typedef HRESULT(STDAPICALLTYPE* GetClassObjectFn)(REFCLSID, REFIID, void**);

static std::wstring TakeString(LPWSTR s)
{
    std::wstring r = s ? s : L"";
    if (s) CoTaskMemFree(s);
    return r;
}

static std::wstring PathOf(IShellItem* item)
{
    LPWSTR s = nullptr;
    if (!item || FAILED(item->GetDisplayName(SIGDN_FILESYSPATH, &s))) return L"";
    return TakeString(s);
}

static std::wstring OneLine(LPCWSTR s)
{
    std::wstring r = s ? s : L"";
    for (auto& c : r) if (c == L'\r' || c == L'\n') c = L' ';
    return r;
}

// Позволяет получить IShellItem для файла, которого ещё нет (сохранение).
class FileData : public IFileSystemBindData
{
    long refs = 1;
    WIN32_FIND_DATAW data = {};
public:
    FileData() { data.dwFileAttributes = FILE_ATTRIBUTE_NORMAL; }
    IFACEMETHODIMP QueryInterface(REFIID iid, void** out)
    {
        if (iid == IID_IUnknown || iid == IID_IFileSystemBindData) { *out = this; AddRef(); return S_OK; }
        *out = nullptr; return E_NOINTERFACE;
    }
    IFACEMETHODIMP_(ULONG) AddRef() { return InterlockedIncrement(&refs); }
    IFACEMETHODIMP_(ULONG) Release() { long n = InterlockedDecrement(&refs); if (!n) delete this; return n; }
    IFACEMETHODIMP SetFindData(const WIN32_FIND_DATAW* p) { data = *p; return S_OK; }
    IFACEMETHODIMP GetFindData(WIN32_FIND_DATAW* p) { *p = data; return S_OK; }
};

static HRESULT ItemFor(const std::wstring& path, IShellItem** out)
{
    *out = nullptr;
    HRESULT hr = SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(out));
    if (SUCCEEDED(hr)) return hr;
    IBindCtx* bc = nullptr;
    hr = CreateBindCtx(0, &bc);
    if (FAILED(hr)) return hr;
    FileData* fd = new (std::nothrow) FileData();
    if (fd)
    {
        bc->RegisterObjectParam((LPOLESTR)STR_FILE_SYS_BIND_DATA, fd);
        hr = SHCreateItemFromParsingName(path.c_str(), bc, IID_PPV_ARGS(out));
        fd->Release();
    }
    else hr = E_OUTOFMEMORY;
    bc->Release();
    return hr;
}

static std::wstring ExePath()
{
    wchar_t buf[2048];
    DWORD size = sizeof(buf);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\MacExplorer", L"Exe", RRF_RT_REG_SZ, nullptr, buf, &size) != ERROR_SUCCESS) return L"";
    return buf;
}

static std::wstring HostExe()
{
    wchar_t buf[2048] = {};
    GetModuleFileNameW(nullptr, buf, 2047);
    return PathFindFileNameW(buf);
}

static bool ReadAll(const std::wstring& path, std::wstring& text)
{
    HANDLE f = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    DWORD size = GetFileSize(f, nullptr), got = 0;
    std::vector<char> data(size + 2, 0);
    bool ok = size >= 2 && size < (1u << 24) && ReadFile(f, data.data(), size, &got, nullptr) && got == size;
    CloseHandle(f);
    if (!ok) return false;
    const wchar_t* w = (const wchar_t*)data.data();
    if (*w == 0xFEFF) w++;
    text = w;
    return true;
}

static void WriteAll(const std::wstring& path, const std::wstring& text)
{
    HANDLE f = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_TEMPORARY, nullptr);
    if (f == INVALID_HANDLE_VALUE) return;
    DWORD done;
    wchar_t bom = 0xFEFF;
    WriteFile(f, &bom, 2, &done, nullptr);
    WriteFile(f, text.c_str(), (DWORD)(text.size() * 2), &done, nullptr);
    CloseHandle(f);
}

// Журнал: в какой программе подключалась замена и чем всё кончилось (%LOCALAPPDATA%\MacExplorer\dialog\log.txt)
static void Log(const std::wstring& what)
{
    wchar_t dir[MAX_PATH] = {};
    if (!GetEnvironmentVariableW(L"LOCALAPPDATA", dir, MAX_PATH - 40)) return;
    std::wstring path = std::wstring(dir) + L"\\MacExplorer\\dialog\\log.txt";
    WIN32_FILE_ATTRIBUTE_DATA a;
    bool large = GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &a) && a.nFileSizeLow > 200000;
    HANDLE f = CreateFileW(path.c_str(), large ? GENERIC_WRITE : FILE_APPEND_DATA, FILE_SHARE_READ, nullptr, large ? CREATE_ALWAYS : OPEN_ALWAYS, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE) return;
    SYSTEMTIME t;
    GetLocalTime(&t);
    wchar_t when[32];
    swprintf_s(when, L"%02d.%02d %02d:%02d:%02d ", t.wDay, t.wMonth, t.wHour, t.wMinute, t.wSecond);
    std::wstring line = when + HostExe() + L": " + what + L"\r\n";
    char utf[2048];
    int n = WideCharToMultiByte(CP_UTF8, 0, line.c_str(), (int)line.size(), utf, sizeof(utf), nullptr, nullptr);
    DWORD done;
    WriteFile(f, utf, n, &done, nullptr);
    CloseHandle(f);
}

struct Filter { std::wstring name, spec; };
struct Sink { DWORD cookie; IFileDialogEvents* events; };

template <class I>
class Dialog : public I
{
protected:
    long refs = 1;
    IFileDialog* real;
    const bool save;

    std::vector<Filter> filters;
    std::vector<Sink> sinks;
    std::wstring title, okLabel, nameLabel, name, folder, defaultFolder, defaultExt, guid;
    UINT typeIndex = 0;
    bool customized = false;   // программа добавляет в окно свои элементы — тогда только настоящее окно

    bool mine = false;         // результат получен из нашего окна
    std::vector<std::wstring> results;
    std::wstring resultFolder, resultName;
    HANDLE picker = nullptr;
    bool closed = false;
    HRESULT closeResult = S_OK;

public:
    Dialog(IFileDialog* r, bool s) : real(r), save(s) { InterlockedIncrement(&g_objects); }
    virtual ~Dialog()
    {
        for (auto& s : sinks) s.events->Release();
        real->Release();
        InterlockedDecrement(&g_objects);
    }

    IFACEMETHODIMP QueryInterface(REFIID iid, void** out)
    {
        if (!out) return E_POINTER;
        if (iid == IID_IUnknown || iid == IID_IModalWindow || iid == IID_IFileDialog || iid == __uuidof(I))
        {
            *out = static_cast<I*>(this);
            this->AddRef();
            return S_OK;
        }
        if (iid == IID_IFileDialogCustomize) customized = true;   // только для журнала
        return real->QueryInterface(iid, out);
    }
    IFACEMETHODIMP_(ULONG) AddRef() { return InterlockedIncrement(&refs); }
    IFACEMETHODIMP_(ULONG) Release() { long n = InterlockedDecrement(&refs); if (!n) delete this; return n; }

    IFACEMETHODIMP Show(HWND owner)
    {
        mine = false;
        closed = false;
        std::wstring exe = ExePath();
        std::wstring kind = save ? L"сохранение" : L"открытие";
        if (customized) kind += L" (со своими элементами программы)";
        if (_wcsicmp(HostExe().c_str(), L"MacExplorer.exe") == 0) return real->Show(owner);
        if (exe.empty() || !PathFileExistsW(exe.c_str()))
        {
            Log(kind + L": окно Windows, не найден MacExplorer.exe " + exe);
            return real->Show(owner);
        }
        if (GetAsyncKeyState(VK_SHIFT) & 0x8000)   // Shift — обычное окно Windows
        {
            Log(kind + L": окно Windows, зажат Shift");
            return real->Show(owner);
        }
        Log(kind + L": окно MacExplorer");

        for (;;)
        {
            int answer = Pick(exe, owner);
            if (closed) return closeResult;
            if (answer < 0) { Log(kind + L": наше окно не запустилось, открыто окно Windows"); return real->Show(owner); }
            if (answer == 0) return HRESULT_FROM_WIN32(ERROR_CANCELLED);
            mine = true;
            bool accepted = true;
            std::vector<Sink> copy = sinks;
            for (auto& s : copy)
                if (s.events->OnFileOk(this) == S_FALSE) accepted = false;
            if (closed) return closeResult;
            if (accepted) return S_OK;
            mine = false;              // программа отвергла выбор — показываем окно снова
            folder = resultFolder;
            name = resultName;
        }
    }

    // 1 — выбрано, 0 — отменено, -1 — наше окно не сработало
    int Pick(const std::wstring& exe, HWND owner)
    {
        wchar_t dir[MAX_PATH], file[MAX_PATH];
        if (!GetTempPathW(MAX_PATH, dir) || !GetTempFileNameW(dir, L"mxp", 0, file)) return -1;
        std::wstring request = file, response = request + L".out";

        FILEOPENDIALOGOPTIONS options = 0;
        real->GetOptions(&options);
        HWND top = owner ? GetAncestor(owner, GA_ROOT) : nullptr;

        std::wstring t = L"mode=";
        t += save ? L"save\n" : L"open\n";
        t += L"options=" + std::to_wstring((unsigned long)options) + L"\n";
        t += L"owner=" + std::to_wstring((unsigned long long)(UINT_PTR)top) + L"\n";
        t += L"client=" + HostExe() + L"\n";
        t += L"guid=" + guid + L"\n";
        t += L"title=" + title + L"\n";
        t += L"ok=" + okLabel + L"\n";
        t += L"label=" + nameLabel + L"\n";
        t += L"name=" + name + L"\n";
        t += L"folder=" + folder + L"\n";
        t += L"defaultfolder=" + defaultFolder + L"\n";
        t += L"defext=" + defaultExt + L"\n";
        t += L"type=" + std::to_wstring(typeIndex) + L"\n";
        for (auto& f : filters) t += L"filter=" + f.name + L"\t" + f.spec + L"\n";
        WriteAll(request, t);

        std::wstring cmd = L"\"" + exe + L"\" --pick \"" + request + L"\" \"" + response + L"\"";
        std::vector<wchar_t> line(cmd.begin(), cmd.end());
        line.push_back(0);
        STARTUPINFOW si = { sizeof(si) };
        PROCESS_INFORMATION pi = {};
        if (!CreateProcessW(exe.c_str(), line.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi))
        {
            DeleteFileW(request.c_str());
            return -1;
        }
        CloseHandle(pi.hThread);
        AllowSetForegroundWindow(pi.dwProcessId);
        picker = pi.hProcess;
        bool disabled = top && IsWindowEnabled(top);
        if (disabled) EnableWindow(top, FALSE);

        // пока окно открыто, поток программы продолжает обрабатывать свои сообщения
        bool quit = false;
        int quitCode = 0;
        while (!quit)
        {
            DWORD w = MsgWaitForMultipleObjects(1, &pi.hProcess, FALSE, INFINITE, QS_ALLINPUT);
            if (w != WAIT_OBJECT_0 + 1) break;
            MSG msg;
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE))
            {
                if (msg.message == WM_QUIT) { quit = true; quitCode = (int)msg.wParam; break; }
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        }
        if (quit) { TerminateProcess(pi.hProcess, 0); PostQuitMessage(quitCode); }
        picker = nullptr;
        CloseHandle(pi.hProcess);
        if (disabled && IsWindow(top)) EnableWindow(top, TRUE);

        std::wstring answer;
        bool read = ReadAll(response, answer);
        DeleteFileW(request.c_str());
        DeleteFileW(response.c_str());
        if (quit) return 0;
        if (!read) return -1;

        results.clear();
        resultFolder.clear();
        resultName.clear();
        bool ok = false;
        size_t at = 0;
        while (at < answer.size())
        {
            size_t end = answer.find(L'\n', at);
            if (end == std::wstring::npos) end = answer.size();
            std::wstring s = answer.substr(at, end - at);
            at = end + 1;
            if (!s.empty() && s.back() == L'\r') s.pop_back();
            if (s == L"ok") ok = true;
            else if (s.compare(0, 5, L"path=") == 0) results.push_back(s.substr(5));
            else if (s.compare(0, 7, L"folder=") == 0) resultFolder = s.substr(7);
            else if (s.compare(0, 5, L"name=") == 0) resultName = s.substr(5);
            else if (s.compare(0, 5, L"type=") == 0) typeIndex = (UINT)_wtoi(s.c_str() + 5);
        }
        return ok && !results.empty() ? 1 : 0;
    }

    IFACEMETHODIMP SetFileTypes(UINT count, const COMDLG_FILTERSPEC* specs)
    {
        HRESULT hr = real->SetFileTypes(count, specs);
        if (SUCCEEDED(hr) && specs)
        {
            filters.clear();
            for (UINT i = 0; i < count; i++)
            {
                std::wstring n = OneLine(specs[i].pszName);
                for (auto& c : n) if (c == L'\t') c = L' ';
                filters.push_back({ n, OneLine(specs[i].pszSpec) });
            }
        }
        return hr;
    }
    IFACEMETHODIMP SetFileTypeIndex(UINT i) { typeIndex = i; return real->SetFileTypeIndex(i); }
    IFACEMETHODIMP GetFileTypeIndex(UINT* i)
    {
        if (!mine) return real->GetFileTypeIndex(i);
        if (!i) return E_POINTER;
        *i = typeIndex ? typeIndex : 1;
        return S_OK;
    }
    IFACEMETHODIMP Advise(IFileDialogEvents* events, DWORD* cookie)
    {
        HRESULT hr = real->Advise(events, cookie);
        if (SUCCEEDED(hr) && events && cookie) { events->AddRef(); sinks.push_back({ *cookie, events }); }
        return hr;
    }
    IFACEMETHODIMP Unadvise(DWORD cookie)
    {
        for (size_t i = 0; i < sinks.size(); i++)
            if (sinks[i].cookie == cookie) { sinks[i].events->Release(); sinks.erase(sinks.begin() + i); break; }
        return real->Unadvise(cookie);
    }
    IFACEMETHODIMP SetOptions(FILEOPENDIALOGOPTIONS o) { return real->SetOptions(o); }
    IFACEMETHODIMP GetOptions(FILEOPENDIALOGOPTIONS* o) { return real->GetOptions(o); }
    IFACEMETHODIMP SetDefaultFolder(IShellItem* item) { defaultFolder = PathOf(item); return real->SetDefaultFolder(item); }
    IFACEMETHODIMP SetFolder(IShellItem* item) { folder = PathOf(item); return real->SetFolder(item); }
    IFACEMETHODIMP GetFolder(IShellItem** item)
    {
        if (!mine) return real->GetFolder(item);
        return item ? ItemFor(resultFolder, item) : E_POINTER;
    }
    IFACEMETHODIMP GetCurrentSelection(IShellItem** item)
    {
        if (!mine) return real->GetCurrentSelection(item);
        return GetResult(item);
    }
    IFACEMETHODIMP SetFileName(LPCWSTR n) { name = OneLine(n); return real->SetFileName(n); }
    IFACEMETHODIMP GetFileName(LPWSTR* n)
    {
        if (!mine) return real->GetFileName(n);
        return n ? SHStrDupW(resultName.c_str(), n) : E_POINTER;
    }
    IFACEMETHODIMP SetTitle(LPCWSTR s) { title = OneLine(s); return real->SetTitle(s); }
    IFACEMETHODIMP SetOkButtonLabel(LPCWSTR s) { okLabel = OneLine(s); return real->SetOkButtonLabel(s); }
    IFACEMETHODIMP SetFileNameLabel(LPCWSTR s) { nameLabel = OneLine(s); return real->SetFileNameLabel(s); }
    IFACEMETHODIMP GetResult(IShellItem** item)
    {
        if (!mine) return real->GetResult(item);
        if (!item) return E_POINTER;
        return results.empty() ? E_UNEXPECTED : ItemFor(results[0], item);
    }
    IFACEMETHODIMP AddPlace(IShellItem* item, FDAP where) { return real->AddPlace(item, where); }
    IFACEMETHODIMP SetDefaultExtension(LPCWSTR s) { defaultExt = OneLine(s); return real->SetDefaultExtension(s); }
    IFACEMETHODIMP Close(HRESULT hr)
    {
        if (!picker) return real->Close(hr);
        closed = true;
        closeResult = hr;
        TerminateProcess(picker, 0);
        return S_OK;
    }
    IFACEMETHODIMP SetClientGuid(REFGUID g)
    {
        wchar_t s[64] = {};
        StringFromGUID2(g, s, 64);
        guid = s;
        return real->SetClientGuid(g);
    }
    IFACEMETHODIMP ClearClientData() { return real->ClearClientData(); }
    IFACEMETHODIMP SetFilter(IShellItemFilter* f) { return real->SetFilter(f); }
};

class OpenDialog : public Dialog<IFileOpenDialog>
{
public:
    OpenDialog(IFileDialog* r) : Dialog(r, false) {}

    IFACEMETHODIMP GetResults(IShellItemArray** out)
    {
        if (!mine)
        {
            IFileOpenDialog* o = nullptr;
            HRESULT hr = real->QueryInterface(IID_PPV_ARGS(&o));
            if (FAILED(hr)) return hr;
            hr = o->GetResults(out);
            o->Release();
            return hr;
        }
        if (!out) return E_POINTER;
        *out = nullptr;
        std::vector<PIDLIST_ABSOLUTE> ids;
        for (auto& p : results)
        {
            IShellItem* item = nullptr;
            PIDLIST_ABSOLUTE id = nullptr;
            if (SUCCEEDED(ItemFor(p, &item)))
            {
                if (SUCCEEDED(SHGetIDListFromObject(item, &id))) ids.push_back(id);
                item->Release();
            }
        }
        HRESULT hr = ids.empty() ? E_FAIL
            : SHCreateShellItemArrayFromIDLists((UINT)ids.size(), (PCIDLIST_ABSOLUTE_ARRAY)ids.data(), out);
        for (auto id : ids) CoTaskMemFree(id);
        return hr;
    }
    IFACEMETHODIMP GetSelectedItems(IShellItemArray** out)
    {
        if (mine) return GetResults(out);
        IFileOpenDialog* o = nullptr;
        HRESULT hr = real->QueryInterface(IID_PPV_ARGS(&o));
        if (FAILED(hr)) return hr;
        hr = o->GetSelectedItems(out);
        o->Release();
        return hr;
    }
};

class SaveDialog : public Dialog<IFileSaveDialog>
{
    template <class F> HRESULT Real(F f)
    {
        IFileSaveDialog* s = nullptr;
        HRESULT hr = real->QueryInterface(IID_PPV_ARGS(&s));
        if (FAILED(hr)) return hr;
        hr = f(s);
        s->Release();
        return hr;
    }
public:
    SaveDialog(IFileDialog* r) : Dialog(r, true) {}

    IFACEMETHODIMP SetSaveAsItem(IShellItem* item)
    {
        std::wstring p = PathOf(item);
        if (!p.empty())
        {
            std::vector<wchar_t> dir(p.begin(), p.end());
            dir.push_back(0);
            name = PathFindFileNameW(p.c_str());
            if (PathRemoveFileSpecW(dir.data())) folder = dir.data();
        }
        return Real([&](IFileSaveDialog* s) { return s->SetSaveAsItem(item); });
    }
    IFACEMETHODIMP SetProperties(IPropertyStore* p)
    {
        customized = true;
        return Real([&](IFileSaveDialog* s) { return s->SetProperties(p); });
    }
    IFACEMETHODIMP SetCollectedProperties(IPropertyDescriptionList* l, BOOL append)
    {
        customized = true;
        return Real([&](IFileSaveDialog* s) { return s->SetCollectedProperties(l, append); });
    }
    IFACEMETHODIMP GetProperties(IPropertyStore** p) { return Real([&](IFileSaveDialog* s) { return s->GetProperties(p); }); }
    IFACEMETHODIMP ApplyProperties(IShellItem* item, IPropertyStore* store, HWND w, IFileOperationProgressSink* sink)
    {
        return Real([&](IFileSaveDialog* s) { return s->ApplyProperties(item, store, w, sink); });
    }
};

class Factory : public IClassFactory
{
    long refs = 1;
    IClassFactory* real;
    const bool save;
public:
    Factory(IClassFactory* r, bool s) : real(r), save(s) { InterlockedIncrement(&g_objects); }
    virtual ~Factory() { real->Release(); InterlockedDecrement(&g_objects); }
    IFACEMETHODIMP QueryInterface(REFIID iid, void** out)
    {
        if (iid == IID_IUnknown || iid == IID_IClassFactory) { *out = this; AddRef(); return S_OK; }
        *out = nullptr; return E_NOINTERFACE;
    }
    IFACEMETHODIMP_(ULONG) AddRef() { return InterlockedIncrement(&refs); }
    IFACEMETHODIMP_(ULONG) Release() { long n = InterlockedDecrement(&refs); if (!n) delete this; return n; }
    IFACEMETHODIMP CreateInstance(IUnknown* outer, REFIID iid, void** out)
    {
        if (!out) return E_POINTER;
        *out = nullptr;
        if (outer) return real->CreateInstance(outer, iid, out);
        IFileDialog* dialog = nullptr;
        HRESULT hr = real->CreateInstance(nullptr, IID_PPV_ARGS(&dialog));
        if (FAILED(hr)) return hr;
        Log(save ? L"замена подключена (сохранение)" : L"замена подключена (открытие)");
        IUnknown* wrapper = nullptr;
        if (save) { auto* d = new (std::nothrow) SaveDialog(dialog); if (d) wrapper = static_cast<IFileSaveDialog*>(d); }
        else { auto* d = new (std::nothrow) OpenDialog(dialog); if (d) wrapper = static_cast<IFileOpenDialog*>(d); }
        if (!wrapper) { dialog->Release(); return E_OUTOFMEMORY; }
        hr = wrapper->QueryInterface(iid, out);
        wrapper->Release();
        return hr;
    }
    IFACEMETHODIMP LockServer(BOOL lock) { return real->LockServer(lock); }
};

STDAPI DllGetClassObject(REFCLSID clsid, REFIID iid, LPVOID* out)
{
    HMODULE comdlg = LoadLibraryExW(L"comdlg32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!comdlg) return CLASS_E_CLASSNOTAVAILABLE;
    auto get = (GetClassObjectFn)GetProcAddress(comdlg, "DllGetClassObject");
    if (!get) return CLASS_E_CLASSNOTAVAILABLE;
    bool save = IsEqualCLSID(clsid, CLSID_FileSaveDialog) != 0;
    if (!save && !IsEqualCLSID(clsid, CLSID_FileOpenDialog)) return get(clsid, iid, out);
    IClassFactory* real = nullptr;
    HRESULT hr = get(clsid, IID_IClassFactory, (void**)&real);
    if (FAILED(hr)) return hr;
    Factory* f = new (std::nothrow) Factory(real, save);
    if (!f) { real->Release(); return E_OUTOFMEMORY; }
    hr = f->QueryInterface(iid, out);
    f->Release();
    return hr;
}

STDAPI DllCanUnloadNow()
{
    return g_objects ? S_FALSE : S_OK;
}
