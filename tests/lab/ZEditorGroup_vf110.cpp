// Differential test: ZEditorGroup_vf110 (0x0050FE30) against the original code. Lab v2: both direct callees are mocked (tests/lab/callmock.h):
//   0x0047E340  the `ret 4` stub: a naked mock that, like the stub, leaves EAX (and the stack) alone; it logs ECX (= this) and its one stack argument (the stream)
//   0x005BF900  naked mock that, like the real callee, sometimes returns WITHOUT writing EAX (EAX = (entry EAX & 0xFFFFFF00) | 0xFF), otherwise a full random EAX
// The original is called through lab::EaxThunk with a random caller EAX K per case, and K is passed to ours as `entryEax`: nothing in the original writes EAX before the 0x005BF900 call, so in
// the partial case the whole result is (K & 0xFFFFFF00) | 0xFF. The full EAX is compared (a version without the entry-EAX preload fails this test).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZEditorGroup_vf110.cpp"

namespace {
void __cdecl EG110_Log47E340(void* ecxv, uint32_t stream) { lab::rec(0x0047E340, ecxv, stream); }
__declspec(naked) void EG110_M47E340() {      // `ret 4` stub: ECX = this, [esp+4] = stream; preserves EAX like the real stub
    __asm {
        push eax
        push dword ptr [esp + 8]
        push ecx
        call EG110_Log47E340
        add  esp, 8
        pop  eax
        ret  4
    }
}
uint32_t __cdecl EG110_H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                 // first record byte 0xFF: only AL written
    return lab::ret32();
}
__declspec(naked) void EG110_M5BF900() {      // __thiscall, no stack arguments, RET 0; calls EG110_H5BF900(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call EG110_H5BF900
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0050FE30, 22, ZEditorGroup_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                  // RET 4
    lab::EaxThunk th(0x0050FE30);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x0047E340, (void*)&EG110_M47E340);
    cm.mock(0x005BF900, (void*)&EG110_M5BF900);
    cm.sites({0x0050FE36, 0x0050FE3D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t objs[2][0x20];                                   // two different `this` objects (never dereferenced by the mocks)
    lab::Scene sc;
    sc.add(objs[0], sizeof objs[0]);
    sc.add(objs[1], sizeof objs[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, objs[0], sizeof objs[0]);
        lab::fill(c.rng, objs[1], sizeof objs[1]);
        void* const self = objs[c.rng.u32() & 1];
        const uint32_t stream = c.rng.u32();                             // never dereferenced (both callees are mocked)
        const uint32_t k = c.rng.u32();                                  // the caller's EAX at entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); },
                  [&] { return h2::impl::ZEditorGroup_vf110(self, k, reinterpret_cast<void*>(static_cast<uintptr_t>(stream))); });
    }
}
