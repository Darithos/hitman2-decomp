// [decomp] switch: runtime on/off for every lab-verified reimplementation (include/h2/decomp.h has the ini syntax).
//
// Nothing is hooked until h2re.ini asks for it. The first request for a function validates the running game's bytes against the pristine
// exe (hash of the whole body), creates a MinHook hook on it and enables it; turning it off disables the hook (the original bytes come back),
// turning it on again re-enables the same hook. All changes of one reload are applied in ONE MinHook batch (the game's threads are frozen once).
#include <windows.h>
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include "MinHook.h"
#include "h2/decomp.h"
#include "h2/hook.h"
#include "h2/ini.h"

namespace h2 {
namespace {

std::string Lower(std::string s) {
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

std::string Trim(const std::string& s) {
    size_t a = 0, b = s.size();
    while (a < b && (s[a] == ' ' || s[a] == '\t')) ++a;
    while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t')) --b;
    return s.substr(a, b - a);
}

std::string AddrKey(uintptr_t a) {
    char k[16];
    sprintf_s(k, "%08x", static_cast<unsigned>(a));
    return k;
}

// "0043b920" / "0x0043B920" -> normalised 8-digit lower-case key; empty if the text is not an address.
std::string AsAddressKey(const std::string& key) {
    std::string k = key;
    if (k.size() > 2 && k[0] == '0' && k[1] == 'x') k = k.substr(2);
    if (k.size() != 8) return std::string();
    for (char c : k) if (!std::isxdigit(static_cast<unsigned char>(c))) return std::string();
    return k;
}

bool GroupMatches(const DecompEntry& e, const std::string& g) {
    const size_t plus = g.find('+');                      // "played+tier1": both parts must match
    if (plus != std::string::npos) return GroupMatches(e, g.substr(0, plus)) && GroupMatches(e, g.substr(plus + 1));
    if (g == Lower(e.area) || g == Lower(e.cls)) return true;
    if (g.size() == 5 && g.compare(0, 4, "tier") == 0) return g[4] == static_cast<char>('0' + e.tier);
    if (g == "x87") return (e.flags & kDecompX87) != 0;
    if (g == "played") return (e.flags & kDecompPlayed) != 0;
    if (g == "retrisk") return (e.flags & kDecompRetRisk) != 0;
    if (g == "ready") return (e.flags & kDecompPlayed) != 0 && (e.flags & kDecompRetRisk) == 0;
    return false;
}

bool IsKnownGroup(const std::string& g, const DecompEntry* t, size_t n) {
    for (size_t i = 0; i < n; ++i) if (GroupMatches(t[i], g)) return true;
    return false;
}

uint32_t Fnv1a(const uint8_t* p, size_t n) {
    uint32_t h = 0x811C9DC5u;
    for (size_t i = 0; i < n; ++i) h = (h ^ p[i]) * 0x01000193u;
    return h;
}

} // namespace

void DecompParse(const char* section, size_t length, DecompIni* out, std::vector<std::string>* warnings) {
    *out = DecompIni();
    if (!section) return;
    // Lines are separated by NUL (GetPrivateProfileSection) or by newlines (tests, hand-written text).
    std::vector<std::string> lines;
    size_t start = 0;
    for (size_t i = 0; i <= length; ++i) {
        if (i == length || section[i] == '\0' || section[i] == '\n' || section[i] == '\r') {
            if (i > start) lines.emplace_back(section + start, i - start);
            start = i + 1;
        }
    }
    for (const std::string& raw : lines) {
        std::string line = Trim(raw);
        if (line.empty() || line[0] == ';' || line[0] == '#') continue;
        const size_t eq = line.find('=');
        if (eq == std::string::npos) { if (warnings) warnings->push_back("no '=' in line: " + line); continue; }
        std::string key = Lower(Trim(line.substr(0, eq)));
        std::string val = line.substr(eq + 1);
        const size_t semi = val.find(';');
        if (semi != std::string::npos) val.resize(semi);
        val = Lower(Trim(val));
        bool on;
        if (val == "on" || val == "true" || val == "yes") on = true;
        else if (val == "off" || val == "false" || val == "no") on = false;
        else {
            char* end = nullptr;
            const long v = std::strtol(val.c_str(), &end, 10);
            if (val.empty() || *end) { if (warnings) warnings->push_back("bad value for " + key + ": '" + val + "' (use 0 or 1)"); continue; }
            on = v != 0;
        }
        if (const std::string a = AsAddressKey(key); !a.empty()) key = a;
        if (key == "enabled") out->enabled = on;
        else if (key == "all") out->all = on;
        else out->keys.emplace_back(key, on);
    }
}

bool DecompWanted(const DecompEntry& e, const DecompIni& ini, const char** why) {
    auto reason = [&](const char* r) { if (why) *why = r; };
    if (!ini.enabled) { reason("Enabled=0"); return false; }
    const std::string name = Lower(e.name), addr = AddrKey(e.address);
    for (auto it = ini.keys.rbegin(); it != ini.keys.rend(); ++it)       // a function key wins; the last occurrence counts
        if (it->first == name || it->first == addr) { reason("function key"); return it->second; }
    bool on = false, off = false;
    for (const auto& kv : ini.keys) {
        if (kv.first.empty() || kv.first[0] != '@') continue;
        if (!GroupMatches(e, kv.first.substr(1))) continue;
        (kv.second ? on : off) = true;
    }
    if (off) { reason("group off"); return false; }
    if (on)  { reason("group"); return true; }
    if (ini.all) { reason("All=1"); return true; }
    reason("not selected");
    return false;
}

std::vector<std::string> DecompUnknownKeys(const DecompIni& ini) {
    size_t n;
    const DecompEntry* t = DecompTable(&n);
    std::vector<std::string> bad;
    for (const auto& kv : ini.keys) {
        bool known = false;
        if (!kv.first.empty() && kv.first[0] == '@') known = IsKnownGroup(kv.first.substr(1), t, n);
        else for (size_t i = 0; i < n && !known; ++i) known = kv.first == Lower(t[i].name) || kv.first == AddrKey(t[i].address);
        if (!known) bad.push_back(kv.first);
    }
    return bad;
}

namespace {

struct State {
    DecompState st = DecompState::Idle;
    bool        created = false;
    std::string failure;
};
std::vector<State> g_state;

// Every hooked function is entered through a small stub that counts the call, stamps a global sequence number and jumps on to the reimplementation:
//     push eax ; mov eax,1 ; lock xadd [g_seq],eax ; mov [g_last[i]],eax ; pop eax ; lock inc [g_hits[i]] ; (mov edx,eax) ; jmp impl
// (registers, the stack and the x87 state are untouched; the flags are dead at a function entry). The count shows in h2re_decomp.txt (h=),
// which is the proof that a verified function really ran in the game. g_last[i] = the sequence number of the most recent call of function i:
// when the game faults, DecompLogRecent() lists the hooked functions that ran last, whatever their call counts (a hot function cannot drown a rare one).
constexpr size_t kStubSize = 112;
uint32_t* g_hits = nullptr;
uint32_t* g_last = nullptr;
uint32_t  g_seq = 1;
uint8_t*  g_stubs = nullptr;
DecompIni g_lastIni;

bool EnsureCounters(size_t n) {
    if (g_hits) return true;
    g_hits = static_cast<uint32_t*>(VirtualAlloc(nullptr, n * sizeof(uint32_t), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    g_last = static_cast<uint32_t*>(VirtualAlloc(nullptr, n * sizeof(uint32_t), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    g_stubs = static_cast<uint8_t*>(VirtualAlloc(nullptr, n * kStubSize, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    return g_hits && g_last && g_stubs;
}

void* MakeStub(size_t i, void* impl) {
    uint8_t* s = g_stubs + i * kStubSize;
    uint8_t* c = s;
    auto put32 = [&](uintptr_t v) { const uint32_t w = static_cast<uint32_t>(v); memcpy(c, &w, 4); c += 4; };
    *c++ = 0x50;                                                      // push eax
    *c++ = 0xB8; put32(1);                                            // mov eax, 1
    *c++ = 0xF0; *c++ = 0x0F; *c++ = 0xC1; *c++ = 0x05; put32(reinterpret_cast<uintptr_t>(&g_seq));   // lock xadd [g_seq], eax   (eax = this call's number)
    *c++ = 0xA3; put32(reinterpret_cast<uintptr_t>(&g_last[i]));      // mov [g_last[i]], eax
    *c++ = 0x58;                                                      // pop eax
    *c++ = 0xF0; *c++ = 0xFF; *c++ = 0x05; put32(reinterpret_cast<uintptr_t>(&g_hits[i]));            // lock inc [g_hits[i]]
    size_t cnt = 0;
    const DecompEntry& te = DecompTable(&cnt)[i];
    const bool cdeclFn = (te.flags & kDecompCdecl) != 0;
    if (te.pres == 0 && !cdeclFn) {
        if (te.flags & kDecompEntryEax) { *c++ = 0x8B; *c++ = 0xD0; }      // mov edx, eax: the original may hand the caller's EAX back
        *c++ = 0xE9;
        const int32_t rel = static_cast<int32_t>(reinterpret_cast<uintptr_t>(impl) - (reinterpret_cast<uintptr_t>(c) + 4));
        memcpy(c, &rel, 4);
        return s;
    }
    // The original never writes ECX and/or EDX (a leaf), so its callers may count on them surviving the call (the game's compiler knew the callee).
    // A compiled reimplementation, and the entryEax stub itself, clobber them: wrap the call, saving both and restoring those the original preserved.
    //     push edx ; push ecx ; (mov edx,eax) ; N/4 x push dword [esp+N+8] (copies the stack arguments) ; call impl (pops them) ; pop ecx|lea ; pop edx|lea ; ret N
    // A __cdecl reimplementation (kDecompCdecl) always goes through this wrapper: a __cdecl callee owns its argument slots and today's compiler may use them as
    // scratch, while the game's caller may read its pushed values again before it drops them; with the copies the caller's slots change only if the original
    // changed them (which the lab would have to show). The stub drops the copies itself (lea esp,[esp+N]) and returns with a plain RET: the caller pops.
    *c++ = 0x52; *c++ = 0x51;
    if (te.flags & kDecompEntryEax) { *c++ = 0x8B; *c++ = 0xD0; }
    for (unsigned k = 0; k < te.argBytes / 4u; ++k) { *c++ = 0xFF; *c++ = 0x74; *c++ = 0x24; *c++ = static_cast<uint8_t>(te.argBytes + 8); }
    *c++ = 0xE8;
    {
        const int32_t rel = static_cast<int32_t>(reinterpret_cast<uintptr_t>(impl) - (reinterpret_cast<uintptr_t>(c) + 4));
        memcpy(c, &rel, 4); c += 4;
    }
    if (cdeclFn && te.argBytes) { *c++ = 0x8D; *c++ = 0x64; *c++ = 0x24; *c++ = te.argBytes; }      // lea esp,[esp+N] (flags untouched)
    if (te.pres & 1) *c++ = 0x59; else { *c++ = 0x8D; *c++ = 0x64; *c++ = 0x24; *c++ = 0x04; }      // pop ecx | lea esp,[esp+4]
    if (te.pres & 2) *c++ = 0x5A; else { *c++ = 0x8D; *c++ = 0x64; *c++ = 0x24; *c++ = 0x04; }      // pop edx | lea esp,[esp+4]
    if (te.argBytes && !cdeclFn) { *c++ = 0xC2; *c++ = static_cast<uint8_t>(te.argBytes); *c++ = 0; } else *c++ = 0xC3;
    return s;
}

// Is the address free to hook? On failure `why` says who owns it.
bool Unclaimed(const DecompEntry& e, std::string* why) {
    for (const HookEntry& h : Registry())
        if (h.address == e.address) { *why = std::string("owned by the built-in hook ") + h.name; return false; }
    if (TraceCovers(e.address)) { *why = "owned by the tracer (h2trace.txt lists it)"; return false; }
    return true;
}

// Does the running game hold exactly the pristine function at the address? Never faults on unmapped memory.
bool BytesAreOriginal(const DecompEntry& e, std::string* why) {
    MEMORY_BASIC_INFORMATION mbi{};
    if (!VirtualQuery(reinterpret_cast<void*>(e.address), &mbi, sizeof mbi) || mbi.State != MEM_COMMIT) { *why = "address not mapped"; return false; }
    const DWORD exec = PAGE_EXECUTE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY;
    if (!(mbi.Protect & exec)) { *why = "address not executable"; return false; }
    if (e.address + e.size > reinterpret_cast<uintptr_t>(mbi.BaseAddress) + mbi.RegionSize) { *why = "function crosses a region end"; return false; }
    const uint8_t* code = reinterpret_cast<const uint8_t*>(e.address);
    if (memcmp(code, e.prefix, e.prefixLen) != 0) { *why = "first bytes differ (patched exe or another build)"; return false; }
    if (Fnv1a(code, e.size) != e.hash) { *why = "body differs from the pristine exe (patched exe or another build)"; return false; }
    return true;
}

bool HooksSectionAllows(uintptr_t address) {            // the older [hooks] 0043B920=0 veto also works here
    char key[16];
    sprintf_s(key, "%08X", static_cast<unsigned>(address));
    return GetPrivateProfileIntA("hooks", key, 1, ".\\h2re.ini") != 0;
}

int g_reloads = 0;
volatile long g_firstApplyDone = 0;     // set after the first Reload(): the hooks the ini selects are installed

void WriteStatusFile(const DecompIni& ini) {
    size_t n;
    const DecompEntry* t = DecompTable(&n);
    FILE* f = nullptr;
    if (fopen_s(&f, "h2re_decomp.txt.tmp", "w") != 0 || !f) return;       // written aside and renamed: readers never see half a file
    size_t on = 0;
    for (size_t i = 0; i < n; ++i) on += g_state[i].st == DecompState::Active;
    fprintf(f, "# reload %d: [decomp] Enabled=%d All=%d keys=%zu - %zu of %zu hooked. state: ON, off, FAIL <reason>; h = calls through the hook (refreshed every 2 s)\n",
            g_reloads, ini.enabled, ini.all, ini.keys.size(), on, n);
    for (size_t i = 0; i < n; ++i) {
        const State& s = g_state[i];
        const char* st = s.st == DecompState::Active ? "ON " : s.st == DecompState::Failed ? "FAIL" : "off";
        fprintf(f, "%08X %-4s %-8s t%d %-52s h=%-10u %s%s%s%s%s\n", static_cast<unsigned>(t[i].address), st, t[i].area, t[i].tier, t[i].name,
                g_hits ? g_hits[i] : 0u, (t[i].flags & kDecompPlayed) ? "played " : "", (t[i].flags & kDecompRetRisk) ? "retrisk " : "", (t[i].flags & kDecompEntryEax) ? "entryeax " : "", (t[i].flags & kDecompX87) ? "x87 " : "", s.failure.c_str());
    }
    fclose(f);
    MoveFileExA("h2re_decomp.txt.tmp", "h2re_decomp.txt", MOVEFILE_REPLACE_EXISTING);
}

} // namespace

void DecompApply(const DecompIni& ini) {
    size_t n;
    const DecompEntry* t = DecompTable(&n);
    if (g_state.size() != n) g_state.assign(n, State());
    if (!EnsureCounters(n)) { Log("decomp: could not allocate the call counters"); return; }

    std::vector<size_t> toEnable, toDisable;
    for (size_t i = 0; i < n; ++i) {
        const DecompEntry& e = t[i];
        State& s = g_state[i];
        const char* why = "";
        bool want = DecompWanted(e, ini, &why);
        if (want && !HooksSectionAllows(e.address)) want = false;
        void* target = reinterpret_cast<void*>(e.address);
        if (want && s.st == DecompState::Idle) {
            if (!s.created) {
                std::string err;
                if (!Unclaimed(e, &err) || !BytesAreOriginal(e, &err)) { s.st = DecompState::Failed; s.failure = err; Log("decomp: FAIL %08X %s: %s", (unsigned)e.address, e.name, err.c_str()); continue; }
                const MH_STATUS cs = MH_CreateHook(target, MakeStub(i, e.detour), nullptr);
                if (cs != MH_OK) { s.st = DecompState::Failed; s.failure = std::string("MinHook: ") + MH_StatusToString(cs); Log("decomp: FAIL %08X %s: %s", (unsigned)e.address, e.name, s.failure.c_str()); continue; }
                s.created = true;
            }
            const MH_STATUS qs = MH_QueueEnableHook(target);
            if (qs == MH_OK) toEnable.push_back(i);
            else { s.st = DecompState::Failed; s.failure = std::string("MinHook queue: ") + MH_StatusToString(qs); Log("decomp: FAIL %08X %s: %s", (unsigned)e.address, e.name, s.failure.c_str()); }
        } else if (!want && s.st == DecompState::Active) {
            if (MH_QueueDisableHook(target) == MH_OK) toDisable.push_back(i);
        } else if (!want && s.st == DecompState::Failed) {
            s.st = DecompState::Idle; s.failure.clear();       // switched off: the next request tries again from scratch
        }
    }
    if (toEnable.empty() && toDisable.empty()) return;

    const MH_STATUS applied = MH_ApplyQueued();            // freezes the game's threads once for the whole batch
    for (size_t i : toEnable) {
        State& s = g_state[i];
        if (applied == MH_OK) { s.st = DecompState::Active; Log("decomp: ON   %08X %s", (unsigned)t[i].address, t[i].name); }
        else {
            MH_DisableHook(reinterpret_cast<void*>(t[i].address));           // undo whatever the failed batch did
            s.st = DecompState::Failed; s.failure = std::string("MinHook apply: ") + MH_StatusToString(applied);
            Log("decomp: FAIL %08X %s: %s", (unsigned)t[i].address, t[i].name, s.failure.c_str());
        }
    }
    for (size_t i : toDisable) {
        State& s = g_state[i];
        if (applied == MH_OK) { s.st = DecompState::Idle; Log("decomp: off  %08X %s", (unsigned)t[i].address, t[i].name); }
        else Log("decomp: could not switch off %08X %s: %s", (unsigned)t[i].address, t[i].name, MH_StatusToString(applied));
    }
    size_t on = 0;
    for (size_t i = 0; i < n; ++i) on += g_state[i].st == DecompState::Active;
    Log("decomp: %zu of %zu verified functions hooked", on, n);
}

bool DecompDescribe(uintptr_t addr, char* out, size_t n) {
    size_t cnt;
    const DecompEntry* t = DecompTable(&cnt);
    for (size_t i = 0; i < cnt; ++i)
        if (addr >= t[i].address && addr < t[i].address + t[i].size) {
            sprintf_s(out, n, "in game function %s+0x%X", t[i].name, (unsigned)(addr - t[i].address));
            return true;
        }
    if (g_stubs && addr >= reinterpret_cast<uintptr_t>(g_stubs) && addr < reinterpret_cast<uintptr_t>(g_stubs) + cnt * kStubSize) {
        sprintf_s(out, n, "counting stub of %s", t[(addr - reinterpret_cast<uintptr_t>(g_stubs)) / kStubSize].name);
        return true;
    }
    size_t best = cnt;
    uintptr_t bestAt = 0;
    for (size_t i = 0; i < cnt; ++i) {
        const uintptr_t d = reinterpret_cast<uintptr_t>(t[i].detour);
        if (d <= addr && addr - d < 0x800 && d >= bestAt) { best = i; bestAt = d; }
    }
    if (best < cnt) {
        sprintf_s(out, n, "in our reimplementation %s+0x%X (or code right after it)", t[best].name, (unsigned)(addr - bestAt));
        return true;
    }
    return false;
}

// The hooked functions that ran most recently (by stamp), newest first. No heap use: called from the exception handler of a crashing game.
void DecompLogRecent(const char* tag, int count) {
    if (!g_last) return;
    size_t n = 0;
    const DecompEntry* t = DecompTable(&n);
    struct Top { uint32_t seq; size_t idx; };
    Top top[40];
    int m = 0;
    if (count > 40) count = 40;
    for (size_t i = 0; i < n; ++i) {
        const uint32_t s = g_last[i];
        if (s == 0) continue;
        int p = m;
        if (m < count) ++m;
        else if (s <= top[m - 1].seq) continue;
        else p = m - 1;
        while (p > 0 && top[p - 1].seq < s) { top[p] = top[p - 1]; --p; }
        top[p] = {s, i};
    }
    const uint32_t now = g_seq;
    Log("%s hooked functions that ran most recently (%u hooked calls so far; newest first):", tag, (unsigned)(now - 1));
    for (int k = 0; k < m; ++k)
        Log("%s   %2d. %-44s %08X  %u hooked calls ago  (h=%u)", tag, k + 1, t[top[k].idx].name, (unsigned)t[top[k].idx].address, (unsigned)(now - top[k].seq), (unsigned)g_hits[top[k].idx]);
    if (m == 0) Log("%s   (no hooked function has run yet)", tag);
}

DecompState DecompStateOf(size_t index) { return index < g_state.size() ? g_state[index].st : DecompState::Idle; }
const char* DecompFailure(size_t index) { return index < g_state.size() ? g_state[index].failure.c_str() : ""; }

namespace {

void Reload() {
    static char buf[1 << 16];
    const DWORD len = GetPrivateProfileSectionA("decomp", buf, sizeof buf - 2, ".\\h2re.ini");
    buf[len] = buf[len + 1] = '\0';
    DecompIni ini;
    std::vector<std::string> warnings;
    DecompParse(buf, len, &ini, &warnings);
    for (const std::string& w : warnings) Log("decomp: ini: %s", w.c_str());
    for (const std::string& k : DecompUnknownKeys(ini)) Log("decomp: ini: unknown key '%s' (not a function, address or group that matches a verified function)", k.c_str());
    Log("decomp: [decomp] Enabled=%d All=%d, %zu key(s)", ini.enabled, ini.all, ini.keys.size());
    DecompApply(ini);
    ++g_reloads;
    g_lastIni = ini;
    WriteStatusFile(ini);
    InterlockedExchange(&g_firstApplyDone, 1);
}

DWORD WINAPI Watch(LPVOID) {
    IniWatch watch;
    for (int tick = 1;; ++tick) {
        if (watch.Changed()) Reload();
        else if (tick % 8 == 0 && g_reloads) WriteStatusFile(g_lastIni);       // about every 2 s: fresh call counts
        Sleep(250);
    }
}

} // namespace

bool DecompFirstApplyDone() { return g_firstApplyDone != 0; }

void DecompInstall() {
    size_t n;
    DecompTable(&n);
    Log("decomp: %zu lab-verified functions available, all off until [decomp] in h2re.ini selects them", n);
    HANDLE t = CreateThread(nullptr, 0, Watch, nullptr, 0, nullptr);
    if (t) CloseHandle(t);
}

} // namespace h2
