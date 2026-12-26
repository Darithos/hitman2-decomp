// Differential test: ZEngineDataBase_PushScene (0x0041CC70) against the original code.
//   Mocked: the allocator slot 27 of the sub-object at this+0x18 (MockPtr: returns the record block inside a test arena, one stack argument), and the direct __cdecl strchr 0x005A0ED0
//   (call sites 0x0041CCBD and 0x0041CCD6): a scripted result, null 1/4 of the time, else a pointer into the string it was given (written with '\\' by the caller), so the replace loop runs
//   0, 1 and many times. Cases: null name, empty name, short/long names with '/', names that END right before the record, START exactly after the zeroed 0x115C bytes (guards the 0x457
//   dword count), and names that lie INSIDE the record (zeroed by the rep stosd before the copy: guards the order), record at unaligned arena offsets. Names at the record base (+0/+1)
//   would copy forever in the original too and are not driven. The post-state compares the whole arena and the `this` block (+0xBA9).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZEngineDataBase_PushScene.cpp"

namespace {
void* __cdecl MStrchr(const char* s, int ch) {
    lab::rec(0x005A0ED0u, nullptr, (uint32_t)(uintptr_t)s, (uint32_t)ch);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return nullptr;
    uint32_t len = 0;
    while (len < 0x800 && s[len] != 0) ++len;
    return (void*)(s + ((r >> 2) % (len + 1)));
}
} // namespace

LAB_TEST(0x0041CC70, 137, ZEngineDataBase_PushScene) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);
    const Fn original = (Fn)0x0041CC70;
    lab::MockVT vt;
    vt.set(27, (void*)&lab::MockPtr<27, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x005A0ED0, (void*)&MStrchr);
    cm.sites({0x0041CCBD, 0x0041CCD6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xC00];
    alignas(16) uint8_t arena[0x2800];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arena, sizeof arena);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arena, sizeof arena);
        memset(arena + 0x27F0, 0, 0x10);
        lab::putp(self, 0x18, vt.slot);
        const uint32_t blockOff = 0x500 + c.rng.below(0x200);
        uint8_t* const rec = arena + blockOff;
        lab::g_retPtrs.assign(1, rec);
        uint32_t len = c.rng.below(4) == 0 ? c.rng.below(0x3FF) + 1 : c.rng.below(0x30) + 1;
        uint32_t nameOff = 0x1C00;
        uint32_t mode = c.rng.below(10);
        switch (mode) {
            case 0: break;                                              // null name (below)
            case 1: break;                                              // empty name (below)
            case 2: nameOff = blockOff + 0x115C; if (len > 0x200) len = 0x40; break;                 // right after the zeroed region
            case 3: nameOff = blockOff - len - 1; if (nameOff < 0x20) { len = 8; nameOff = blockOff - 9; } break;   // ends right before the record
            case 4: nameOff = blockOff + 2 + c.rng.below(0x1150); len = c.rng.below(0x20) + 1; break;   // inside the zeroed region
            case 5: nameOff = blockOff + 0x115C - 1 - c.rng.below(3); len = c.rng.below(0x10) + 1; break; // straddling the end of the region
            default: break;
        }
        uint8_t* const name = arena + nameOff;
        for (uint32_t k = 0; k < len; ++k) {
            const uint32_t r = c.rng.u32();
            name[k] = (r & 7) == 0 ? (uint8_t)'/' : (uint8_t)(1 + (r >> 8) % 255);
        }
        name[len] = 0;
        if (mode == 1) name[0] = 0;
        const char* const arg = mode == 0 ? nullptr : (const char*)name;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZEngineDataBase_PushScene(self, nullptr, arg); });
    }
}
