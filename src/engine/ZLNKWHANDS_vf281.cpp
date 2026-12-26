// ZLNKWHANDS vtable slot 281 -- 0x00482E70 -- set hands state 1 or 2 (through vf271) for the engine reference `a`, unless vf239(-1) already says it is set.
//
//   uint32_t __thiscall ZLNKWHANDS_vf281(ZLNKWHANDS* this, uint32_t a);          // RET 4; EAX = see below
//
// r = this.vf239(-1);                                                            // vtable +0x3BC, 1 stack arg; target 0x004709E0 (ZIKLNKOBJ_vf239) writes only AL
// if ((r & 0xFF) != 0) return r;                                                 // EAX = the vf239 result IN FULL (bits 8..31 are what the callee left there)
// t = this.vf313();                                                              // vtable +0x4E4, no stack args, only tested
// vt = *(uint32_t*)this;                                                         // `mov edi,[esi]`: the vtable pointer is read AFTER the vf313 call and used for the vf271 call below
// h = 0x00424310([0x006A8C64]->0x98 /*ECX*/, a);                                 // GeomPtrToRef, __thiscall, 1 stack arg
// return vt[271](this, t != 0 ? 2 : 1, h);                                       // vtable +0x43C, 2 stack args; EAX = its result
// EAX AT THE vf239 CALL: `mov eax,[esi]` right before the push, so EAX = the vtable pointer of this. 0x004709E0 can return after `xor al,al` / `mov al,1` / `setnz al` without writing the upper 24 bits
// (the early `jz` exits), so the call goes through a naked thunk that preloads ECX and EAX like the original; the lab mock is a naked pass-through that returns its entry EAX unchanged / with AL replaced.
// The vf271 result (two targets, neither leaky) and the 0x424310 result (passed on) are plain.
// Global read: 0x006A8C64 (pointer, read once on the second path; the engine object at +0x98 is only passed on). Verified in tests/lab/ZLNKWHANDS_vf281.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument that may return without writing all of EAX
__declspec(naked) uint32_t __stdcall ZLNKWHANDS_vf281_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
inline uint32_t bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
// slot `slot` of the vtable whose pointer is `vt`
inline uintptr_t vtSlot(uint32_t vt, unsigned slot) { return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), slot * 4u)); }
} // namespace

uint32_t __fastcall ZLNKWHANDS_vf281(void* self, void* /*edx*/, uint32_t a) {
    const uint32_t vt0 = h2::rd<uint32_t>(self, 0);                                 // mov eax,[esi]
    const uint32_t r = ZLNKWHANDS_vf281_CallEax1(vtSlot(vt0, 239), bits(self), vt0, 0xFFFFFFFFu);
    if ((r & 0xFFu) != 0u) return r;
    const uint32_t t = h2::vcall<uint32_t>(self, 313);
    const uint32_t vt = h2::rd<uint32_t>(self, 0);                                  // mov edi,[esi]
    const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t h = h2::callThis<uint32_t>(0x00424310, eng, a);
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    return reinterpret_cast<Fn>(vtSlot(vt, 271))(self, t != 0u ? 2u : 1u, h);
}

} // namespace h2::impl
