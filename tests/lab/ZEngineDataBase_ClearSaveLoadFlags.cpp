// Differential test: ZEngineDataBase_ClearSaveLoadFlags (0x0041CE30) against the original code. Lab v2: the virtual callee (slot 0x54 = 21 of the object at
// engine+0xAD8) is a mock that logs the node it gets and writes a scripted next node (or 0) into the local through its pointer. Global fixture: 0x006A8C64 (SysIf).
// The node chain is five test blocks; the list ends when the mock writes 0 (a quarter of the time per step) or the head is 0.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZEngineDataBase_ClearSaveLoadFlags.cpp"

namespace {
void* g_nodeTab[5];
// __thiscall, one stack argument: the in/out node pointer (the caller's local). Logs the node VALUE (not the local's stack address).
void __fastcall M21(void* self, void*, uint32_t* out) {
    lab::rec(21, self, *out);
    const uint32_t r = lab::ret32();
    *out = ((r & 3u) == 0) ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_nodeTab[(r >> 2) % 5]));
}
} // namespace

LAB_TEST(0x0041CE30, 76, ZEngineDataBase_ClearSaveLoadFlags) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0041CE30;
    lab::MockVT vt;
    vt.set(21, (void*)&M21);
    alignas(16) uint8_t self[0x40], obj[0x40], nodes[5][0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int k = 0; k < 5; ++k) { sc.add(nodes[k], sizeof nodes[k]); g_nodeTab[k] = nodes[k]; }
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        for (int k = 0; k < 5; ++k) lab::fill(c.rng, nodes[k], sizeof nodes[k]);
        sys.fill(c.rng);
        lab::putp(obj, 0, vt.slot);
        lab::putp(sys.engine, 0xAD8, obj);                              // engine->0xAD8: the object whose slot 21 runs
        const uint32_t r = c.rng.u32();
        lab::putp(obj, 8, (i % 4 == 0) ? nullptr : g_nodeTab[(r >> 3) % 5]);   // the head node (null a quarter of the time)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZEngineDataBase_ClearSaveLoadFlags(self, nullptr); });
    }
}
