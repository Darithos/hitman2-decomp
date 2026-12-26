// Differential test: ZWinGfxHandler_vf110 (0x004BC010) against the original code. Lab v2: every callee is mocked.
//   0x0042F6C0  __thiscall(this, stream) RET 4        base load; result ignored; scribbles the fields +0x60..+0x9C so the ORDER (base part first, the later stores afterwards) shows in the post-state
//   0x005C0240  __thiscall(stream, uint32_t* dst, 1) RET 8   (a `jmp 0x005C0460` thunk, ECX = stream): writes one scripted dword through dst (this+0x60..+0x94), returns a full random EAX
//   0x005BF8E0  __thiscall(stream) plain RET           peek tag; AL = 8 about half of the time (else 0 / 0xFF / 7 / 9 / 0x48 / 0x28), bits 8..31 random junk
//   0x005C06F0  __thiscall(stream, uint32_t* dst) RET 4 writes one scripted dword through dst (this+0x98 / +0x9C), returns a full random EAX = the EAX the original carries into 0x005BF900
//   0x005BF900  naked __thiscall(stream) plain RET     like the real callee, about half of the time it returns WITHOUT writing EAX fully (EAX = (entry EAX & 0xFFFFFF00) | 0xFF, the
//                                                      `mov al,[edx]` early exit), else a full random EAX; the full 32-bit EAX is compared
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZWinGfxHandler_vf110.cpp"

namespace {
uint32_t __fastcall MockZWGH_42F6C0(void* self, void*, void* stream) {
    lab::rec(0x0042F6C0, self, stream);
    for (size_t k = 0x60; k <= 0x9C; k += 4) lab::put32(self, k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall MockZWGH_5C0240(void* stream, void*, uint32_t* dst, uint32_t n) {
    lab::rec(0x005C0240, stream, dst, n);
    for (uint32_t k = 0; k < n; ++k) lab::put32(dst, k * 4, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall MockZWGH_5BF8E0(void* stream, void*) {
    lab::rec(0x005BF8E0, stream);
    const uint32_t r = lab::ret32();
    static const uint8_t k[] = {8, 8, 8, 0, 0xFF, 7, 9, 8, 0x48, 0x28};            // 0x48 / 0x28: only AL == 8 counts, not (AL & 0x3F) == 8
    return (r & 0xFFFFFF00u) | k[(r >> 8) % sizeof k];
}
uint32_t __fastcall MockZWGH_5C06F0(void* stream, void*, uint32_t* dst) {
    lab::rec(0x005C06F0, stream, dst);
    lab::put32(dst, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl HZWGH_5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                   // first record byte 0xFF: only AL written, the rest is the entry EAX
    return lab::ret32();
}
__declspec(naked) void MockZWGH_5BF900() {       // __thiscall, no stack arguments, RET 0; calls HZWGH_5BF900(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call HZWGH_5BF900
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004BC010, 274, ZWinGfxHandler_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004BC010;
    lab::CallMocks cm;
    cm.mock(0x0042F6C0, (void*)&MockZWGH_42F6C0);
    cm.mock(0x005C0240, (void*)&MockZWGH_5C0240);
    cm.mock(0x005BF8E0, (void*)&MockZWGH_5BF8E0);
    cm.mock(0x005C06F0, (void*)&MockZWGH_5C06F0);
    cm.mock(0x005BF900, (void*)&MockZWGH_5BF900);
    cm.sites({0x004BC019, 0x004BC026, 0x004BC033, 0x004BC040, 0x004BC04D, 0x004BC054, 0x004BC065, 0x004BC07B, 0x004BC088, 0x004BC095, 0x004BC0A5,
              0x004BC0B5, 0x004BC0C5, 0x004BC0D5, 0x004BC0E5, 0x004BC0F5, 0x004BC103, 0x004BC111, 0x004BC118});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);                                      // no heap growth (a syscall) while the original is being traced: it kills the host with 0x80000004
    alignas(16) uint8_t self[2][0xB0], stream[2][0x40];
    lab::Scene sc;
    sc.add(self[0], sizeof self[0]);
    sc.add(self[1], sizeof self[1]);
    sc.add(stream[0], sizeof stream[0]);
    sc.add(stream[1], sizeof stream[1]);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self[0], sizeof self[0]);
        lab::fill(c.rng, self[1], sizeof self[1]);
        lab::fill(c.rng, stream[0], sizeof stream[0]);
        lab::fill(c.rng, stream[1], sizeof stream[1]);
        void* const obj = self[c.rng.u32() & 1];
        void* const st = stream[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj, st); }, [&] { return h2::impl::ZWinGfxHandler_vf110(obj, nullptr, st); });
    }
}
