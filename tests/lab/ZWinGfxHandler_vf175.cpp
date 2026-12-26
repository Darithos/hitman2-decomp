// Differential test: ZWinGfxHandler_vf175 (0x004BC1E0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; the engine object is sys.engine, the ECX of 0x00424330).
// Mocked direct calls (Lab v2): 0x00424330 (__thiscall, 1 arg: returns 0 or one of two "bx" objects) and 0x005BBFA0 (__thiscall, 2 args).
// Virtual methods: slot 159 on the PARENT argument is a NAKED mock (5 stack args) that, like real callees may, sometimes returns WITHOUT writing EAX: its entry EAX (= ebx, the result of 0x00424330)
// comes back and becomes `esi`, so the bx objects carry the same mock vtable as the created objects (82, 148, 139, 149, 83). Otherwise 0 or one of two created objects. The full EAX is compared.
// The text argument is a buffer whose first byte is '%' about half of the time (the pointer is logged: p or p+1).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZWinGfxHandler_vf175.cpp"

namespace {
typedef uint32_t U;
uint8_t* g_bx[2];
uint8_t* g_obj[2];

uint32_t __fastcall M424330(void* engine, void*, U id) {
    lab::rec(0x00424330, engine, id);
    const U r = lab::ret32();
    if ((r & 3) == 0) return 0;                                    // not found: early return 0
    return static_cast<U>(reinterpret_cast<uintptr_t>(g_bx[(r >> 2) & 1]));
}
uint32_t __cdecl H159(void* ecxv, U eaxIn, U id, U a1, U a2, U a3, U a4, U a5) {
    lab::rec(id, ecxv, a1, a2, a3, a4, a5);
    const U r = lab::ret32();
    switch (r & 7) {
        case 0: return 0;                                          // creation failed
        case 1: case 2: return eaxIn;                              // returns without writing EAX: ebx comes back
        case 3: case 4: return static_cast<U>(reinterpret_cast<uintptr_t>(g_obj[0]));
        default: return static_cast<U>(reinterpret_cast<uintptr_t>(g_obj[1]));
    }
}
__declspec(naked) void M159() {                                    // __thiscall, 5 stack args, RET 20
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push 159
        push eax
        push ecx
        call H159
        add  esp, 32
        ret  20
    }
}
} // namespace

LAB_TEST(0x004BC1E0, 168, ZWinGfxHandler_vf175) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, const char*);
    const Fn original = (Fn)0x004BC1E0;
    lab::MockVT pvt, ovt;
    pvt.set(159, (void*)&M159);
    ovt.set(82, (void*)&lab::MockU32<82>::fn);
    ovt.set(148, (void*)&lab::MockU32<148, U>::fn);
    ovt.set(139, (void*)&lab::MockU32<139, U>::fn);
    ovt.set(149, (void*)&lab::MockU32<149, U>::fn);
    ovt.set(83, (void*)&lab::MockU32<83>::fn);
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, U, U>::fn);
    cm.sites({0x004BC1F4, 0x004BC23E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90], parent[0x40], bx0[0x40], bx1[0x40], ob0[0x40], ob1[0x40], text[0x10];
    g_bx[0] = bx0; g_bx[1] = bx1;
    g_obj[0] = ob0; g_obj[1] = ob1;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(parent, sizeof parent);
    sc.add(bx0, sizeof bx0);
    sc.add(bx1, sizeof bx1);
    sc.add(ob0, sizeof ob0);
    sc.add(ob1, sizeof ob1);
    sc.add(text, sizeof text);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        uint8_t* const objs[] = {self, parent, bx0, bx1, ob0, ob1};
        const size_t sizes[] = {sizeof self, sizeof parent, sizeof bx0, sizeof bx1, sizeof ob0, sizeof ob1};
        for (int k = 0; k < 6; ++k) lab::fill(c.rng, objs[k], sizes[k]);
        lab::fill(c.rng, text, sizeof text);
        if (c.rng.coin()) text[0] = '%';
        sys.fill(c.rng);
        lab::putp(parent, 0, pvt.slot);
        for (uint8_t* o : {bx0, bx1, ob0, ob1}) lab::putp(o, 0, ovt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, parent, (const char*)text); },
                  [&] { return h2::impl::ZWinGfxHandler_vf175(self, nullptr, parent, (const char*)text); });
    }
}
