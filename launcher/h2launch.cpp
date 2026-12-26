// h2launch -- start a (32-bit) program suspended, load h2hook.dll into it, then let it run.
//
//   h2launch.exe [target.exe]        target defaults to hitman2.exe next to this launcher.
//                                    h2hook.dll is looked up next to this launcher.
//
// The target's working directory is its own folder (the game expects that). The DLL writes h2re.log there.
// Why a launcher instead of a proxy DLL: the game folder already carries third-party d3d8/ddraw wrappers, and a
// launcher leaves every game file untouched. Nothing is written to the game's files or registry.
#include <windows.h>
#include <cstdio>
#include <string>

static std::string DirOf(const std::string& p) {
    size_t i = p.find_last_of("\\/");
    return i == std::string::npos ? "." : p.substr(0, i);
}

static std::string FullPath(const std::string& p) {
    char buf[MAX_PATH];
    DWORD n = GetFullPathNameA(p.c_str(), MAX_PATH, buf, nullptr);
    return n ? std::string(buf, n) : p;
}

static int Fail(const char* msg, DWORD err = 0, PROCESS_INFORMATION* pi = nullptr) {
    fprintf(stderr, "h2launch: %s", msg);
    if (err) fprintf(stderr, " (Windows error %lu)", err);
    fprintf(stderr, "\n");
    if (pi && pi->hProcess) TerminateProcess(pi->hProcess, 1);     // never leave a half-started game behind
    fprintf(stderr, "Press Enter to close...\n");
    getchar();
    return 1;
}

int main(int argc, char** argv) {
    char self[MAX_PATH];
    GetModuleFileNameA(nullptr, self, MAX_PATH);
    const std::string here = DirOf(self);
    const std::string dll  = here + "\\h2hook.dll";
    const std::string exe  = FullPath(argc > 1 ? argv[1] : here + "\\hitman2.exe");
    const std::string cwd  = DirOf(exe);

    if (GetFileAttributesA(dll.c_str()) == INVALID_FILE_ATTRIBUTES) return Fail(("hook DLL not found: " + dll).c_str());
    if (GetFileAttributesA(exe.c_str()) == INVALID_FILE_ATTRIBUTES) return Fail(("program not found: " + exe).c_str());

    STARTUPINFOA si{}; si.cb = sizeof(si);
    PROCESS_INFORMATION pi{};
    std::string cmd = "\"" + exe + "\"";
    if (!CreateProcessA(exe.c_str(), cmd.data(), nullptr, nullptr, FALSE, CREATE_SUSPENDED, nullptr, cwd.c_str(), &si, &pi))
        return Fail("CreateProcess failed", GetLastError());

    // The DLL sets this event when its hooks are installed; the game stays suspended until then (see the end of main).
    char evName[64];
    sprintf_s(evName, "Local\\h2hook_ready_%lu", pi.dwProcessId);
    HANDLE ready = CreateEventA(nullptr, TRUE, FALSE, evName);

    // Write the DLL path into the target and run LoadLibraryA there. kernel32 sits at the same address in every
    // process of the same bitness, so our LoadLibraryA address is valid in the target.
    SIZE_T len = dll.size() + 1;
    void* remote = VirtualAllocEx(pi.hProcess, nullptr, len, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (!remote || !WriteProcessMemory(pi.hProcess, remote, dll.c_str(), len, nullptr))
        return Fail("could not write the DLL path into the target", GetLastError(), &pi);

    auto loadLib = reinterpret_cast<LPTHREAD_START_ROUTINE>(GetProcAddress(GetModuleHandleA("kernel32.dll"), "LoadLibraryA"));
    HANDLE th = CreateRemoteThread(pi.hProcess, nullptr, 0, loadLib, remote, 0, nullptr);
    if (!th) return Fail("CreateRemoteThread failed (is the target 32-bit and is this launcher 32-bit?)", GetLastError(), &pi);

    if (WaitForSingleObject(th, 15000) != WAIT_OBJECT_0) return Fail("LoadLibrary in the target did not finish within 15 s", 0, &pi);
    DWORD loaded = 0;
    GetExitCodeThread(th, &loaded);                  // low 32 bits of the returned HMODULE; 0 = load failed
    CloseHandle(th);
    VirtualFreeEx(pi.hProcess, remote, 0, MEM_RELEASE);
    if (!loaded) return Fail(("the target could not load " + dll).c_str(), 0, &pi);

    // Hooks first, THEN the game's first instruction: its static initialisers (class registration) must not race the hook installation.
    if (ready) {
        if (WaitForSingleObject(ready, 20000) != WAIT_OBJECT_0) fprintf(stderr, "h2launch: the hooks did not report ready within 20 s; starting the game anyway\n");
        CloseHandle(ready);
    }
    ResumeThread(pi.hThread);
    printf("h2launch: %s started (pid %lu) with %s loaded at 0x%08lX\n", exe.c_str(), pi.dwProcessId, dll.c_str(), loaded);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return 0;
}
