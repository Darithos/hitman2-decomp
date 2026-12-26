// Differential test: ZEngineDataBase_LoadGame (0x0041C780) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface) -> lab::SysIf block (+0x18A8 receives the slot).
// The 0x755C-byte frame of the original (chkstk'd, runs natively, not mocked) holds: name@0, marker@4, the ZLoadGame object@8 (0x24 bytes), the 0x7530-byte buffer@0x2C.
// Direct calls mocked (callmock.h); the reader object and the out-variables live on the stack, so the mocks log a HASH OF THE OBJECT'S BYTES or the OFFSET relative to the object
// instead of stack addresses (the frames of the two runs differ):
//  * 0x0042B790 ctor (this, buf, size): logs size and buf-this (= 0x24 when the layout matches), writes the WHOLE 0x24-byte object; result dead;
//  * 0x0042B800 / 0x0042B9B0 / 0x0042B9D0: log their arguments and the object hash;
//  * 0x0042BDE0 (operator>>(int*)): logs (int* - this) (= -4) and writes the marker: 0x40 half of the time, else a random value;
//  * 0x0042BFA0 (operator>>(char**)): logs (char** - this) (= -8) AND the value of *char** at the call (the original zeroes it first), writes the name pointer: 0 a quarter of the time;
//  * 0x0042B7D0 (~ZLoadGame): logs the object hash, returns a random FULL EAX (its upper 24 bits must survive into the function's EAX);
//  * 0x0041CD80, 0x0041CC70 (name), 0x004029D0 (__cdecl, name): logged, scripted results.
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZEngineDataBase_LoadGame.cpp"

namespace {
bool onStack(const void* p) {
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    return p >= t->StackLimit && p < t->StackBase;
}
void logObj(const void* p, size_t n) {
    if (!onStack(p)) { lab::g_env.log.push_back(lab::u32Of(p)); return; }
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    const size_t room = static_cast<const uint8_t*>(t->StackBase) - static_cast<const uint8_t*>(p);
    if (room < n) n = room;
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 16777619u;
    lab::g_env.log.push_back(0x57AC0000u);
    lab::g_env.log.push_back(h);
}
void fillObj(void* p, size_t n) { for (size_t k = 0; k + 4 <= n; k += 4) lab::put32(p, k, lab::ret32()); }
uint32_t off(const void* p, const void* base) { return static_cast<uint32_t>(static_cast<const uint8_t*>(p) - static_cast<const uint8_t*>(base)); }

uint32_t __fastcall M42B790(void* self, void*, void* buf, uint32_t size) {
    lab::rec(0x0042B790, nullptr, size, off(buf, self));
    fillObj(self, 0x24);
    return lab::ret32();
}
uint32_t __fastcall M42B800(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x0042B800, nullptr, a, b);
    logObj(self, 0x24);
    return lab::ret32();
}
uint32_t __fastcall M42B9B0(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x0042B9B0, nullptr, a, b);
    logObj(self, 0x24);
    return lab::ret32();
}
uint32_t __fastcall M42B9D0(void* self, void*, uint32_t a) {
    lab::rec(0x0042B9D0, nullptr, a);
    logObj(self, 0x24);
    return lab::ret32();
}
uint32_t __fastcall M42BDE0(void* self, void*, void* pInt) {
    lab::rec(0x0042BDE0, nullptr, off(pInt, self));
    const uint32_t r = lab::ret32();
    lab::put32(pInt, 0, (r & 1) ? 0x40u : lab::ret32());
    logObj(self, 0x24);
    return lab::ret32();
}
uint32_t __fastcall M42BFA0(void* self, void*, void* pPtr) {
    lab::rec(0x0042BFA0, nullptr, off(pPtr, self), lab::get32(pPtr, 0));
    const uint32_t r = lab::ret32();
    lab::put32(pPtr, 0, ((r & 3) == 0) ? 0u : (lab::ret32() | 1u));
    logObj(self, 0x24);
    return lab::ret32();
}
uint32_t __fastcall M42B7D0(void* self, void*) {
    lab::rec(0x0042B7D0, nullptr);
    logObj(self, 0x24);
    return lab::ret32();
}
uint32_t __cdecl M4029D0(uint32_t p) {
    lab::rec(0x004029D0, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0041C780, 274, ZEngineDataBase_LoadGame) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0041C780;
    lab::CallMocks cm;
    cm.mock(0x0042B790, (void*)&M42B790);
    cm.mock(0x0042B800, (void*)&M42B800);
    cm.mock(0x0042B9B0, (void*)&M42B9B0);
    cm.mock(0x0042B9D0, (void*)&M42B9D0);
    cm.mock(0x0042BDE0, (void*)&M42BDE0);
    cm.mock(0x0042BFA0, (void*)&M42BFA0);
    cm.mock(0x0042B7D0, (void*)&M42B7D0);
    cm.mock(0x0041CD80, (void*)&lab::MockU32<0x0041CD80>::fn);
    cm.mock(0x0041CC70, (void*)&lab::MockU32<0x0041CC70, uint32_t>::fn);
    cm.mock(0x004029D0, (void*)&M4029D0);
    cm.sites({0x0041C7B1, 0x0041C7CF, 0x0041C7DC, 0x0041C7E7, 0x0041C7F5, 0x0041C812, 0x0041C82E, 0x0041C839, 0x0041C845, 0x0041C85B, 0x0041C872});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t self[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        const uint32_t slot = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, slot); }, [&] { return h2::impl::ZEngineDataBase_LoadGame(self, nullptr, slot); });
    }
}
