// Differential test: FUN_0040f0a0 (0x0040F0A0), __stdcall(name), RET 4, three IAT calls (KERNEL32 CreateFileA 0x0063B1A0, GetLastError 0x0063B190, FormatMessageA 0x0063B058).
//   LIMIT: the lab maps the exe with UNRESOLVED imports, so the real APIs never run (no file is ever opened). The test patches the three IAT dwords with __stdcall mocks that log every argument (the buffer pointer itself is
//   not logged: it is a stack address; its size argument is) and restores the slots afterwards. CreateFileA returns -1 half of the time (the error path) or a random handle; GetLastError returns a random value; FormatMessageA
//   fills the WHOLE 0x100-byte buffer it is given with scripted dwords (a smaller local array in the reimplementation would corrupt its frame / fail). EAX = the handle or 0, compared in full.
#include "lab.h"
#include "../../src/engine/FUN_0040f0a0.cpp"

namespace {
uint32_t __stdcall MCreate(const char* name, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f) {
    lab::rec(0x0063B1A0u, nullptr, name, a, b, c, d, e, f);
    const uint32_t r = lab::ret32();
    return (r & 1u) ? 0xFFFFFFFFu : lab::ret32();
}
uint32_t __stdcall MGetLast() {
    lab::rec(0x0063B190u, nullptr);
    return lab::ret32();
}
uint32_t __stdcall MFormat(uint32_t a, uint32_t b, uint32_t err, uint32_t d, void* buf, uint32_t size, uint32_t g) {
    lab::rec(0x0063B058u, nullptr, a, b, err, d, size, g);
    uint32_t* p = static_cast<uint32_t*>(buf);
    for (uint32_t i = 0; i < 0x40; ++i) p[i] = lab::ret32();                 // the whole 0x100 bytes
    return lab::ret32();
}
struct IatPatch {
    uintptr_t slot; uint32_t old;
    IatPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~IatPatch() { memcpy((void*)slot, &old, 4); }
};
} // namespace

LAB_TEST(0x0040F0A0, 85, FUN_0040f0a0) {
    typedef uint32_t(__stdcall * Fn)(const char*);
    const Fn original = (Fn)0x0040F0A0;
    IatPatch p1(0x0063B1A0, (void*)&MCreate);
    IatPatch p2(0x0063B190, (void*)&MGetLast);
    IatPatch p3(0x0063B058, (void*)&MFormat);
    alignas(16) uint8_t nameBlk[0x20];
    lab::Scene sc;
    sc.add(nameBlk, sizeof nameBlk);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, nameBlk, sizeof nameBlk);
        const char* const name = reinterpret_cast<const char*>(nameBlk + c.rng.below(8));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(name); }, [&] { return h2::impl::FUN_0040f0a0(nullptr, nullptr, name); });
    }
}
