// Differential test: ZMoveOnSpline_vf184 (0x00592C10) against the original code. Lab v2 with vtable mocks of the object's slots 115, 221, 226, 228, 34 and a direct-call mock of 0x005C1EF0.
//  * ECX (this) is never read by the original: both sides get the same junk value;
//  * slot 115 (offset 0x1CC, flag test): returns a full EAX whose AL is 0 half of the time (only AL is tested);
//  * slots 226 / 228 (offsets 0x388 / 0x390) take NO stack argument (RET) and return a scripted value; slot 221 (offset 0x374, RET 8) takes (that result, pointer) and fills 12 bytes
//    through the pointer with scripted floats (special bit patterns, signalling NaNs included). Arity per the real callees (tools/audit_nested_args.py), corrected 2026-11-18;
//  * slot 34 (offset 0x88) logs the 12 bytes that are in the buffer when it is called (so the ORDER of the fills / the pointer shows in the log) and overwrites them; it is a naked mock that
//    sometimes returns WITHOUT writing EAX (EAX = the EAX at its entry), like a real method might: on the no-flag path the original's EAX is this call's result, with EAX = `out` at the call;
//  * 0x005C1EF0 (thiscall, RET 4, scales the vector) is a naked mock that PRESERVES EAX like the real callee (FPU only) and XORs the 12 bytes so the pointer / call shows in the post-state.
// The stack addresses of the original's 12-byte local and ours differ, so the log and the mocks identify the buffer: `out` is logged as itself, the local as a tag. EAX of the flag path is the
// ADDRESS OF THE LOCAL (lea eax,[esp+0xC], untouched afterwards): the slot-221 mock remembers the pointer it was given and the test checks EAX == that pointer on both sides (a run returns
// EAX - local, which must be 0). The x87 add is an __asm copy of the original's: compared bit for bit, with signalling NaNs. Run it with FNLAB_PC=24, 53 and 64.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZMoveOnSpline_vf184.cpp"

namespace {
uint32_t g_out = 0;               // the test's `out` block (identical for both runs)
uint32_t g_tmp = 0;               // the non-`out` pointer slot 221 was given in this run (the local of the original / of ours)
bool     g_tmpSeen = false;

inline uint32_t tag(uint32_t p) { return p == g_out ? p : 0x7A9B0000u; }
void fill3(uint32_t p) {
    for (int k = 0; k < 3; ++k) lab::put32(reinterpret_cast<void*>(p), 4 * k, lab::specialF32(lab::g_env.ret));
}
void log3(uint32_t p) {
    for (int k = 0; k < 3; ++k) lab::g_env.log.push_back(lab::get32(reinterpret_cast<void*>(p), 4 * k));
}

uint32_t __fastcall S115(void* self, void*, uint32_t flags) {
    lab::rec(115, self, flags);
    const uint32_t r = lab::ret32();
    const uint32_t k = lab::ret32();
    return (r & 0xFFFFFF00u) | ((k & 1) ? (((k >> 8) & 0xFFu) | 1u) : 0u);
}
uint32_t __fastcall S226(void* self, void*) { lab::rec(226, self); return lab::ret32(); }
uint32_t __fastcall S228(void* self, void*) { lab::rec(228, self); return lab::ret32(); }
uint32_t __fastcall S221(void* self, void*, uint32_t r, uint32_t p) {
    if (p != g_out) { g_tmp = p; g_tmpSeen = true; }                           // the function's own 12-byte local
    lab::rec(221, self, r, tag(p));
    fill3(p);
    return lab::ret32();
}
uint32_t __cdecl H34(void* self, uint32_t p, uint32_t eaxIn) {
    lab::rec(34, self, tag(p));
    log3(p);
    fill3(p);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                                   // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void S34() {            // __thiscall, 1 stack arg, RET 4; calls H34(ecx, arg, eax)
    __asm {
        push eax
        push dword ptr [esp + 8]
        push ecx
        call H34
        add  esp, 12
        ret  4
    }
}
void __cdecl R5C1EF0(void* self, uint32_t arg) {
    lab::rec(0x005C1EF0, self, arg);
    for (int k = 0; k < 3; ++k) lab::put32(self, 4 * k, lab::get32(self, 4 * k) ^ 0xA5A5C3C3u);
}
__declspec(naked) void M5C1EF0() {        // __thiscall, 1 stack arg, RET 4; keeps EAX
    __asm {
        push eax
        push dword ptr [esp + 8]
        push ecx
        call R5C1EF0
        add  esp, 8
        pop  eax
        ret  4
    }
}
} // namespace

LAB_TEST(0x00592C10, 202, ZMoveOnSpline_vf184) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);                      // (this, out, obj), RET 8
    const Fn original = (Fn)0x00592C10;
    lab::CallMocks cm;
    cm.mock(0x005C1EF0, (void*)&M5C1EF0);
    cm.sites({0x00592CAC});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(115, (void*)&S115);
    vt.set(221, (void*)&S221);
    vt.set(226, (void*)&S226);
    vt.set(228, (void*)&S228);
    vt.set(34, (void*)&S34);
    alignas(16) uint8_t obj[0x40];
    alignas(16) uint8_t out[0x20];                                               // 12 bytes are the vector; the rest must stay untouched
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    sc.add(out, sizeof out);
    g_out = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out));
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, out, sizeof out);
        for (int k = 0; k < 3; ++k) lab::put32(out, 4 * k, (i & 1) ? lab::specialF32(c.rng) : lab::get32(out, 4 * k));
        lab::putp(obj, 0, vt.slot);
        void* const thisJunk = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32() | 1u));   // never read by the original
        auto run = [&](auto&& fn) {
            g_tmpSeen = false; g_tmp = 0;
            const uint32_t e = fn();
            return g_tmpSeen ? e - g_tmp : e;               // flag path: EAX is the address of the local (must equal the pointer the slot-221 mock saw)
        };
        lab::Both(c, sc, c.rng.u32(), [&] { return run([&] { return original(thisJunk, out, obj); }); },
                  [&] { return run([&] { return h2::impl::ZMoveOnSpline_vf184(thisJunk, nullptr, out, obj); }); });
    }
}
