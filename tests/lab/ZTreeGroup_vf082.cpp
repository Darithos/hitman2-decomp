// Differential test: ZTreeGroup_vf082 (0x00455700) against the original code. Direct calls mocked (callmock.h), the vtable slot 190 (0x2F8) mocked:
//  * the original keeps three structures in its own stack frame (iterator, callback object, holder): the mocks never log a stack address, they log OFFSETS relative to the holder
//    (so a wrong frame layout shows up), and 0x005C82E0 logs the callback object's defined fields ([0]=1.0 word from 0x005C83A0, [4]=0x5C8340, [0x44]-holder);
//  * 0x005AE590 (holder ctor) writes the WHOLE 0xAC-byte holder region (room check, R2) and starts a run; 0x005AE270 / 0x005AE2D0 write the iterator; 0x005AE2D0 returns a random
//    FULL EAX and makes the iterator non-zero for 0..6 passes (so the loop runs 0..6 times) and flips [g_pSysInterface+0x98] between two engine blocks (the original re-reads the
//    global chain every pass);
//  * 0x005AE5C0 (holder destructor) is a NAKED pass-through: it returns the EAX it was called with, like the real callee (which never writes EAX at its end). The result of
//    ZTreeGroup_vf082 is that EAX, so the test fails if the reimplementation does not preload it (callee-EAX rule);
//  * 0x00424320 / vf190 return zero about half of the time (the geometry node / the list may be null).
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZTreeGroup_vf082.cpp"

namespace {
uint32_t g_holder = 0, g_cnt = 0;
lab::SysIf* g_sys = nullptr;
alignas(16) uint8_t g_engine2[0x2000];
inline uint32_t U(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }

uint32_t __fastcall M5AE590(void* self, void*) {
    g_holder = U(self);
    g_cnt = 0;
    lab::rec(0x005AE590, nullptr);
    for (uint32_t i = 0; i < 0xAC; i += 4) lab::put32(self, i, lab::ret32());              // the whole holder region
    return lab::ret32();
}
uint32_t __fastcall M5C83A0(void* self, void*) {
    lab::rec(0x005C83A0, nullptr, U(self) - g_holder);
    lab::put32(self, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5C82E0(void* self, void*, uint32_t obj) {
    lab::rec(0x005C82E0, self, obj - g_holder, lab::get32((void*)(uintptr_t)obj, 0), lab::get32((void*)(uintptr_t)obj, 4), lab::get32((void*)(uintptr_t)obj, 0x44) - g_holder);
    return lab::ret32();
}
uint32_t __fastcall M5AE270(void* self, void*, uint32_t iter) {
    lab::rec(0x005AE270, nullptr, U(self) - g_holder, iter - g_holder);
    void* it = (void*)(uintptr_t)iter;
    lab::put32(it, 0, lab::ret32());
    lab::put32(it, 4, 0);
    lab::put32(it, 8, 1);
    return lab::ret32();
}
uint32_t __fastcall M5AE2D0(void* self, void*, uint32_t iter) {
    lab::rec(0x005AE2D0, nullptr, U(self) - g_holder, iter - g_holder);
    ++g_cnt;
    void* it = (void*)(uintptr_t)iter;
    const uint32_t v = lab::ret32();
    lab::put32(it, 0, (g_cnt <= 6 && (v & 3) != 0) ? (v | 1u) : 0u);
    lab::put32(it, 4, lab::ret32());
    lab::put32(it, 8, lab::ret32());
    if (g_sys) lab::putp(g_sys->blk, 0x98, (lab::ret32() & 1) ? (void*)g_sys->engine : (void*)g_engine2);
    return lab::ret32();                                                                   // random full EAX
}
uint32_t __cdecl H5AE5C0(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005AE5C0, nullptr, U(ecxv) - g_holder);
    return eaxIn;
}
__declspec(naked) void M5AE5C0() {          // __thiscall, no stack arguments, RET 0; returns the EAX it was called with
    __asm {
        push eax
        push ecx
        call H5AE5C0
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00455700, 252, ZTreeGroup_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00455700;
    lab::CallMocks cm;
    cm.mock(0x00425D50, (void*)&lab::MockU32<0x00425D50>::fn);
    cm.mock(0x005AE590, (void*)&M5AE590);
    cm.mock(0x005C83A0, (void*)&M5C83A0);
    cm.mock(0x005C82E0, (void*)&M5C82E0);
    cm.mock(0x005AE270, (void*)&M5AE270);
    cm.mock(0x005AE2D0, (void*)&M5AE2D0);
    cm.mock(0x00424320, (void*)&lab::MockZ<0x00424320, uint32_t>::fn);
    cm.mock(0x005BE0B0, (void*)&lab::MockU32<0x005BE0B0, uint32_t>::fn);
    cm.mock(0x005BE010, (void*)&lab::MockU32<0x005BE010>::fn);
    cm.mock(0x005AE5C0, (void*)&M5AE5C0);
    cm.sites({0x0045571E, 0x0045573B, 0x0045574F, 0x0045576B, 0x00455779, 0x00455787, 0x004557A1, 0x004557B0, 0x004557B7, 0x004557C5, 0x004557E1});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT vt;
    vt.set(190, (void*)&lab::MockZ<190>::fn);
    lab::SysIf sys;
    g_sys = &sys;
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_engine2, sizeof g_engine2);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_engine2, sizeof g_engine2);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        lab::putp(g_engine2, 0, sys.evt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZTreeGroup_vf082(self, nullptr); });
    }
    g_sys = nullptr;
}
