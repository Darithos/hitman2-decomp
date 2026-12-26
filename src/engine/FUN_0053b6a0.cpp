// FUN_0053b6a0 -- 0x0053B6A0 -- guimain.cpp: walks list A (geometry references) for the first geometry whose template name (vf177()->[+4], "<NONAME>" 0x00684A94 when null)
// matches `key` through 0x005B22E0; if found and that template's vf193() is true, takes the name of its vf200(0) ([+4], "<NONAME>" when null) and calls vf12() on every geometry
// of list B whose template name is EQUAL to it (inline strcmp); returns the geometry found in A (0 when none matched).
//
//   uint32_t __stdcall FUN_0053b6a0(List* a, List* b, const char* key);   // RET 12, ECX / EDX not read (written as __fastcall with unread ECX / EDX placeholders; caller 0x0053B637)
//
//   lists: vf18(&it) (slot 0x48/4 = 18, begin, 1 arg), vf20(&it) (slot 0x50/4 = 20, next, 1 arg: returns the next reference, it[0] = 0 at the end); the two iterators are the
//   original's 0x18-byte frame (it1 = frame+0, it2 = frame+0xC). The loops end only through vf20 writing it[0] (rule (z): the lab mocks do that from a per-list counter).
//   0x00424330 (GeomRefToPtr: __thiscall on [[g_pSysInterface]+0x98], RET 4; g_pSysInterface re-read before each call)
//   0x005B22E0(name, key): register convention (ECX = name, EDX = key, plain RET, no stack args): called as a __fastcall function pointer (ECX / EDX set by the call itself).
//   geometry.vf177() (slot 0x2C4/4 = 177, no args) -> template ; template.vf193() (slot 0x304/4 = 193, no args, only AL tested) ; template.vf200(0) (slot 0x320/4 = 200, 1 arg)
//   geometry.vf12() (slot 0x30/4 = 12, no args, result unused).
//   Receivers are loaded pointers (receiver unknown slot 177 / 193 / 200 / 12 / 18 / 20); each call pops what the original pushes for it (0 / 0 / 1 / 0 / 1 / 1): the original
//   reads its frame ESP-relative after every one of these calls, so it relies on exactly those pops.
// EAX: 0 (a null, list A exhausted) or the geometry found in A (the original keeps it in its own first argument slot: writes own arg slot, RET 12 = callee-pop).
// pad 0053B78B(1 byte, executed) / 0053B78C(4 bytes, executed) / 0053B7BC(4 bytes, executed) are not reproduced.
// Verified in the function lab (tests/lab/FUN_0053b6a0.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
typedef uint32_t(__fastcall* F53B6A0_Match)(const char*, const char*);
const char* F53B6A0_Name(void* rec) {
    const char* n = (const char*)h2::rdp(rec, 4);
    return n != nullptr ? n : (const char*)0x00684A94;     // "<NONAME>" in .rdata
}
} // namespace

uint32_t __fastcall FUN_0053b6a0(void* /*ecx*/, void* /*edx*/, void* a, void* b, const char* key) {
    uint32_t it1[3];
    uint32_t it2[3];
    if (a == nullptr) return 0u;
    h2::vcall<uint32_t>(a, 18, it1);
    uint32_t ref = h2::vcall<uint32_t>(a, 20, it1);
    while (it1[0] != 0) {
        void* const g = (void*)(uintptr_t)h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), ref);
        void* const s = h2::vcall<void*>(g, 177);
        const F53B6A0_Match match = (F53B6A0_Match)h2::resolveCall(0x005B22E0);
        if (match(F53B6A0_Name(s), key) != 0) {
            if ((h2::vcall<uint32_t>(s, 193) & 0xFFu) == 0) return (uint32_t)(uintptr_t)g;
            const char* const want = F53B6A0_Name(h2::vcall<void*>(s, 200, 0u));
            if (b == nullptr) return (uint32_t)(uintptr_t)g;
            h2::vcall<uint32_t>(b, 18, it2);
            uint32_t r2 = h2::vcall<uint32_t>(b, 20, it2);
            while (it2[0] != 0) {
                void* const g2 = (void*)(uintptr_t)h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), r2);
                const uint8_t* n = (const uint8_t*)F53B6A0_Name(h2::vcall<void*>(g2, 177));
                const uint8_t* w = (const uint8_t*)want;
                bool equal;
                for (;;) {
                    if (*n != *w) { equal = false; break; }
                    if (*n == 0) { equal = true; break; }
                    ++n; ++w;
                }
                if (equal) h2::vcall<uint32_t>(g2, 12);
                r2 = h2::vcall<uint32_t>(b, 20, it2);
            }
            return (uint32_t)(uintptr_t)g;
        }
        ref = h2::vcall<uint32_t>(a, 20, it1);
    }
    return 0u;
}

} // namespace h2::impl
