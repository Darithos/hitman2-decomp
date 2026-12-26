// Differential test: ZEngineDataBase_PopAllScenes (0x0041CD80) against the original code. Lab v2: both direct calls are mocked:
//   0x0041D080  GetSceneDepth, __thiscall, no stack args (scripted depth, always a full EAX)
//   0x0041CD00  PopScene, __thiscall, no stack args: a naked EAX pass-through mock. Like the real callee it sometimes returns WITHOUT writing EAX (its caller's EAX comes back),
//               sometimes writes only AL, sometimes a full random EAX. The full EAX is compared: the original's result is the chain "depth -> PopScene #1 -> ... -> PopScene #n",
//               so it is only right when the reimplementation preloads EAX at every PopScene call like the original (naked thunk PopAllScenes_CallEax0).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZEngineDataBase_PopAllScenes.cpp"

namespace {
uint32_t g_depth = 0;
uint32_t __fastcall PopAllScenes_DepthMock(void* self, void*) { lab::rec(0x0041D080, self); return g_depth; }

uint32_t __cdecl HPop(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x0041CD00, ecxv);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32();                                          // full EAX written
    }
}
__declspec(naked) void MPop() {             // __thiscall, no stack arguments, RET 0: calls HPop(ecx, eax) and returns its result in EAX
    __asm {
        push eax
        push ecx
        call HPop
        add  esp, 8
        ret
    }
}
}

LAB_TEST(0x0041CD80, 29, ZEngineDataBase_PopAllScenes) {
    typedef uint32_t(__thiscall * Fn)(void*);                         // EAX = last PopScene result, or the depth when it is <= 0
    const Fn original = (Fn)0x0041CD80;
    lab::CallMocks cm;
    cm.mock(0x0041D080, (void*)&PopAllScenes_DepthMock);
    cm.mock(0x0041CD00, (void*)&MPop);
    cm.sites({0x0041CD83, 0x0041CD92});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        switch (i % 9) {
            case 0: g_depth = 0; break;                               // JLE taken with the depth exactly 0
            case 1: g_depth = 1; break;
            case 2: g_depth = 0xFFFFFFFFu; break;                     // -1: signed test, no loop
            case 3: g_depth = 0x80000000u; break;                     // INT_MIN
            case 4: g_depth = 2; break;
            case 5: g_depth = c.rng.below(8); break;
            case 6: g_depth = 0x80000000u | c.rng.u32(); break;       // any negative number: EAX must be that number
            case 7: g_depth = 1 + c.rng.below(6); break;
            default: g_depth = 5; break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZEngineDataBase_PopAllScenes(self, nullptr); });
    }
}
