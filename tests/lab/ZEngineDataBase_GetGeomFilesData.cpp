// Differential test: ZEngineDataBase_GetGeomFilesData (0x0041E140) against the original code. Global fixture: 0x006A8C60 (g_pSysFile) holds a POINTER to a mock object A with its own vtable; per case it is
// 50% flipped to a second object B (with a differently-numbered vtable) by the c_str mock, so a reimplementation that reads the global once (or takes the vtable from the second read) is caught.
// Direct calls mocked (callmock.h):
//  * 0x0041D0F0 (CalcCacheFileName, thiscall, (out string, ext)): writes the WHOLE 0x80-byte string local with scripted dwords (R2), logs `this` and the ext pointer (the .data address 0x00684570);
//  * 0x005B3060 (ZString::c_str): logs a HASH OF THE STRING BYTES (not the stack address), returns the first dword like the real one;
//  * 0x005B28D0 (~ZString): logs the hash, returns a scripted value (its result is the EAX of the Data variants);
//  * 0x00422CF0 (SetAllocSequencePercent, thiscall RET 0xC, float result in ST0): args logged (status 2, nullptr, the bits 0x3F800000);
//  * the virtual slot of g_pSysFile: scripted result, args logged (this = A or B).
// The MSVC 6 exception frame of the original is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZEngineDataBase_GetGeomFilesData.cpp"

namespace {
bool onStack(const void* p) {
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    return p >= t->StackLimit && p < t->StackBase;
}
// log a pointer: a stack address is replaced by a marker and a hash of the object's bytes (the frames of the original and of ours differ)
void logObj(const void* p, size_t n = 0x80) {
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

bool g_flip = false;
void* g_alt = nullptr;

uint32_t __fastcall M41D0F0(void* self, void*, uint32_t out, uint32_t ext) {
    lab::rec(0x0041D0F0, self, ext);
    fillObj(reinterpret_cast<void*>(static_cast<uintptr_t>(out)), 0x80);
    return lab::ret32();
}
uint32_t __fastcall M5B3060(void* self, void*) {
    lab::rec(0x005B3060, nullptr);
    logObj(self);
    if (g_flip) h2::gset<uint32_t>(0x006A8C60, lab::u32Of(g_alt));       // the real c_str cannot do this; it makes a second read of the global observable
    return lab::get32(self, 0);
}
uint32_t __fastcall M5B28D0(void* self, void*) {
    lab::rec(0x005B28D0, nullptr);
    logObj(self);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0041E140, 167, ZEngineDataBase_GetGeomFilesData) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x0041E140;
    lab::CallMocks cm;
    cm.mock(0x0041D0F0, (void*)&M41D0F0);
    cm.mock(0x005B3060, (void*)&M5B3060);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.mock(0x00422CF0, (void*)&lab::MockF32<0x00422CF0, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0041E169, 0x0041E199, 0x0041E1B3, 0x0041E1C9});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT vtA, vtB;
    vtA.set(23, (void*)&lab::MockU32<23, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);          // g_pSysFile slot 23 (+0x5C): (name, data, size, 0, 0)
    vtB.set(23, (void*)&lab::MockU32<24, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);          // the alternate object logs its slot as 24: tells which vtable was used
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objB[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sc.globalPtr(0x006A8C60, objA, 0);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::putp(objA, 0, vtA.slot);
        lab::putp(objB, 0, vtB.slot);
        sc.globalPtr(0x006A8C60, objA, 0);
        g_flip = (c.rng.u32() & 1) != 0;
        g_alt = objB;
        void* const data = (void*)(uintptr_t)c.rng.u32();
        const uint32_t size = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, data, size); }, [&] { return h2::impl::ZEngineDataBase_GetGeomFilesData(self, nullptr, data, size); });
    }
}
