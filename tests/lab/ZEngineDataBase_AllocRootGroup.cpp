// Differential test: ZEngineDataBase_AllocRootGroup (0x0041E320) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf) whose +0x98 object (the engine block) holds
// at +4 a mock object `obj` with a vtable; slot 2 (`call [edx+8]`, __thiscall, 4 stack arguments, RET 0x10) is a NAKED pass-through mock that logs ECX, EDX and the four stack arguments and
// returns either a pointer to one of two "room" blocks (the original dereferences EAX+0x54) or, half of the time, its ENTRY EAX unchanged like a callee that never writes EAX: the entry EAX
// is `sys` (the g_pSysInterface pointer), so the reimplementation only matches when it preloads EAX = sys like the original. Two vtables alternate (EDX differs).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZEngineDataBase_AllocRootGroup.cpp"

namespace {
uint32_t __cdecl H2(void* ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    lab::rec(2u, ecxv, edxv, a1, a2, a3, a4);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(lab::retPtr()));
}
__declspec(naked) void Mock2() {            // __thiscall, 4 stack arguments, RET 0x10
    __asm {
        push dword ptr [esp + 16]           // a4
        push dword ptr [esp + 16]           // a3
        push dword ptr [esp + 16]           // a2
        push dword ptr [esp + 16]           // a1
        push edx
        push eax
        push ecx
        call H2
        add  esp, 28
        ret  16
    }
}
} // namespace

LAB_TEST(0x0041E320, 37, ZEngineDataBase_AllocRootGroup) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0041E320;
    lab::MockVT vtA, vtB;
    vtA.set(2, (void*)&Mock2);
    vtB.set(2, (void*)&Mock2);
    lab::SysIf sys;
    alignas(16) uint8_t obj[0x40];
    alignas(16) uint8_t roomA[0x100];
    alignas(16) uint8_t roomB[0x100];
    lab::g_retPtrs = {roomA, roomB};
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    sc.add(roomA, sizeof roomA);
    sc.add(roomB, sizeof roomB);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, roomA, sizeof roomA);
        lab::fill(c.rng, roomB, sizeof roomB);
        sys.fill(c.rng);
        lab::putp(sys.engine, 4, obj);
        lab::putp(obj, 0, (i & 1) ? vtA.slot : vtB.slot);
        void* const self = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));      // `this` is not used by the original
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZEngineDataBase_AllocRootGroup(self, nullptr); });
    }
}
