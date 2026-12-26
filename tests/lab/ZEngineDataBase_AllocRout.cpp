// Differential test: ZEngineDataBase_AllocRout (0x00422810) against the original code. Lab v2: the direct call 0x00422C00 (GetClassInfo: __stdcall, two stack
// args, it reads a global list and not ECX) is mocked; the object factory is a function pointer stored in the class info at +0x47 (a __thiscall mock whose
// ECX is the class info's dword at +0x18); the routine objects have a vtable mock for slot 25. EAX is the routine object (or 0).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZEngineDataBase_AllocRout.cpp"

namespace {
uint8_t (*g_obj)[0x20] = nullptr;
uint32_t g_getCi = 0;
uint32_t __stdcall AllocRout_GetClassInfoMock(const char* name, uint32_t one) {
    lab::rec(0x00422C00, nullptr, name, one);
    return g_getCi;
}
void* __fastcall AllocRout_CreateMock(void* self, void*) {            // the factory: __thiscall, no stack args
    lab::rec(0x47, self);
    return g_obj[lab::ret32() % 2];
}
}

LAB_TEST(0x00422810, 107, ZEngineDataBase_AllocRout) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*, uint32_t, void*);   // RET 0xC; EAX = the routine object, or 0
    const Fn original = (Fn)0x00422810;
    lab::CallMocks cm;
    cm.mock(0x00422C00, (void*)&AllocRout_GetClassInfoMock);
    cm.sites({0x00422820});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(25, (void*)&lab::MockU32<25, void*, uint32_t>::fn);          // the registration call (ci, -1): its result must NOT reach EAX
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t name[0x20];
    alignas(16) uint8_t ci[2][0x60];
    alignas(16) uint8_t obj[2][0x20];
    g_obj = obj;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(name, sizeof name);
    sc.add(ci, sizeof ci);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, name, sizeof name);
        lab::fill(c.rng, ci, sizeof ci);
        lab::fill(c.rng, obj, sizeof obj);
        for (auto& o : obj) lab::putp(o, 0, vt.slot);
        for (auto& k : ci) {
            const uint32_t flags = (c.rng.u32() & ~0x800u) | (c.rng.coin() ? 0x800u : 0u);   // only bit 11 (bit 3 of the second byte) decides
            lab::put32(k, 0x2B, (c.rng.below(8) == 0) ? (c.rng.coin() ? 0x00000800u : 0xFFFFF7FFu) : flags);
            const unsigned cache = c.rng.below(3);
            lab::put32(k, 0x3F, cache == 0 ? 0u : (uint32_t)(uintptr_t)obj[cache - 1]);       // the cached shared object
            if (c.rng.below(6) == 0) lab::put32(k, 0x43, 0xFFFFFFFFu);                         // the use count wraps
            lab::put32(k, 0x47, (uint32_t)(uintptr_t)&AllocRout_CreateMock);                   // factory function pointer (unaligned field)
        }
        void* const arg3 = (i & 1) ? nullptr : ci[c.rng.below(2)];                              // class info given by the caller, or looked up by name
        g_getCi = (c.rng.below(4) == 0) ? 0u : (uint32_t)(uintptr_t)ci[c.rng.below(2)];
        const uint32_t geom = c.rng.u32();                                                      // the unused middle argument
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, (const char*)name, geom, arg3); },
                  [&] { return h2::impl::ZEngineDataBase_AllocRout(self, nullptr, (const char*)name, reinterpret_cast<void*>(static_cast<uintptr_t>(geom)), arg3); });
    }
}
