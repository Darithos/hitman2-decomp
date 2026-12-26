// Differential test: CGfxHandlerHitman2_vf110 (0x00533BA0) against the original code. Lab v2: every callee is mocked.
//   0x004BC010  __thiscall(this, stream) RET 4        ZWinGfxHandler_vf110; result ignored; scribbles the whole object (incl. +0xA0 / +0xA4) so the ORDER (base part first) shows in the post-state
//   0x005C0240  __thiscall(stream, uint32_t* dst, 1) RET 8   (a `jmp 0x005C0460` thunk, ECX = stream): writes one scripted dword through dst (this+0xA0 / this+0xA4), returns a full random EAX
//   0x005BF8E0  __thiscall(stream) plain RET           peek tag; AL = 8 about half of the time (else 0 / 0xFF / 7 / 9 / random), bits 8..31 random junk (the real callee writes them too)
//   0x005BF900  naked __thiscall(stream) plain RET     like the real callee, about half of the time it returns WITHOUT writing EAX fully (EAX = (entry EAX & 0xFFFFFF00) | 0xFF, the
//                                                      `mov al,[edx]` early exit), else a full random EAX. The entry EAX the original carries into it is the result of the last
//                                                      call before it (0x005BF8E0 when the tag was not 8, else the second 0x005C0240); the full 32-bit EAX is compared
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CGfxHandlerHitman2_vf110.cpp"

namespace {
uint32_t __fastcall Mock4BC010(void* self, void*, void* stream) {
    lab::rec(0x004BC010, self, stream);
    for (size_t k = 4; k < 0xA8; k += 4) lab::put32(self, k, lab::ret32());      // the base part may write anything except the vtable pointer
    return lab::ret32();
}
uint32_t __fastcall Mock5C0240(void* stream, void*, uint32_t* dst, uint32_t n) {
    lab::rec(0x005C0240, stream, dst, n);
    for (uint32_t k = 0; k < n; ++k) lab::put32(dst, k * 4, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall Mock5BF8E0(void* stream, void*) {
    lab::rec(0x005BF8E0, stream);
    const uint32_t r = lab::ret32();
    static const uint8_t k[] = {8, 8, 8, 0, 0xFF, 7, 9, 8, 0x48, 0x28};            // 0x48 / 0x28: only AL == 8 counts, not (AL & 0x3F) == 8
    return (r & 0xFFFFFF00u) | k[(r >> 8) % sizeof k];
}
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                   // first record byte 0xFF: only AL written, the rest is the entry EAX
    return lab::ret32();
}
__declspec(naked) void Mock5BF900() {       // __thiscall, no stack arguments, RET 0; calls H5BF900(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call H5BF900
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00533BA0, 69, CGfxHandlerHitman2_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00533BA0;
    lab::CallMocks cm;
    cm.mock(0x004BC010, (void*)&Mock4BC010);
    cm.mock(0x005C0240, (void*)&Mock5C0240);
    cm.mock(0x005BF8E0, (void*)&Mock5BF8E0);
    cm.mock(0x005BF900, (void*)&Mock5BF900);
    cm.sites({0x00533BA9, 0x00533BB9, 0x00533BC0, 0x00533BD4, 0x00533BDB});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);                                      // no heap growth (a syscall) while the original is being traced: it kills the host with 0x80000004
    alignas(16) uint8_t self[0xB8], stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CGfxHandlerHitman2_vf110(self, nullptr, stream); });
    }
}
