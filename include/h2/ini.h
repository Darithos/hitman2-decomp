// Hot-reload helper for h2re.ini: lets a hook re-read its switches while the game runs.
//   static h2::IniWatch g_watch;
//   if (g_watch.Changed()) LoadConfig();      // true on the first call and whenever the file's write time changed
// Checks the file at most every 500 ms, so it is cheap enough for a per-call hook.
#pragma once
#include <windows.h>

namespace h2 {

struct IniWatch {
    FILETIME last{};
    DWORD    lastCheck = 0;
    bool     first     = true;

    bool Changed(const char* path = ".\\h2re.ini") {
        const DWORD now = GetTickCount();
        if (!first && now - lastCheck < 500) return false;
        lastCheck = now;
        WIN32_FILE_ATTRIBUTE_DATA d;
        if (!GetFileAttributesExA(path, GetFileExInfoStandard, &d)) { const bool f = first; first = false; return f; }
        if (!first && CompareFileTime(&d.ftLastWriteTime, &last) == 0) return false;
        first = false;
        last  = d.ftLastWriteTime;
        return true;
    }
};

} // namespace h2
