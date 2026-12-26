// Differential test: ZMatPosAnim::SetRotMat (0x004B6280) against the original code. The callee 0x005C2080 (register convention ECX = dst, EDX = src, never writes EAX) is mocked at its
// call site 0x004B628A with a NAKED mock that logs ECX/EDX, copies the 36 bytes and returns with EAX untouched. The original runs through lab::EaxThunk with a random entry EAX which is also
// passed as `entryEax`; all 32 bits of EAX are compared, so a function that loses the caller's EAX fails.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZMatPosAnim_SetRotMat.cpp"

namespace {
void __cdecl H5C2080(void* dst, const void* src) {
    lab::rec(0x005C2080, dst, (uint32_t)(uintptr_t)src);
    memmove(dst, src, 36);
}
__declspec(naked) void M5C2080() { __asm { push eax
                                           push edx
                                           push ecx
                                           call H5C2080
                                           add  esp, 8
                                           pop  eax
                                           ret } }
} // namespace

LAB_TEST(0x004B6280, 18, ZMatPosAnim_SetRotMat) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    lab::EaxThunk th(0x004B6280);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005C2080, (void*)&M5C2080);
    cm.sites({0x004B628A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xF0];
    alignas(16) uint8_t mat[0x30];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(mat, sizeof mat);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, mat, sizeof mat);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, mat); }, [&] { return h2::impl::ZMatPosAnim_SetRotMat(self, k, mat); });
    }
}
