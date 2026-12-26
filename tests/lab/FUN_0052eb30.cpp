// Differential test: FUN_0052eb30 (0x0052EB30, __thiscall, 2 stack args, RET 8) against the original. g_pSysInterface = the SysIf fixture. The message is one of the six ids
// at this+0x604..0x60E (upper 16 bits of the argument random), 0x8000 or random; data is null or a test block. Mocked: 0x0052F610 (RET 8), 0x0052F320 / 0x0052F330 (RET 0),
// 0x0052FC20 / 0x0052ECA0 / 0x0052FCB0 (RET 4), 0x00422270 (returns the scene block; its slot 34 writes a scripted ref, RET 8), 0x004206E0 (RET 16, naked pass-through: entry EAX /
// AX only / full), slot 71 of the [this+0x6E] block (RET 12: logs ref, id and the dword behind the third argument), slot 34 of this (vtable 0x00659A28's WndMessage, RET 4,
// random EAX: only AL is tested). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_0052eb30.cpp"

namespace {
alignas(16) uint8_t T52EB30_scene[0x40];
alignas(16) uint8_t T52EB30_win[0x40];
alignas(16) uint8_t T52EB30_data[0x40];
lab::MockVT T52EB30_svt, T52EB30_wvt, T52EB30_tvt;

uint32_t __fastcall T52EB30_M422270(void* self, void*) {
    lab::rec(0x00422270, self);
    return (uint32_t)(uintptr_t)T52EB30_scene;
}
uint32_t __fastcall T52EB30_MS34(void* self, void*, uint32_t name, uint32_t* out) {
    lab::rec(0x1034, self, name, *out);
    *out = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall T52EB30_M71(void* self, void*, uint32_t ref, uint32_t id, const uint32_t* flag) {
    lab::rec(71, self, ref, id, *flag);
    return lab::ret32();
}
uint32_t __cdecl T52EB30_H4206E0(uint32_t eaxIn, void* ecxv, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    lab::rec(0x004206E0, ecxv, a, b, c, d, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFF0000u) | (lab::ret32() & 0xFFFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void T52EB30_M4206E0() {
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push ecx
        push eax
        call T52EB30_H4206E0
        add  esp, 24
        ret  16
    }
}
} // namespace

LAB_TEST(0x0052EB30, 363, FUN_0052eb30) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x0052EB30;
    lab::CallMocks cm;
    cm.mock(0x0052F610, (void*)&lab::MockU32<0x0052F610, uint32_t, uint32_t>::fn);
    cm.mock(0x0052F320, (void*)&lab::MockU32<0x0052F320>::fn);
    cm.mock(0x0052F330, (void*)&lab::MockU32<0x0052F330>::fn);
    cm.mock(0x00422270, (void*)&T52EB30_M422270);
    cm.mock(0x004206E0, (void*)&T52EB30_M4206E0);
    cm.mock(0x0052FC20, (void*)&lab::MockU32<0x0052FC20, uint32_t>::fn);
    cm.mock(0x0052ECA0, (void*)&lab::MockU32<0x0052ECA0, uint32_t>::fn);
    cm.mock(0x0052FCB0, (void*)&lab::MockU32<0x0052FCB0, uint32_t>::fn);
    cm.sites({0x0052EB5B, 0x0052EB66, 0x0052EB6D, 0x0052EB7E, 0x0052EBC9, 0x0052EBF3, 0x0052EC16, 0x0052EC32, 0x0052EC4E});
    if (!cm.ok()) c.fail("call mock setup failed");
    T52EB30_svt.set(34, (void*)&T52EB30_MS34);
    T52EB30_wvt.set(71, (void*)&T52EB30_M71);
    T52EB30_tvt.set(34, (void*)&lab::MockU32<34, uint32_t>::fn);
    static const uint32_t ids[6] = {0x604, 0x60C, 0x608, 0x606, 0x60A, 0x60E};
    alignas(16) uint8_t self[0x690];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(T52EB30_scene, sizeof T52EB30_scene);
    sc.add(T52EB30_win, sizeof T52EB30_win);
    sc.add(T52EB30_data, sizeof T52EB30_data);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, T52EB30_scene, sizeof T52EB30_scene);
        lab::fill(c.rng, T52EB30_win, sizeof T52EB30_win);
        lab::fill(c.rng, T52EB30_data, sizeof T52EB30_data);
        lab::putp(self, 0, T52EB30_tvt.slot);
        lab::putp(self, 0x6E, T52EB30_win);
        lab::putp(T52EB30_scene, 0, T52EB30_svt.slot);
        lab::putp(T52EB30_win, 0, T52EB30_wvt.slot);
        sys.fill(c.rng);
        const uint32_t pick = c.rng.below(9);
        uint32_t msg = c.rng.u32();
        if (pick < 6) msg = (msg & 0xFFFF0000u) | *(uint16_t*)(self + ids[pick]);
        else if (pick < 8) msg = (msg & 0xFFFF0000u) | 0x8000u;
        void* data = T52EB30_data;
        if ((pick == 0 || pick == 2 || pick == 3 || pick == 4) && c.rng.below(2) == 0) data = nullptr;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, msg, data); }, [&] { return h2::impl::FUN_0052eb30(self, nullptr, msg, data); });
    }
}
