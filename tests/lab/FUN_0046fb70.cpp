// Differential test: FUN_0046fb70 (0x0046FB70, __thiscall, two stack arguments, RET 8). The call 0x005C2080 (site 0x0046FB87; ECX = this+1, EDX = first argument, plain RET) is mocked by a naked
// mock that logs ECX and EDX. First argument null / non-null, second argument null / a 3-dword vector; EAX (0 or vec[2]) compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0046fb70.cpp"

namespace {
void __cdecl snc_fb70_H(void* ecxIn, uint32_t edxIn) { lab::rec(0x005C2080, ecxIn, edxIn); }
__declspec(naked) void snc_fb70_M() { __asm { push edx
                                              push ecx
                                              call snc_fb70_H
                                              add  esp, 8
                                              ret } }
} // namespace

LAB_TEST(0x0046FB70, 68, FUN_0046fb70) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x0046FB70;
    lab::CallMocks cm;
    cm.mock(0x005C2080, (void*)&snc_fb70_M);
    cm.sites({0x0046FB87});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t src[0x40];
    alignas(16) uint8_t vec[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    sc.add(vec, sizeof vec);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        lab::fill(c.rng, vec, sizeof vec);
        void* const a = (i & 1) ? static_cast<void*>(src) : nullptr;
        void* const v = (i & 2) ? static_cast<void*>(vec) : nullptr;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, v); }, [&] { return h2::impl::FUN_0046fb70(self, nullptr, a, v); });
    }
}
