// Differential test: ZHitmanActionReloadItem_Execute (0x00525510, __thiscall, no stack argument, plain RET) against the original code. The dword at this+0x5D (unaligned) is zero about half of the time:
//   non-zero -> tail jump to 0x00485A90 (mocked at the jmp site 0x00525547, __thiscall plain RET; logs ECX; its random result is the function's EAX);
//   zero     -> owner = this+0xC: virtual slot 4 (`call [eax+0x10]`, no stack argument) is a NAKED mock that logs ECX and the ENTRY EAX (the owner's vtable pointer: a missing preload shows in the log)
//               and returns null or the object `obj2`; obj2's slot 171 (`call [edx+0x2AC]`, 2 stack arguments = 5, 0) is a normal mock; 0x004859B0 (direct, one stack argument) is a normal mock whose full
//               random result becomes (r & 0xFFFFFF00) in the original (`xor al,al`).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHitmanActionReloadItem_Execute.cpp"

namespace {
void* g_obj2 = nullptr;
uint32_t __cdecl HOwner(void* self, uint32_t eaxIn) {
    lab::rec(4, self, eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : (uint32_t)(uintptr_t)g_obj2;
}
__declspec(naked) void M4() {                       // __thiscall, no stack argument, plain RET
    __asm {
        push eax
        push ecx
        call HOwner
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00525510, 60, ZHitmanActionReloadItem_Execute) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00525510;
    lab::CallMocks cm;
    cm.mock(0x004859B0, (void*)&lab::MockU32<0x004859B0, uint32_t>::fn);
    cm.mock(0x00485A90, (void*)&lab::MockU32<0x00485A90>::fn);
    cm.sites({0x0052553A, 0x00525547});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtOwner, vtObj;
    vtOwner.set(4, (void*)&M4);
    vtObj.set(171, (void*)&lab::MockU32<171, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t owner[0x40];
    alignas(16) uint8_t obj2[0x40];
    g_obj2 = obj2;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    sc.add(obj2, sizeof obj2);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, obj2, sizeof obj2);
        lab::putp(owner, 0, vtOwner.slot);
        lab::putp(obj2, 0, vtObj.slot);
        lab::putp(self, 0x0C, owner);
        switch (c.rng.u32() % 4) {
            case 0: lab::put32(self, 0x5D, 0u); break;
            case 1: lab::put32(self, 0x5D, 0u); break;
            case 2: lab::put32(self, 0x5D, 1u); break;
            default: break;                                  // random dword (almost always non-zero)
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHitmanActionReloadItem_Execute(self, nullptr); });
    }
}
