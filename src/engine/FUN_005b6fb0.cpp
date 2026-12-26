// FUN_005b6fb0 -- 0x005B6FB0 -- iozip.cpp: loads a whole file into memory: opens `path` with `mode`, measures it, allocates a buffer, reads it and stores (buffer, 0, size) into the object `this` at +4 / +8 / +0xC.
// Returns the address of that triple (this + 4).
//
//   uint32_t __thiscall FUN_005b6fb0(void* this, const char* path, const char* mode);   // RET 8
//
//   holder = 0x005B30F0(4)   // operator new(size in ECX): a 4-byte cell for the FILE*
//   *holder = f = fopen(path, mode)   (0x005A1C68, cdecl, 2 args)
//   if (f == 0) { free(holder); holder = 0 }      // free(p) = g ? g->vf3(p) : CRT free 0x005A0D12(p), g = [0x006A8C58] via the .rdata dword 0x006643CC (re-read at every use)
//   f = *holder                                    // the ORIGINAL dereferences a null holder here when fopen failed: an access violation (a latent bug, kept: the read is volatile)
//   if (f == 0) { handler ? handler() : INT3;  return this + 4 }                    // dead: *holder is only 0 when holder is 0 (the load above faults first); kept for the same bytes
//   fseek(f, 0, 2) 0x005A1BBC (cdecl, 3 args);  size = 0x005A681F(*holder) (cdecl, 1 arg: the file length);  fseek(*holder, 0, 0);
//   g->vf37(-1)   (+0x94, 1 arg; g dereferenced unchecked)
//   buf = g ? g->vf1(size) (+4, 1 arg) : _malloc(size & 0x1FFFFFFF) 0x005A0D7B;   [this+4] = buf;   g->vf37(0);   [this+8] = 0;   [this+0xC] = size;
//   n = fread([this+4], 1, size, *holder) 0x005A1AD4 (cdecl, 4 args);   if (n != [this+0xC]) { handler ? handler() : INT3 }          // the null-handler pattern: after the INT3 the code is live
//   fclose(*holder) 0x005A1A7E (cdecl, 1 arg);   free(holder);   return this + 4;
// EAX AT THE RET: `lea eax,[esi+4]` = this + 4 on every path (no call result reaches EAX).
// Convention: ECX = this (moved to ESI first), two stack arguments, RET 8; callers: FUN_005b5ad0 via a computed call (0x005B5B58) and the vtable at 0x0065F3F4: no direct caller. Slots: g vf1 / vf3 / vf37 pop 4 (inferred from the
// call sites, as in FUN_005b8420 / FUN_005b4e20: receiver class = the allocator object, slot 3 is also used by FUN_005b30f0's siblings).
// 0x005B30F0 is entered with ECX = 4 and no stack argument (register convention, as in its verified file). Filler: none. The handler is called from a thunk with EAX = its address (preloaded; the result is dropped).
// The trailing INT3 at 0x005B70EE (size includes it) is part of the dead f == 0 block with a null handler: not driven (the coverage tool still reports 120/120).
// Verified in the function lab (tests/lab/FUN_005b6fb0.cpp; the fopen-failure stretch is run on the original only: it faults by itself).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// call eax with EAX = the handler pointer.
__declspec(naked) uint32_t __stdcall F6fb0_CallHandler(uint32_t /*h*/) {
    __asm {
        mov  eax, dword ptr [esp + 4]
        call eax
        ret  4
    }
}
inline void F6fb0_Free(uint32_t p) {
    void* const g = h2::gp(0x006A8C58);
    if (g != nullptr) vcall<uint32_t>(g, 3, p);
    else callCdecl<uint32_t>(0x005A0D12, p);
}
inline void F6fb0_Handler() {
    const uint32_t h = h2::g<uint32_t>(0x006A8C88);
    if (h != 0u) F6fb0_CallHandler(h);
    else __debugbreak();
}
} // namespace

uint32_t __fastcall FUN_005b6fb0(void* self, void* /*edx*/, uint32_t path, uint32_t mode) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    uint8_t* holder = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(callThis<uint32_t>(0x005B30F0, reinterpret_cast<void*>(static_cast<uintptr_t>(4u)))));
    const uint32_t f0 = callCdecl<uint32_t>(0x005A1C68, path, mode);
    wr<uint32_t>(holder, 0, f0);
    if (f0 == 0u) {
        F6fb0_Free(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(holder)));
        holder = nullptr;
    }
    const uint32_t file = *reinterpret_cast<volatile uint32_t*>(holder);       // faults when fopen failed, as the original
    if (file == 0u) {
        const uint32_t h = h2::g<uint32_t>(0x006A8C88);
        if (h != 0u) F6fb0_CallHandler(h);
        else __debugbreak();
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s)) + 4u;
    }
    callCdecl<uint32_t>(0x005A1BBC, file, 0u, 2u);
    const uint32_t size = callCdecl<uint32_t>(0x005A681F, rd<uint32_t>(holder, 0));
    callCdecl<uint32_t>(0x005A1BBC, rd<uint32_t>(holder, 0), 0u, 0u);
    vcall<uint32_t>(h2::gp(0x006A8C58), 37, 0xFFFFFFFFu);
    uint32_t buf;
    {
        void* const g = h2::gp(0x006A8C58);
        if (g != nullptr) buf = vcall<uint32_t>(g, 1, size);
        else buf = callCdecl<uint32_t>(0x005A0D7B, size & 0x1FFFFFFFu);
    }
    wr<uint32_t>(s, 4, buf);
    vcall<uint32_t>(h2::gp(0x006A8C58), 37, 0u);
    wr<uint32_t>(s, 8, 0u);
    wr<uint32_t>(s, 0xC, size);
    const uint32_t n = callCdecl<uint32_t>(0x005A1AD4, rd<uint32_t>(s, 4), 1u, size, rd<uint32_t>(holder, 0));
    if (n != rd<uint32_t>(s, 0xC)) F6fb0_Handler();
    callCdecl<uint32_t>(0x005A1A7E, rd<uint32_t>(holder, 0));
    F6fb0_Free(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(holder)));
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s)) + 4u;
}

} // namespace h2::impl
