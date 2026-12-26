// x87 control-word probe: what precision does the GAME's FPU run with?  (and: where is the main thread, when the game seems stuck?)
//
// The lab compares our x87 reimplementations with the original under the lab process's control word (0x027F = 53-bit precision). Direct3D 8
// sets 24-bit precision on the thread that creates the device unless D3DCREATE_FPU_PRESERVE is used, so the game may differ.
// The control word is per thread and the DLL's own init thread is not the game's, so reading it "at startup" says nothing. This probe
// therefore samples every thread of the process (SuspendThread / GetThreadContext / ResumeThread, a few microseconds each) and logs
// each thread's control word when it is first seen and whenever it changes:
//   fpu: thread 1A2C (main) control word 0x007F: precision 24-bit, rounding nearest, exceptions masked 0x3F
// The same samples give the main thread's instruction pointer, which is logged as "eip: ..." for the first MainEipSeconds of the run (the
// load phase, where a hang would show) with the call chain once the thread stays put: that is how a hung start is diagnosed from the log.
// h2re.ini:  [fpu] Probe=1 (default)  ProbeMs=500  MainEip=1  MainEipSeconds=120      Probe=0 turns the whole thing off.
// The tracer additionally records, per traced function, the precision in effect when it was called (h2trace_summary.txt "pc=").
#include <windows.h>
#include <tlhelp32.h>
#include <cstdio>
#include <vector>
#include "h2/hook.h"

namespace h2 {
namespace {

const char* PrecisionName(unsigned cw) {
    switch ((cw >> 8) & 3) { case 0: return "24-bit"; case 2: return "53-bit"; case 3: return "64-bit"; default: return "reserved"; }
}
const char* RoundingName(unsigned cw) {
    switch ((cw >> 10) & 3) { case 0: return "nearest"; case 1: return "down"; case 2: return "up"; default: return "toward zero"; }
}

constexpr int kStackWords = 192;

struct Sample {
    DWORD    tid = 0;
    HANDLE   h = nullptr;
    FILETIME created{};
    bool     ok = false;
    unsigned cw = 0;
    uint32_t eip = 0, esp = 0, ebp = 0;
    bool     hasStack = false;
    uint32_t stack[kStackWords];
};

struct Known { DWORD tid; unsigned cw; };

unsigned long long Key(const FILETIME& f) { return (static_cast<unsigned long long>(f.dwHighDateTime) << 32) | f.dwLowDateTime; }

// Copies the words at `esp` of a SUSPENDED thread; no C++ objects, no allocation, a fault just means "no stack".
bool CopyStack(uint32_t esp, uint32_t* out) {
    __try {
        const uint32_t* p = reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(esp));
        for (int i = 0; i < kStackWords; ++i) out[i] = p[i];
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

// Fills `out` with one sample per other thread. Between SuspendThread and ResumeThread nothing may allocate or take a lock (the suspended
// thread could be holding it), so handles and buffers are prepared first and only GetThreadContext runs inside the window.
// `*mainTid` = the oldest thread of the process (the game's main thread).
void SampleAll(std::vector<Sample>* out, DWORD* mainTid) {
    out->clear();
    *mainTid = 0;
    const DWORD self = GetCurrentThreadId(), pid = GetCurrentProcessId();
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    if (snap == INVALID_HANDLE_VALUE) return;
    THREADENTRY32 te{}; te.dwSize = sizeof te;
    for (BOOL more = Thread32First(snap, &te); more; more = Thread32Next(snap, &te)) {
        if (te.th32OwnerProcessID != pid || te.th32ThreadID == self) continue;
        Sample s;
        s.tid = te.th32ThreadID;
        s.h = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_INFORMATION, FALSE, s.tid);
        if (!s.h) continue;
        FILETIME ex, kern, user;
        GetThreadTimes(s.h, &s.created, &ex, &kern, &user);
        out->push_back(s);
    }
    CloseHandle(snap);
    unsigned long long oldest = ~0ull;
    for (const Sample& s : *out) if (Key(s.created) < oldest) { oldest = Key(s.created); *mainTid = s.tid; }
    for (Sample& s : *out) {
        CONTEXT ctx{};
        ctx.ContextFlags = CONTEXT_FLOATING_POINT | CONTEXT_CONTROL | CONTEXT_INTEGER;
        if (SuspendThread(s.h) == static_cast<DWORD>(-1)) continue;
        s.ok = GetThreadContext(s.h, &ctx) != 0;
        if (s.ok && s.tid == *mainTid) s.hasStack = CopyStack(ctx.Esp, s.stack);
        ResumeThread(s.h);
        if (s.ok) { s.cw = ctx.FloatSave.ControlWord & 0xFFFF; s.eip = ctx.Eip; s.esp = ctx.Esp; s.ebp = ctx.Ebp; }
    }
    for (Sample& s : *out) CloseHandle(s.h);
}

void Describe(char* buf, size_t n, unsigned cw) {
    sprintf_s(buf, n, "0x%04X: precision %s, rounding %s, exceptions masked 0x%02X", cw, PrecisionName(cw), RoundingName(cw), cw & 0x3F);
}

DWORD WINAPI Probe(LPVOID) {
    const DWORD interval = GetPrivateProfileIntA("fpu", "ProbeMs", 500, ".\\h2re.ini");
    const bool mainEip = GetPrivateProfileIntA("fpu", "MainEip", 1, ".\\h2re.ini") != 0;
    const DWORD eipWindowMs = GetPrivateProfileIntA("fpu", "MainEipSeconds", 120, ".\\h2re.ini") * 1000;
    const DWORD t0 = GetTickCount();
    unsigned short mine;
    __asm { fnstcw mine }
    char d[400];
    Describe(d, sizeof d, mine);
    Log("fpu: the DLL's own init thread runs with control word %s (this says nothing about the game's threads)", d);

    std::vector<Sample> samples;
    std::vector<Known> known;
    int lines = 0;
    uint32_t lastEsp = 0;
    int stillCount = 0;
    for (;; Sleep(interval < 50 ? 50 : interval)) {
        DWORD mainTid = 0;
        SampleAll(&samples, &mainTid);
        for (const Sample& s : samples) {
            if (!s.ok) continue;
            Known* k = nullptr;
            for (Known& x : known) if (x.tid == s.tid) k = &x;
            const char* role = s.tid == mainTid ? "main" : "worker";
            if (lines < 300) {
                if (!k) {
                    known.push_back({s.tid, s.cw});
                    Describe(d, sizeof d, s.cw);
                    Log("fpu: thread %04lX (%s) control word %s", s.tid, role, d);
                    ++lines;
                } else if (k->cw != s.cw) {
                    Describe(d, sizeof d, s.cw);
                    Log("fpu: thread %04lX (%s) control word CHANGED 0x%04X -> %s", s.tid, role, k->cw, d);
                    k->cw = s.cw;
                    ++lines;
                }
            } else if (k) {
                k->cw = s.cw;
            }
            if (mainEip && s.tid == mainTid && (GetTickCount() - t0 < eipWindowMs)) {
                // Where is the game's main thread? Same stack pointer in consecutive samples = it is not making progress (a loop or a wait).
                const bool still = lastEsp && (s.esp > lastEsp ? s.esp - lastEsp : lastEsp - s.esp) < 0x40;
                stillCount = still ? stillCount + 1 : 0;
                lastEsp = s.esp;
                DescribeCodeAddress(s.eip, d, sizeof d);
                Log("eip: main thread EIP=%08X %s  ESP=%08X EBP=%08X%s", s.eip, d, s.esp, s.ebp, stillCount >= 2 ? "  (stack unchanged: not progressing?)" : "");
                if (stillCount >= 2 && s.hasStack) LogReturnAddresses("eip:", s.stack, kStackWords, 10);
            }
        }
    }
}

} // namespace

void FpuProbeInstall() {
    if (!GetPrivateProfileIntA("fpu", "Probe", 1, ".\\h2re.ini")) { Log("fpu: probe off ([fpu] Probe=0)"); return; }
    HANDLE t = CreateThread(nullptr, 0, Probe, nullptr, 0, nullptr);
    if (t) CloseHandle(t);
}

} // namespace h2
