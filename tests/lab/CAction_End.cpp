// Differential test: CAction_End (0x004897B0, __thiscall, plain RET; EAX = [sys+0x98], [this+0xA0] or the second FreeString result). g_pSysInterface = the SysIf fixture
// (engine block at +0x98, its +0xAD8 manager null or a mock object). Direct callees mocked at every site: GetCurrentController 0x00488BD0 (logs ECX = this with CL cleared,
// returns null or a controller mock), SysMem::GetObject 0x0040D7D0 (logs ECX = the handle, returns null or one of two objects), GeomPtrToRef 0x00424310 (thiscall, 1 arg),
// SetControl 0x005BBFA0 (thiscall, 2 args), FreeString 0x004141A0 (thiscall, 1 arg). Virtual mocks: controller slots 34 / 33 (1 arg), geom slot 71 (3 args), the iterator's slot 18
// (1 arg: writes *pos) and slot 20 (NAKED: logs whether its entry EAX equals its pos argument, i.e. the preload, then writes *pos = 0 a third of the time else non-zero, returns a
// handle), the manager's slot 144 (NAKED: 2 args, logs its entry EAX = [sys+0x98]), the list's slot 10 (NAKED: 1 arg, logs its entry EAX = ref and returns it, 0 or a random value),
// the result's slot 131 (1 arg). The pos pointer itself (a stack address, different on the two sides) is never logged. The shared action list [this+0x12C] holds this and other
// action blocks; the string at [o+4] is the 7 bytes of the .data global 0x00680E38 (declared, randomised) with one byte changed half of the time.
#include "lab.h"
#include "sysif.h"
#include "callmock.h"
#include "../../src/engine/CAction_End.cpp"

namespace {
uint8_t* cae_ctrl = nullptr;
uint8_t* cae_objs[2] = {nullptr, nullptr};
uint8_t* cae_res = nullptr;

uint32_t __fastcall cae_M488(void* ecx, void*) {
    lab::rec(0x00488BD0, ecx);
    return lab::ret32() % 4 == 0 ? 0u : (uint32_t)(uintptr_t)cae_ctrl;
}
uint32_t __fastcall cae_M40D(void* ecx, void*) {
    lab::rec(0x0040D7D0, ecx);
    const uint32_t r = lab::ret32() % 3;
    return r == 0 ? 0u : (uint32_t)(uintptr_t)cae_objs[r - 1];
}
uint32_t __fastcall cae_M18(void* self, void*, uint32_t p) {
    lab::rec(18, self);
    *(uint32_t*)(uintptr_t)p = lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl cae_H20(uint32_t eaxIn, void* self, uint32_t p) {
    lab::rec(20, self, eaxIn == p ? 1u : 0u);
    *(uint32_t*)(uintptr_t)p = (lab::ret32() % 3 == 0) ? 0u : (lab::ret32() | 1u);
    return lab::ret32();
}
__declspec(naked) void cae_M20() {
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call cae_H20
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl cae_H144(uint32_t eaxIn, void* self, uint32_t a, uint32_t b) {
    lab::rec(144, self, a, b, eaxIn);
    return lab::ret32() % 3 == 0 ? 0u : (uint32_t)(uintptr_t)cae_res;
}
__declspec(naked) void cae_M144() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        call cae_H144
        add  esp, 16
        ret  8
    }
}
uint32_t __cdecl cae_H10(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(10, self, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return 0u;
        default: return lab::ret32();
    }
}
__declspec(naked) void cae_M10() {
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call cae_H10
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004897B0, 716, CAction_End) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004897B0;
    alignas(16) uint8_t self[0x140];
    alignas(16) uint8_t next[0x140];
    alignas(16) uint8_t acts[3][0x100];
    alignas(16) uint8_t list[0x20];
    alignas(16) uint8_t ctrl[0x10];
    alignas(16) uint8_t geom[0x20];
    alignas(16) uint8_t hb[0x10];
    alignas(16) uint8_t it[0x10];
    alignas(16) uint8_t mgr[0x10];
    alignas(16) uint8_t res[0x20];
    alignas(16) uint8_t lst[0x10];
    alignas(16) uint8_t objA[0x130];
    alignas(16) uint8_t objB[0x130];
    alignas(16) uint8_t str[0x10];
    cae_ctrl = ctrl; cae_objs[0] = objA; cae_objs[1] = objB; cae_res = res;
    lab::MockVT vtCtrl, vtGeom, vtIt, vtMgr, vtRes, vtLst;
    vtCtrl.set(34, (void*)&lab::MockU32<34, uint32_t>::fn);
    vtCtrl.set(33, (void*)&lab::MockU32<33, uint32_t>::fn);
    vtGeom.set(71, (void*)&lab::MockU32<71, uint32_t, uint32_t, uint32_t>::fn);
    vtIt.set(18, (void*)&cae_M18);
    vtIt.set(20, (void*)&cae_M20);
    vtMgr.set(144, (void*)&cae_M144);
    vtLst.set(10, (void*)&cae_M10);
    vtRes.set(131, (void*)&lab::MockU32<131, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x00488BD0, (void*)&cae_M488);
    cm.mock(0x0040D7D0, (void*)&cae_M40D);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.mock(0x004141A0, (void*)&lab::MockU32<0x004141A0, uint32_t>::fn);
    cm.sites({0x004897BB, 0x004898E2, 0x00489968, 0x004899D2, 0x00489A05, 0x00489A4D, 0x00489A63});
    if (!cm.ok()) { c.bad++; return; }
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(next, sizeof next);
    sc.add(acts, sizeof acts);
    sc.add(list, sizeof list);
    sc.add(ctrl, sizeof ctrl);
    sc.add(geom, sizeof geom);
    sc.add(hb, sizeof hb);
    sc.add(it, sizeof it);
    sc.add(mgr, sizeof mgr);
    sc.add(res, sizeof res);
    sc.add(lst, sizeof lst);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sc.add(str, sizeof str);
    sys.declare(sc);
    sc.global(0x006ABD36, 2);
    sc.global(0x00680E38, 7);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, next, sizeof next);
        lab::fill(c.rng, acts, sizeof acts);
        lab::fill(c.rng, list, sizeof list);
        lab::fill(c.rng, ctrl, sizeof ctrl);
        lab::fill(c.rng, geom, sizeof geom);
        lab::fill(c.rng, hb, sizeof hb);
        lab::fill(c.rng, it, sizeof it);
        lab::fill(c.rng, mgr, sizeof mgr);
        lab::fill(c.rng, res, sizeof res);
        lab::fill(c.rng, lst, sizeof lst);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::fill(c.rng, str, sizeof str);
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        lab::putp(ctrl, 0, vtCtrl.slot);
        lab::putp(geom, 0, vtGeom.slot);
        lab::putp(it, 0, vtIt.slot);
        lab::putp(mgr, 0, vtMgr.slot);
        lab::putp(res, 0, vtRes.slot);
        lab::putp(lst, 0, vtLst.slot);
        // the shared action list: this and the other action blocks
        uint8_t* const pool[4] = {self, acts[0], acts[1], acts[2]};
        const uint32_t ln = c.rng.below(6);
        lab::put32(list, 0, ln);
        for (uint32_t k = 0; k < 6; ++k) lab::putp(list, 4 + 4 * k, pool[c.rng.below(4)]);
        for (auto& a : acts) a[0x88] = c.rng.coin() ? 0 : (uint8_t)(1 + c.rng.below(255));
        lab::putp(self, 0x12C, c.rng.below(5) == 0 ? nullptr : (void*)list);
        self[0x88] = c.rng.below(3) == 0 ? 0 : (uint8_t)(1 + c.rng.below(255));
        self[0x8F] = c.rng.coin() ? 0 : (uint8_t)(1 + c.rng.below(255));
        lab::put32(self, 0x94, c.rng.below(4));
        lab::put32(self, 0xA8, c.rng.coin() ? 0u : 1u + c.rng.below(3));
        lab::putp(self, 0xAC, next);
        lab::put32(self, 0xA0, c.rng.below(3) == 0 ? 0u : c.rng.u32());
        lab::put32(self, 0xA4, c.rng.below(3) == 0 ? 0u : c.rng.u32());
        lab::putp(self, 0x6E, geom);
        lab::putp(geom, 0x10, hb);
        lab::putp(hb, 8, c.rng.below(5) == 0 ? nullptr : (void*)it);
        lab::putp(sys.engine, 0xAD8, c.rng.below(4) == 0 ? nullptr : (void*)mgr);
        lab::putp(res, 0x18, lst);
        // objects returned by GetObject: +4 = the name (null, or "Action\0" from the global with one byte changed half of the time)
        for (auto* o : {objA, objB}) lab::putp(o, 4, c.rng.below(4) == 0 ? nullptr : (void*)str);
        for (unsigned k = 0; k < 7; ++k) str[k] = sc.getG<uint8_t>(0x00680E38 + k);
        if (c.rng.coin()) str[c.rng.below(7)] ^= (uint8_t)(1 + c.rng.below(255));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CAction_End(self, nullptr); });
    }
}
