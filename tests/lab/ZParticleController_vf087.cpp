// Differential test: ZParticleController_vf087 (0x00446AB0) against the original code. The object only needs the vtable (slot 129 = the forwarded call: __thiscall with FIVE stack
// arguments, RET 0x14, mocked: it logs this, the message dwords, the two by-value temporaries and the CONTENTS of the 12-byte result buffer it receives (must be zero at entry), then writes
// all 12 bytes with scripted data), the id word at +0x28420, g_pSysInterface (fixture SysIf, dword +0x38 read) and a message block (magic, two dwords, the address of dword +8 is passed on).
// The direct call 0x005E5F20 (thiscall, RET 4) is mocked at its call site: it logs the source pointer + value and stores a scripted dword (different from the source) into ITS destination,
// the caller's second temporary, so a swapped temp1/temp2 or a wrong destination shows in the logged arguments. The handler global 0x006A8C88 is a logging naked mock or null (INT3, resumed
// by this test's vectored handler). Only the touched parts of the 0x28440-byte object are Scene regions (+0..+0x40 and +0x28420..+0x28440).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZParticleController_vf087.cpp"

namespace {
LONG CALLBACK BpVeh(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xCCCCCCCCu, nullptr);
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;
    return EXCEPTION_CONTINUE_EXECUTION;
}
uint32_t __cdecl HHandler(uint32_t eaxIn) {
    lab::rec(0x00006A88u, nullptr);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Int3HandlerMock() {
    __asm {
        push eax
        call HHandler
        add  esp, 4
        ret
    }
}
// slot 129: __thiscall(this, a1, a2, a3 = &result buffer, a4, a5), RET 0x14. The buffer address is a stack address (differs between the runs): log its CONTENTS.
uint32_t __fastcall Fwd129(void* self, void*, uint32_t a1, void* a2, uint32_t* buf, uint32_t a4, uint32_t a5) {
    lab::rec(129u, self, a1, a2, a4, a5);
    lab::rec(0xB0F0B0F0u, nullptr, buf[0], buf[1], buf[2]);
    buf[0] = lab::ret32(); buf[1] = lab::ret32(); buf[2] = lab::ret32();         // the callee may write the whole 12-byte local
    return lab::ret32();
}
// 0x005E5F20: __thiscall(ecx = destination, src pointer), RET 4. The destination is a stack temporary of the caller (address differs): scripted store, the source value is logged.
uint32_t __fastcall Copy5E5F20(void* dst, void*, const uint32_t* src) {
    lab::rec(0x005E5F20u, nullptr, (uint32_t)(uintptr_t)src, *src);
    *(uint32_t*)dst = lab::ret32();
    return (uint32_t)(uintptr_t)dst;
}
alignas(16) uint8_t g_obj[0x28440];
} // namespace

LAB_TEST(0x00446AB0, 137, ZParticleController_vf087) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x00446AB0;
    void* const veh = AddVectoredExceptionHandler(1, BpVeh);
    lab::CallMocks cm;
    cm.mock(0x005E5F20, (void*)&Copy5E5F20);
    cm.sites({0x00446B14});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(129, (void*)&Fwd129);
    lab::SysIf sys;
    alignas(16) uint8_t msg[0x20];
    lab::Scene sc;
    sc.add(g_obj, 0x40);
    sc.add(g_obj + 0x28420, 0x20);
    sc.add(msg, sizeof msg);
    sys.declare(sc);
    sc.global(0x006A8C88);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, g_obj, 0x40);
        lab::fill(c.rng, g_obj + 0x28420, 0x20);
        lab::putp(g_obj, 0, vt.slot);
        lab::fill(c.rng, msg, sizeof msg);
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, c.rng.below(3) == 0 ? 0u : (uint32_t)(uintptr_t)&Int3HandlerMock);
        if (c.rng.below(3) != 0) lab::put32(msg, 0, 0x12345678u);                   // magic present most of the time
        uint32_t id = c.rng.u32();
        const unsigned m = c.rng.below(4);
        if (m < 2) id = (id & 0xFFFF0000u) | (lab::get32(g_obj, 0x28420) & 0xFFFFu);  // equal low words (high word junk)
        else if (m == 2) id = (id & 0xFFFF0000u) | ((lab::get32(g_obj, 0x28420) + 1u) & 0xFFFFu);   // differ by one
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_obj, id, msg); }, [&] { return h2::impl::ZParticleController_vf087(g_obj, nullptr, id, msg); });
    }
    RemoveVectoredExceptionHandler(veh);
}
