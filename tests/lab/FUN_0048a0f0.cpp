// Differential test: FUN_0048a0f0 (0x0048A0F0) against the original code. __thiscall, no stack argument, plain RET, EAX compared in full.
// Fixtures: g_pSysInterface (0x006A8C64) -> a 0x100 block (+0x98 -> an engine-database block, logged as ECX); this+0x6E -> holder, holder+8 -> a block whose
// +0x3C flags give the early return (bit 10) when the byte this+0x8E is set.
// Direct callees (fastcall mocks that log ECX): 0x00422270 GetSceneCom returns the scene block (MockVT slot 34: logs the address argument and the dword its out
// pointer holds at entry (0: the original's initialisation), writes a scripted ref); 0x00424330 GeomRefToPtr (logs ref) returns the geom block or null;
// 0x0048A680 (RET 4) logs its argument; 0x00489ED0 / 0x00489FB0 (RET 4) are NAKED mocks that log ECX, the argument and the entry EAX and return the entry EAX
// (the original's preloaded g) or a scripted value. Items: up to 4 blocks at this+0xAC with a MockVT slot 33 (one argument, AL tested: MockBool); count this+0xA8 0..4;
// the bit 1 of each item's +0x84 random.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0048a0f0.cpp"

namespace {
uint8_t* uegF0F0_scene;
uint8_t* uegF0F0_geom;
void* __fastcall uegF0F0_M2270(void* self, void*) { lab::rec(0x00422270, self); return uegF0F0_scene; }
uint32_t __fastcall uegF0F0_S34(void* self, void*, uint32_t a, uint32_t* out) {
    lab::rec(34, self, a, *out);
    *out = lab::ret32();
    return lab::ret32();
}
void* __fastcall uegF0F0_M4330(void* self, void*, uint32_t ref) { lab::rec(0x00424330, self, ref); return (lab::ret32() % 5 == 0) ? nullptr : uegF0F0_geom; }
uint32_t __cdecl uegF0F0_PTCore(uint32_t id, void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(id, self, a, eaxIn);
    return (lab::ret32() % 3 == 0) ? eaxIn : lab::ret32();
}
__declspec(naked) void uegF0F0_MED0() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        push 0x00489ED0
        call uegF0F0_PTCore
        add  esp, 16
        ret  4
    }
}
__declspec(naked) void uegF0F0_MFB0() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        push 0x00489FB0
        call uegF0F0_PTCore
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x0048A0F0, 321, FUN_0048a0f0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0048A0F0;
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&uegF0F0_M2270);
    cm.mock(0x00424330, (void*)&uegF0F0_M4330);
    cm.mock(0x0048A680, (void*)&lab::MockU32<0x0048A680, uint32_t>::fn);
    cm.mock(0x00489ED0, (void*)&uegF0F0_MED0);
    cm.mock(0x00489FB0, (void*)&uegF0F0_MFB0);
    cm.sites({0x0048A133, 0x0048A162, 0x0048A1C0, 0x0048A1DD, 0x0048A216, 0x0048A225});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtScene, vtItem;
    vtScene.set(34, (void*)&uegF0F0_S34);
    vtItem.set(33, (void*)&lab::MockBool<33, uint32_t>::fn);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t holder[0x20];
    alignas(16) uint8_t flags[0x40];
    alignas(16) uint8_t scene[0x20];
    alignas(16) uint8_t geom[0x20];
    alignas(16) uint8_t db[0x20];
    alignas(16) uint8_t items[4][0x90];
    alignas(16) uint8_t sys[0x100];
    uegF0F0_scene = scene;
    uegF0F0_geom = geom;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(holder, sizeof holder);
    sc.add(flags, sizeof flags);
    sc.add(scene, sizeof scene);
    sc.add(geom, sizeof geom);
    sc.add(db, sizeof db);
    sc.add(items, sizeof items);
    sc.globalPtr(0x006A8C64, sys, sizeof sys);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, holder, sizeof holder);
        lab::fill(c.rng, flags, sizeof flags);
        lab::fill(c.rng, scene, sizeof scene);
        lab::fill(c.rng, geom, sizeof geom);
        lab::fill(c.rng, db, sizeof db);
        lab::fill(c.rng, items, sizeof items);
        lab::fill(c.rng, sys, sizeof sys);
        lab::putp(sys, 0x98, db);
        lab::putp(self, 0x6E, holder);
        lab::putp(holder, 8, flags);
        lab::putp(scene, 0, vtScene.slot);
        self[0x8E] = (c.rng.u32() % 3 == 0) ? 0 : (uint8_t)(c.rng.u32() | 1);
        lab::put32(self, 0xA8, c.rng.u32() % 5);
        for (int k = 0; k < 4; ++k) {
            lab::putp(self, 0xAC + 4 * k, items[k]);
            lab::putp(items[k], 0, vtItem.slot);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0048a0f0(self, nullptr); });
    }
}
