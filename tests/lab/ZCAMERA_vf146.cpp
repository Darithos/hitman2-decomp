// Differential test: ZCAMERA_vf146 (0x00435210) against the original code. Lab v2: the three direct callees are mocked (tests/lab/callmock.h), the two virtual calls on the argument object
// go through a mock vtable:
//   slot 10 (obj.vf10(this, 0))  logs its arguments, then RE-WRITES this->0x44 (the original re-reads the flag dword after the call and restores the value it read BEFORE the call at the end)
//   0x00434840 / 0x004349F0      __thiscall(this, obj), RET 4; log this->0x18 as it is AT the call (the store of 0 comes before 0x00434840 only), then scribble this->0x18 and this->0x44
//   0x00430070                   __thiscall(this, obj), RET 4; returns a random FULL EAX (the real one writes all of EAX: `mov eax,[this+0x28]`)
//   slot 11 (obj.vf11())         naked pass-through mock: like an unknown virtual target it sometimes returns WITHOUT writing EAX (then EAX must still be 0x00430070's result), sometimes writes only AL.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZCAMERA_vf146.cpp"

namespace {
uint8_t* g_self = nullptr;                                          // the camera object of this run (the mocks poke at it)

void __fastcall MSlot10(void* obj, void*, void* thisArg, uint32_t zero) {   // RET 8
    lab::rec(10, obj, thisArg, zero);
    lab::put32(g_self, 0x44, lab::ret32());                         // changes the flag dword behind the function's back (and may set / clear 0x10000)
}
uint32_t __fastcall M434840(void* self, void*, void* obj) {         // RET 4
    lab::rec(0x00434840, self, obj);
    lab::g_env.log.push_back(lab::get32(g_self, 0x18));             // the store of 0 happens BEFORE this call
    lab::g_env.log.push_back(lab::get32(g_self, 0x44));
    lab::put32(g_self, 0x18, lab::ret32());
    lab::put32(g_self, 0x44, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M4349F0(void* self, void*, void* obj) {         // RET 4
    lab::rec(0x004349F0, self, obj);
    lab::g_env.log.push_back(lab::get32(g_self, 0x18));             // untouched on this path
    lab::g_env.log.push_back(lab::get32(g_self, 0x44));
    lab::put32(g_self, 0x18, lab::ret32());
    lab::put32(g_self, 0x44, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M430070(void* self, void*, void* obj) {         // RET 4
    lab::rec(0x00430070, self, obj);
    lab::g_env.log.push_back(lab::get32(g_self, 0x44));
    lab::put32(g_self, 0x44, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl H11(void* obj, uint32_t eaxIn) {
    lab::rec(11, obj);
    const uint32_t r = lab::ret32();
    switch (r & 7) {
        case 0: case 1: return eaxIn;                               // never writes EAX: the caller (0x00430070's result) gets its own EAX back
        case 2: return (eaxIn & 0xFFFFFF00u) | ((r >> 8) & 0xFFu);  // only AL written
        default: return lab::ret32();
    }
}
__declspec(naked) void MSlot11() {          // __thiscall, no stack arguments, RET 0
    __asm {
        push eax
        push ecx
        call H11
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00435210, 77, ZCAMERA_vf146) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                // RET 4
    const Fn original = (Fn)0x00435210;
    lab::CallMocks cm;
    cm.mock(0x00434840, (void*)&M434840);
    cm.mock(0x004349F0, (void*)&M4349F0);
    cm.mock(0x00430070, (void*)&M430070);
    cm.sites({0x00435239, 0x00435240, 0x00435248});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(10, (void*)&MSlot10);
    vt.set(11, (void*)&MSlot11);
    alignas(16) uint8_t self[0x60];
    alignas(16) uint8_t obj[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    g_self = self;
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        uint32_t fl = lab::get32(self, 0x44);
        switch (i & 3) {                                            // the flag bit that selects the branch is tested AFTER vf10, but vf10 rewrites the dword: both orders occur
            case 0: fl |= 0x10000u; break;
            case 1: fl &= ~0x10000u; break;
            default: break;
        }
        lab::put32(self, 0x44, fl);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj); }, [&] { return h2::impl::ZCAMERA_vf146(self, nullptr, obj); });
    }
    g_self = nullptr;
}
