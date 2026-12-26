// Differential test: FUN_00415e10 (0x00415E10, the structured-exception translator: __cdecl (code, EXCEPTION_POINTERS*), plain RET) against the original.
// Both sides are entered through a cdecl caller that pushes (code, ep), records its ESP at the call and pops 8.
// Mocks (each logs every argument dword it gets; the real callees never run):
//   0x005A1D58 time (__cdecl 1 arg): logs whether its pointer lies in the 0x100 bytes below the caller's ESP (the callee's own frame local; the
//     exact offset is compiler-chosen in ours), writes a scripted time_t through it (time() writes *p) and returns a scripted value;
//   0x005A1D3F ctime (__cdecl 1 arg): logs whether it got the same pointer as time and the dword behind it, returns a scripted string pointer;
//   0x00415BC0 (ECX only, plain RET; keeps ECX, as its bytes do): a naked mock that logs ECX, returns a scripted EAX and preserves ECX;
//   0x00415C70 (ECX only, plain RET; clobbers ECX): MockU32 (logs ECX), scripted EAX;
//   0x00415D60 (the log printf, variadic __cdecl): counts the conversions of its format string (the real .data strings of the mapped exe) and logs
//     the format pointer, that count and exactly that many argument dwords (what its vsprintf consumes); scripted EAX (= the function's EAX for
//     the last call).
// Paths: ExceptionRecord flags 0 / not, parent 0 / not, parameter count 0 / 1 / 2 / up to 15 (the loop), ContextFlags with each tested group's bits
// (0x10002, 0x10001, 0x10004, 0x10010, 0x10008) on or off independently, 0x10000 alone / 0.
// Size 989 checked with capstone over the exe bytes: the last instruction `ret` at 0x004161EC ends at 0x004161ED; 0x00416960.. is another function.
#include "lab.h"
#include "callmock.h"
#include <cstdarg>
#include "../../src/engine/FUN_00415e10.cpp"

namespace {
alignas(16) uint8_t e10_ep[0x10], e10_rec[0x60], e10_ctx[0xD0];
uint32_t e10_esp = 0;
const void* e10_tptr = nullptr;

uint32_t __cdecl e10_MTime(uint32_t* p) {
    const uintptr_t a = (uintptr_t)p;
    lab::rec(0x005A1D58u, nullptr, (uint32_t)(a < e10_esp && a >= e10_esp - 0x100));
    e10_tptr = p;
    *p = lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl e10_MCtime(const uint32_t* p) {
    lab::rec(0x005A1D3Fu, nullptr, (uint32_t)(p == e10_tptr), *p);
    return lab::ret32();
}
uint32_t __cdecl e10_MLog(const char* fmt, ...) {
    uint32_t n = 0;
    for (const char* s = fmt; *s; ++s) {
        if (*s != '%') continue;
        if (s[1] == '%') { ++s; continue; }
        ++n;
    }
    lab::rec(0x00415D60u, nullptr, (uint32_t)(uintptr_t)fmt, n);
    va_list va;
    va_start(va, fmt);
    for (uint32_t k = 0; k < n; ++k) lab::g_env.log.push_back(va_arg(va, uint32_t));
    va_end(va);
    return lab::ret32();
}
// 0x00415BC0 keeps ECX (its bytes touch only EAX / EDX) and the original relies on that (`push ecx` after the call): the mock keeps ECX too
uint32_t __cdecl e10_H5BC0(uint32_t ecx) { lab::rec(0x00415BC0u, (const void*)(uintptr_t)ecx); return lab::ret32(); }
__declspec(naked) void e10_M5BC0() {
    __asm {
        push ecx
        push ecx
        call e10_H5BC0
        add  esp, 4
        pop  ecx
        ret
    }
}
// the caller: pushes ep and code like the CRT's translator call, records its ESP at the call, pops them (cdecl)
__declspec(noinline) uint32_t e10_Drive(void* fn, uint32_t code, void* ep) {
    uint32_t r;
    __asm {
        push ebx
        mov  ebx, fn
        push ep
        push code
        mov  dword ptr [e10_esp], esp
        call ebx
        add  esp, 8
        pop  ebx
        mov  r, eax
    }
    return r;
}
void e10_Block(lab::Ctx& c, int iters, uint32_t salt) {
    if (salt) c.rng = lab::Rng(c.rng.u32() ^ salt);              // block p2: other cases than p1 (the host seeds every block from the address)
    lab::CallMocks cm;
    cm.mock(0x005A1D58, (void*)&e10_MTime);
    cm.mock(0x005A1D3F, (void*)&e10_MCtime);
    cm.mock(0x00415BC0, (void*)&e10_M5BC0);
    cm.mock(0x00415C70, (void*)&lab::MockU32<0x00415C70>::fn);
    cm.mock(0x00415D60, (void*)&e10_MLog);
    cm.sites({0x00415E17, 0x00415E21, 0x00415E2C, 0x00415E3D, 0x00415E49, 0x00415E55, 0x00415E77, 0x00415E84, 0x00415E95, 0x00415EB7,
              0x00415ED9, 0x00415F0A, 0x00415F14, 0x00415F1E, 0x00415F2E, 0x00415F4B, 0x00415F5F, 0x00415F73, 0x00415F87, 0x00415F9B,
              0x00415FAF, 0x00415FC3, 0x00415FDF, 0x00415FF3, 0x00416004, 0x00416019, 0x0041602D, 0x00416041, 0x00416055, 0x00416069,
              0x00416081, 0x00416095, 0x004160A9, 0x004160BD, 0x004160D1, 0x004160E9, 0x004160FA, 0x0041610B, 0x0041611C, 0x0041612D,
              0x0041613E, 0x0041614F, 0x0041616B, 0x0041617C, 0x0041618D, 0x0041619E, 0x004161AF, 0x004161C0, 0x004161D1, 0x004161E2});
    if (!cm.ok()) { c.fail("call mock setup failed"); return; }
    lab::Scene sc;
    sc.add(e10_ep, sizeof e10_ep);
    sc.add(e10_rec, sizeof e10_rec);
    sc.add(e10_ctx, sizeof e10_ctx);
    static const uint32_t bits[] = {0x1u, 0x2u, 0x4u, 0x8u, 0x10u, 0x10000u};
    for (int i = 0; i < iters; ++i) {
        lab::Rng& r = c.rng;
        lab::fill(r, e10_ep, sizeof e10_ep);
        lab::fill(r, e10_rec, sizeof e10_rec);
        lab::fill(r, e10_ctx, sizeof e10_ctx);
        lab::putp(e10_ep, 0, e10_rec);
        lab::putp(e10_ep, 4, e10_ctx);
        if (r.below(3) == 0) lab::put32(e10_rec, 4, 0);           // flags: continuable
        if (r.below(3) == 0) lab::put32(e10_rec, 8, 0);           // no nested record
        const uint32_t np = r.below(4) == 0 ? r.below(16) : r.below(3);
        lab::put32(e10_rec, 0x10, np);
        uint32_t cf = 0;
        const int mode = (int)r.below(8);
        if (mode == 0) cf = 0;
        else if (mode == 1) cf = 0x10000u;
        else if (mode == 2) cf = 0x1001Fu;
        else { for (uint32_t b : bits) if (r.coin()) cf |= b; if (r.below(4) == 0) cf |= r.u32() & 0xFFFE0000u; }
        lab::put32(e10_ctx, 0, cf);
        const uint32_t code = r.u32();
        lab::Both(c, sc, r.u32(), [&] { return e10_Drive((void*)0x00415E10, code, e10_ep); },
                  [&] { return e10_Drive((void*)&h2::impl::FUN_00415e10, code, e10_ep); });
    }
}
} // namespace

// Two blocks of 1,500 traced cases each (3,000 per PC in all, every case single-stepped): one block of 3,000 took about 170 s, too close to
// the host's 180 s watchdog on the loaded machine (rule (bq): split, do not cut). Same generator in both; p2 reseeds its generator, so the blocks run different cases.
LAB_TEST(0x00415E10, 989, FUN_00415e10_p1) { e10_Block(c, 1500, 0); }
LAB_TEST(0x00415E10, 989, FUN_00415e10_p2) { e10_Block(c, 1500, 0x2B7E1516u); }
