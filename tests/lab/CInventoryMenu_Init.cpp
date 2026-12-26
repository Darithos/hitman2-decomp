// Differential test: CInventoryMenu_Init (0x005481C0), __thiscall with 2 stack arguments (RET 8; the first, ZWINGROUP*, is not read; the second is the DBREAD stream).
// Mocks: 0x005C1430 (DBREAD read, __thiscall, RET 0; zero about half of the time so the "text table handle == 0" branch is driven), 0x005C10C0 (DBREAD::GetRefTab,
// __thiscall, RET 4), 0x004206E0 (RegisterZMsg, __thiscall, RET 16). Virtual: slot 24 of the OSD object [g_pSysInterface+0x189C] (2 args; the object is
// null in some cases), slot 3 of the object [g_pSysInterface+0x1704] (3 args; a NAKED pass-through mock that logs ECX, the 3 args and its entry EAX and
// returns that EAX unchanged / with AL replaced / random, so a missing EAX preload fails). EAX = slot 3's result, compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/items/CInventoryMenu_Init.cpp"

namespace {
uint32_t __cdecl cim_s3_log(uint32_t eaxIn, uint32_t ecxIn, const uint32_t* a) {
    lab::rec(0x00548103u, (void*)(uintptr_t)ecxIn, a[0], a[1], a[2], eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void cim_s3_mock() {
    __asm {
        lea  edx, [esp + 4]
        push edx
        push ecx
        push eax
        call cim_s3_log
        add  esp, 12
        ret  12
    }
}
} // namespace

LAB_TEST(0x005481C0, 965, CInventoryMenu_Init) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, void*, void*);
    const Fn original = (Fn)0x005481C0;
    lab::CallMocks cm;
    cm.mock(0x005C1430, (void*)&lab::MockZ<0x005C1430>::fn);
    cm.mock(0x005C10C0, (void*)&lab::MockU32<0x005C10C0, uint32_t>::fn);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x005481D4, 0x005481E1, 0x005481EE, 0x005481FB, 0x0054820F, 0x00548216, 0x00548223, 0x00548230, 0x0054823D, 0x0054824A, 0x00548257, 0x00548264,
              0x00548271, 0x0054827E, 0x0054828B, 0x00548298, 0x005482A5, 0x005482B2, 0x005482BB, 0x005483B7, 0x005483DC, 0x00548400, 0x00548425, 0x0054844A,
              0x0054846E, 0x00548493, 0x005484B8, 0x005484DF, 0x00548507, 0x0054852F, 0x00548556});
    if (!cm.ok()) c.fail("call mock setup failed");

    alignas(16) static uint8_t self[0x300];
    alignas(16) static uint8_t stream[0x20];
    alignas(16) static uint8_t osd[0x40];
    alignas(16) static uint8_t prof[0x40];
    lab::MockVT osdVt, profVt;
    osdVt.set(24, (void*)&lab::MockU32<24, uint32_t, uint32_t>::fn);
    profVt.set(3, (void*)&cim_s3_mock);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(osd, sizeof osd);
    sc.add(prof, sizeof prof);
    sys.declare(sc);

    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, osd, sizeof osd);
        lab::fill(c.rng, prof, sizeof prof);
        sys.fill(c.rng);
        lab::putp(osd, 0, osdVt.slot);
        lab::putp(prof, 0, profVt.slot);
        lab::putp(sys.blk, 0x189C, (i % 4 == 3) ? nullptr : (void*)osd);
        lab::putp(sys.blk, 0x1704, prof);
        void* const group = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(self, nullptr, group, stream); },
                  [&] { return h2::impl::CInventoryMenu_Init(self, nullptr, group, stream); });
    }
}
