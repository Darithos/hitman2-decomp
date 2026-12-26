// FUN_0040f5b0 -- 0x0040F5B0 -- zgroup.cpp: finds (or loads and registers) the library named a1 in the module list of the object at [this+0xC] and returns its handle.
//   base = strrchr(a1, '\\') [0x005A0E90, cdecl] + 1  (a1 itself when there is no backslash: the original computes `a1 - 1 + 1`);
//   if ([this+0xC]) { o->vf18(&it); for (n = o->vf21(&it); n; n = [this+0xC]->vf21(&it))                       // +0x48 / +0x54, 1 arg = the address of the 12-byte stack iterator
//                         if (0x00619070([n], base) == 0) { ++[n+8]; return [n+4]; } }                          // cdecl compare (2 args), 0 = same name: a loaded module: bump its use count, return its handle
//   h = LoadLibraryA(a1) [KERNEL32 IAT dword 0x0063B040, stdcall, 1 arg];   len = strlen(base) + 1 (`repne scasb` + not);   buf = 0x004DFA10(len) [cdecl, 1 arg: allocator];   copy base (with its NUL) to buf;
//   e = [this+0xC]->vf1(buf) [+4, 1 arg: appends a record, returns the record + 4];   e -= 4;  [e+4] = h; [e+8] = 1; [e+0xC] = 0; [e+0x10] = 0;   return h
//
//   uint32_t __thiscall FUN_0040f5b0(void* this, const char* a1);   // RET 4
//   EAX: [n+4] on the found path, h (the handle) on the load path: always full writes. The original stores the handle over its own argument slot ([esp+0x20] = a1's slot): callee-pop convention, fine.
//   pad 0x0040F63E(2 bytes `mov edi,edi`, skipped: the C++ copy loop starts at the loop head). receiver unknown slots 18 / 21 / 1 (the module-list class is not identified).
//   The two loop-less helpers (strlen / copy) are written as plain loops with the same results and memory effects (the destination is the allocator's buffer of strlen + 1 bytes).
//   No EDX use after any call before it is rewritten; the IAT call goes through the dword read with h2::g (the lab patches the IAT dword and restores it).
// Verified in the function lab (tests/lab/FUN_0040f5b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040f5b0(void* self, void* /*edx*/, const char* a1) {
    uint32_t last = h2::callCdecl<uint32_t>(0x005A0E90, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a1)), 0x5Cu);
    if (last == 0) last = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a1)) - 1u;
    const uint32_t base = last + 1u;
    void* const list = h2::rdp(self, 0x0C);
    if (list != nullptr) {
        uint32_t it[3];
        const uint32_t itp = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(it));
        h2::vcall<uint32_t>(list, 18, itp);
        uint32_t n = h2::vcall<uint32_t>(h2::rdp(self, 0x0C), 21, itp);
        while (n != 0) {
            const uint32_t name = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(n)), 0);
            if (h2::callCdecl<uint32_t>(0x00619070, name, base) == 0) {
                void* const node = reinterpret_cast<void*>(static_cast<uintptr_t>(n));
                h2::wr<uint32_t>(node, 8, h2::rd<uint32_t>(node, 8) + 1);
                return h2::rd<uint32_t>(node, 4);
            }
            n = h2::vcall<uint32_t>(h2::rdp(self, 0x0C), 21, itp);
        }
    }
    const uint32_t handle = reinterpret_cast<uint32_t(__stdcall*)(const char*)>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B040)))(a1);
    const char* const src = reinterpret_cast<const char*>(static_cast<uintptr_t>(base));
    uint32_t len = 0;
    while (src[len] != 0) ++len;
    ++len;
    const uint32_t buf = h2::callCdecl<uint32_t>(0x004DFA10, len);
    char* const dst = reinterpret_cast<char*>(static_cast<uintptr_t>(buf));
    uint32_t i = 0;
    char ch;
    do {
        ch = src[i];
        dst[i] = ch;
        ++i;
    } while (ch != 0);
    const uint32_t rec = h2::vcall<uint32_t>(h2::rdp(self, 0x0C), 1, buf) - 4u;
    void* const e = reinterpret_cast<void*>(static_cast<uintptr_t>(rec));
    h2::wr<uint32_t>(e, 4, handle);
    h2::wr<uint32_t>(e, 8, 1u);
    h2::wr<uint32_t>(e, 0xC, 0u);
    h2::wr<uint32_t>(e, 0x10, 0u);
    return handle;
}

} // namespace h2::impl
