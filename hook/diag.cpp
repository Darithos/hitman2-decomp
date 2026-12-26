// Diagnostics for a game that crashes or hangs with hooks active: names a code address, finds return addresses on a stack, and logs the
// first-chance exceptions that look like bugs (access violation, illegal instruction, divide by zero, stack overflow ...) with the code that faulted.
//   diag: EXCEPTION C0000005 access violation (read of 00000010) thread 1A2C at EIP=0043B925 hitman2.exe+0x3B925  ZGEOM_vf003+0x5
// The handler only observes (it returns EXCEPTION_CONTINUE_SEARCH), so SEH in the game keeps working; at most 60 exceptions are logged.
#include <windows.h>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include "h2/decomp.h"
#include "h2/hook.h"

namespace h2 {
namespace {

volatile DWORD g_ignoredThread = 0;   // DiagIgnoreCurrentThread(): a thread whose caught faults are expected

bool ExecutableAt(uintptr_t a) {
    MEMORY_BASIC_INFORMATION mbi{};
    if (!VirtualQuery(reinterpret_cast<void*>(a), &mbi, sizeof mbi) || mbi.State != MEM_COMMIT) return false;
    return (mbi.Protect & (PAGE_EXECUTE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY)) != 0;
}

// Does a CALL end right before `a`? (E8 rel32, FF /2 with a modrm of 2, 3 or 6 bytes)
bool LooksLikeReturn(uintptr_t a) {
    __try {
        const uint8_t* p = reinterpret_cast<const uint8_t*>(a);
        return p[-5] == 0xE8 || p[-2] == 0xFF || p[-3] == 0xFF || p[-6] == 0xFF;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

const char* AccessKind(ULONG_PTR k) { return k == 0 ? "read" : k == 1 ? "write" : "execute"; }

LONG CALLBACK OnException(EXCEPTION_POINTERS* e) {
    const DWORD code = e->ExceptionRecord->ExceptionCode;
    const char* what = nullptr;
    switch (code) {
        case EXCEPTION_ACCESS_VIOLATION:      what = "access violation"; break;
        case EXCEPTION_IN_PAGE_ERROR:         what = "in-page error"; break;
        case EXCEPTION_ILLEGAL_INSTRUCTION:   what = "illegal instruction"; break;
        case EXCEPTION_PRIV_INSTRUCTION:      what = "privileged instruction"; break;
        case EXCEPTION_INT_DIVIDE_BY_ZERO:    what = "integer divide by zero"; break;
        case EXCEPTION_STACK_OVERFLOW:        what = "STACK OVERFLOW"; break;
        case EXCEPTION_ARRAY_BOUNDS_EXCEEDED: what = "array bounds exceeded"; break;
        default: return EXCEPTION_CONTINUE_SEARCH;
    }
    if (g_ignoredThread != 0 && GetCurrentThreadId() == g_ignoredThread) return EXCEPTION_CONTINUE_SEARCH;
    static thread_local bool busy = false;
    static std::atomic<int> count{0};
    if (busy || count.fetch_add(1) >= 60) return EXCEPTION_CONTINUE_SEARCH;
    busy = true;
    const CONTEXT* c = e->ContextRecord;
    const EXCEPTION_RECORD* r = e->ExceptionRecord;
    char where[400];
    DescribeCodeAddress(c->Eip, where, sizeof where);
    char detail[96] = "";
    if ((code == EXCEPTION_ACCESS_VIOLATION || code == EXCEPTION_IN_PAGE_ERROR) && r->NumberParameters >= 2)
        sprintf_s(detail, " (%s of %08X)", AccessKind(r->ExceptionInformation[0]), (unsigned)r->ExceptionInformation[1]);
    Log("diag: EXCEPTION %08lX %s%s thread %04lX at EIP=%08X %s", code, what, detail, GetCurrentThreadId(), c->Eip, where);
    if (code != EXCEPTION_STACK_OVERFLOW) {
        Log("diag:   EAX=%08X ECX=%08X EDX=%08X EBX=%08X ESI=%08X EDI=%08X EBP=%08X ESP=%08X", c->Eax, c->Ecx, c->Edx, c->Ebx, c->Esi, c->Edi, c->Ebp, c->Esp);
        uint32_t stack[384];
        bool ok = true;
        __try {
            const uint32_t* p = reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(c->Esp));
            for (int i = 0; i < 384; ++i) stack[i] = p[i];
        } __except (EXCEPTION_EXECUTE_HANDLER) { ok = false; }
        if (ok) LogReturnAddresses("diag:", stack, 384, 16);
    }
    // the first faults of a run: which of OUR hooked functions ran last (a corrupting reimplementation shows up here even when the fault is elsewhere)
    static std::atomic<int> recentLogged{0};
    if (recentLogged.fetch_add(1) < 3) DecompLogRecent("diag:", 24);
    busy = false;
    return EXCEPTION_CONTINUE_SEARCH;
}

} // namespace

void DescribeCodeAddress(uintptr_t a, char* out, size_t n) {
    out[0] = '\0';
    HMODULE m = nullptr;
    if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<LPCSTR>(a), &m) && m) {
        char path[MAX_PATH] = {};
        GetModuleFileNameA(m, path, MAX_PATH);
        const char* base = strrchr(path, '\\');
        sprintf_s(out, n, "%s+0x%X", base ? base + 1 : path, (unsigned)(a - reinterpret_cast<uintptr_t>(m)));
    } else {
        sprintf_s(out, n, "(no module)");
    }
    char extra[200];
    if (DecompDescribe(a, extra, sizeof extra)) {
        strcat_s(out, n, "  ");
        strcat_s(out, n, extra);
    }
}

void LogReturnAddresses(const char* tag, const uint32_t* stack, size_t count, int maxHits) {
    int hits = 0;
    for (size_t i = 0; i < count && hits < maxHits; ++i) {
        const uintptr_t a = stack[i];
        if (a < 0x10000 || !ExecutableAt(a) || !LooksLikeReturn(a)) continue;
        char d[400];
        DescribeCodeAddress(a, d, sizeof d);
        Log("%s   [esp+%03X] %08X %s", tag, (unsigned)(i * 4), (unsigned)a, d);
        ++hits;
    }
}

void DiagIgnoreCurrentThread() { g_ignoredThread = GetCurrentThreadId(); }

void DiagInstall() {
    AddVectoredExceptionHandler(1, OnException);
    Log("diag: exception logger installed (access violations etc. are logged with the faulting code)");
}

} // namespace h2

// --- stack-cookie failures --------------------------------------------------------------------------------------------------------------
// A /GS failure ends in a fast-fail (0xC0000409 from __report_gsfailure) that no exception handler sees, so the log used to show nothing, and the
// Windows crash record only names __report_gsfailure. Here is the CRT's __security_check_cookie again: same check, but on a mismatch it first writes
// the failing function to the log. The return address points into the function whose buffer was overrun (found twice by hand: ZWINDOWS_vf176,
// ZActor_vf338); for a reimplementation the line names it.
extern "C" uintptr_t __security_cookie;

extern "C" void __cdecl H2GsFailed(uintptr_t returnAddress) {
    char d[400];
    h2::DescribeCodeAddress(returnAddress, d, sizeof d);
    h2::Log("diag: STACK COOKIE CHECK FAILED - a function overran a local buffer; it is %08X %s", (unsigned)returnAddress, d);
    h2::Log("diag:   (a reimplementation must give every buffer it passes to game code the room the ORIGINAL's frame has: tools/audit_locals.py)");
    h2::DecompLogRecent("diag:", 24);
}

extern "C" __declspec(naked) void __fastcall __security_check_cookie(uintptr_t /*cookie*/) {
    __asm {
        cmp ecx, __security_cookie
        jne fail
        ret
    fail:
        push ecx
        push dword ptr [esp + 4]
        call H2GsFailed
        add esp, 4
        pop ecx
        jmp __report_gsfailure
    }
}
