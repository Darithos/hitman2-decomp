// Differential test: ZConditionList_vf141 (0x0046D850) against the original code. Lab v2 + global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; helper = sys+0x98; the key-state object
// is a mock block stored at sys+0x1704). EAX at entry is chosen per case (lab::EaxThunk) and passed as `entryEax`: the first return path gives it back unchanged.
// Direct calls mocked: 0x00422270 (plain RET: returns the scene mock object), 0x00424330 (GeomRefToPtr: null 1/4 of the time, else the object mock). Virtual mocks:
//   scene object slot 34 (+0x88: 2 stack args, writes a scripted dword through the pointer in the 2nd; stack address -> logged by content), object slot 34 (1 arg: 3 dwords),
//   this slot 144 (+0x240: naked, logs whether its ENTRY EAX is the address of the buffer it was given and the buffer content; returns a random value),
//   key object slot 14 (+0x38: naked, 2 stack args, returns only AL half of the time: (entry EAX & ~0xFF) | random AL, sometimes the entry EAX unchanged, sometimes a random EAX; the
//   entry EAX is logged: the original calls it with the system pointer, or with the previous result: a reimplementation that does not preload EAX diverges).
// Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "entry_eax.h"
#include "../../src/engine/ZConditionList_vf141.cpp"

namespace {
alignas(16) uint8_t g_sceneObj[0x40], g_obj2[0x40];
uint32_t __fastcall M422270(void* ecxv, void*) {
    lab::rec(0x00422270, ecxv);
    return (uint32_t)(uintptr_t)g_sceneObj;
}
uint32_t __fastcall M424330(void* ecxv, void*, uint32_t arg) {
    lab::rec(0x00424330, ecxv, arg);
    return (lab::ret32() & 3) ? (uint32_t)(uintptr_t)g_obj2 : 0u;
}
uint32_t __fastcall MScene34(void* self, void*, uint32_t str, uint32_t p) {
    lab::rec(34, self, str, *reinterpret_cast<uint32_t*>(p));
    *reinterpret_cast<uint32_t*>(p) = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall MObj34(void* self, void*, uint32_t p) {
    uint32_t* const v = reinterpret_cast<uint32_t*>(p);
    lab::rec(34, self, v[0], v[1], v[2]);
    v[0] = lab::ret32(); v[1] = lab::ret32(); v[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl H144(void* ecxv, uint32_t eaxIn, uint32_t id, uint32_t p) {
    const uint32_t* const v = reinterpret_cast<const uint32_t*>(p);
    lab::rec(id, ecxv, eaxIn == p ? 1u : 0u, v[0], v[1], v[2]);
    return lab::ret32();                                            // (never the entry EAX: it is a stack address, different in the two runs)
}
__declspec(naked) void MSlot144() { __asm { push dword ptr [esp + 4]
                                            push 144
                                            push eax
                                            push ecx
                                            call H144
                                            add  esp, 16
                                            ret  4 } }
uint32_t __cdecl HKey(void* ecxv, uint32_t eaxIn, uint32_t id, uint32_t a1, uint32_t a2) {
    lab::rec(id, ecxv, eaxIn, a1, a2);
    const uint32_t r = lab::ret32();
    const uint32_t v = r & 7;
    if (v < 2) return eaxIn;                                        // returns without writing EAX
    if (v < 6) return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 1u);  // returns with `mov al, x` only
    return lab::ret32();
}
__declspec(naked) void MKey() { __asm { push dword ptr [esp + 8]
                                        push dword ptr [esp + 8]
                                        push 14
                                        push eax
                                        push ecx
                                        call HKey
                                        add  esp, 20
                                        ret  8 } }
} // namespace

LAB_TEST(0x0046D850, 354, ZConditionList_vf141) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0046D850);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&M422270);
    cm.mock(0x00424330, (void*)&M424330);
    cm.sites({0x0046D881, 0x0046D8B2});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80], blk28[0x10], keyObj[0x20];
    lab::MockVT vtSelf, vtScene, vtObj2, vtKey;
    vtSelf.set(144, (void*)&MSlot144);
    vtScene.set(34, (void*)&MScene34);
    vtObj2.set(34, (void*)&MObj34);
    vtKey.set(14, (void*)&MKey);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(blk28, sizeof blk28);
    sc.add(keyObj, sizeof keyObj);
    sc.add(g_sceneObj, sizeof g_sceneObj);
    sc.add(g_obj2, sizeof g_obj2);
    sys.declare(sc);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, blk28, sizeof blk28);
        lab::fill(c.rng, keyObj, sizeof keyObj);
        lab::fill(c.rng, g_sceneObj, sizeof g_sceneObj);
        lab::fill(c.rng, g_obj2, sizeof g_obj2);
        sys.fill(c.rng);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(g_sceneObj, 0, vtScene.slot);
        lab::putp(g_obj2, 0, vtObj2.slot);
        lab::putp(keyObj, 0, vtKey.slot);
        lab::putp(sys.blk, 0x1704, keyObj);
        lab::putp(self, 0x28, blk28);
        const uint32_t nv[] = {0u, 1u, 2u, 5u, c.rng.u32(), c.rng.below(8)};
        const uint32_t n = nv[c.rng.below(6)];
        lab::put32(blk28, 8, n);
        const uint32_t iv[] = {0u, 1u, 2u, n - 2u, n - 1u, n, n + 1u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, c.rng.u32(), c.rng.below(6)};
        lab::put32(self, 0x2C, iv[c.rng.below(12)]);
        lab::put32(self, 0x20, c.rng.below(5) ? 1u : c.rng.u32());
        lab::put32(self, 0x30, c.rng.coin() ? 0u : c.rng.u32() | 1u);
        lab::put32(self, 0x34, c.rng.u32());
        self[0x38] = c.rng.below(3) ? (uint8_t)(c.rng.u32() | 1u) : 0;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZConditionList_vf141(self, k); });
    }
}
