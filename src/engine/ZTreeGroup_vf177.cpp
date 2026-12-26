// ZTreeGroup vtable slot 177 -- 0x00456080 -- ask the object at g_pSysInterface->0x18A0->0x1C (vf12) to fill a 0x48-byte result block for the entry `rec`, then copy it into rec and convert one pointer to a reference.
//
//   uint32_t __thiscall ZTreeGroup_vf177(ZTreeGroup* this, void* rec, uint32_t a2, uint32_t a3, uint32_t a4 /*unused*/, uint32_t a5, uint32_t a6);   // RET 0x18; EAX see below
//
// flags = this->0x8->0x3C;  if ((flags >> 10) & 1) return (uint32_t)this->0x8 & 0xFFFFFF00;     // `xor al,al`; EAX = the pointer [this+8]
// buf[0x48] (stack): buf[0x00] = rec->0x34;  buf[0x3C] = 0;
// sys = [0x006A8C64];  v = sys->0x18A0->0x1C;                                                      // pointers read unchecked
// e = v.vf12(buf, a2, rec, rec + 0xC, (uint8_t)rec->0x6C, a3, a5, a6);                             // vtable +0x30, 8 stack args (RET 0x20); EAX_in = &buf
// if (!(e & 0xFF)) return e;                                                                       // nothing writes EAX after the test: the full vf12 result
// ref = 0x00424300([sys]->0x98 /*ECX*/, buf[0x10]);                                                // GeomPtrToRef, __thiscall, 1 stack arg; the global is read again
// rec->0x44 = ref;  rec->0x34 = buf[0x00];  rec->0x3C = buf[0x40];  rec->0x40 = buf[0x44];  rec->0x38 = buf[0x3C];  rec->0x30 = buf[0x0C];  rec->0x28 = buf[0x04];
// rec->0x2C = buf[0x08];  rec->0x50 = buf[0x1C];  rec->0x48 = buf[0x14];  rec->0x4C = buf[0x18];  rec->0x5C = buf[0x28];  rec->0x54 = buf[0x20];  rec->0x58 = buf[0x24];
// rec->0x68 = buf[0x34];  rec->0x60 = buf[0x2C];  rec->0x64 = buf[0x30];
// return (buf[0x34] & 0xFFFFFF00) | 1;                                                             // `mov al,1` after `mov eax,[esp+0x38]`
// a4 (the 4th stack argument) is never read. R2: the frame of the original is `sub esp,0x48` and the callee gets the pointer to its start: buf is 0x48 bytes.
// Callee-EAX: vf12 goes through a preload thunk (CallV8) with ECX = the object, EAX = &buf (`lea eax,[esp+0x20]` is the last EAX write before the call; the callee may return without writing
// EAX, then the original returns the stack address of its buffer in bits 8..31; the lab normalises the two different stack addresses), EDX = the vtable pointer.
// 0x00424300 = `mov ecx,[ecx+4]; jmp 0x00428370`: full EAX on every path (its result is stored, not returned).
// Global read: 0x006A8C64 (pointer, read twice). Verified in the function lab (tests/lab/ZTreeGroup_vf177.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = this, eax = eaxIn, edx = edxIn, eight stack arguments (callee pops 0x20): C++ order a1..a8 = top of stack first
__declspec(naked) uint32_t __stdcall Vf177_CallV8(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4,
                                                   uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8) {
    __asm {
        push dword ptr [esp + 48]       // a8   (every push moves ESP by 4, so the next argument is at the same displacement)
        push dword ptr [esp + 48]       // a7
        push dword ptr [esp + 48]       // a6
        push dword ptr [esp + 48]       // a5
        push dword ptr [esp + 48]       // a4
        push dword ptr [esp + 48]       // a3
        push dword ptr [esp + 48]       // a2
        push dword ptr [esp + 48]       // a1
        mov  ecx, [esp + 40]            // ecxv
        mov  eax, [esp + 44]            // eaxIn
        mov  edx, [esp + 48]            // edxIn
        call dword ptr [esp + 36]       // fn
        ret  48
    }
}
inline uint32_t Vf177_Bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZTreeGroup_vf177(void* self, void* /*edx*/, void* rec, uint32_t a2, uint32_t a3, uint32_t /*a4*/, uint32_t a5, uint32_t a6) {
    void* const owner = h2::rdp(self, 0x8);                                                 // mov eax,[ecx+8]
    const uint32_t flags = h2::rd<uint32_t>(owner, 0x3C);
    if (((flags >> 10) & 1u) != 0) return Vf177_Bits(owner) & 0xFFFFFF00u;
    alignas(4) uint8_t buf[0x48];
    h2::wr<uint32_t>(buf, 0x00, h2::rd<uint32_t>(rec, 0x34));
    void* const sys = h2::gp(0x006A8C64);                                                   // mov eax,[0x6a8c64]
    h2::wr<uint32_t>(buf, 0x3C, 0u);
    void* const holder = h2::rdp(sys, 0x18A0);
    void* const v = h2::rdp(holder, 0x1C);
    const uint32_t vt = h2::rd<uint32_t>(v, 0);                                             // mov edx,[ecx]
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x30);
    const uint32_t byteField = h2::rd<uint8_t>(rec, 0x6C);                                  // xor eax,eax; mov al,[esi+0x6c]
    const uint32_t e = Vf177_CallV8(fn, Vf177_Bits(v), Vf177_Bits(buf), vt, Vf177_Bits(buf), a2, Vf177_Bits(rec), Vf177_Bits(rec) + 0xC, byteField, a3, a5, a6);
    if ((e & 0xFFu) == 0) return e;
    const uint32_t geom = h2::rd<uint32_t>(buf, 0x10);
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);                                    // mov edx,[0x6a8c64]: read again
    const uint32_t ref = h2::callThis<uint32_t>(0x00424300, eng, geom);
    h2::wr<uint32_t>(rec, 0x44, ref);
    h2::wr<uint32_t>(rec, 0x34, h2::rd<uint32_t>(buf, 0x00));
    h2::wr<uint32_t>(rec, 0x3C, h2::rd<uint32_t>(buf, 0x40));
    h2::wr<uint32_t>(rec, 0x40, h2::rd<uint32_t>(buf, 0x44));
    h2::wr<uint32_t>(rec, 0x38, h2::rd<uint32_t>(buf, 0x3C));
    h2::wr<uint32_t>(rec, 0x30, h2::rd<uint32_t>(buf, 0x0C));
    h2::wr<uint32_t>(rec, 0x28, h2::rd<uint32_t>(buf, 0x04));
    h2::wr<uint32_t>(rec, 0x2C, h2::rd<uint32_t>(buf, 0x08));
    h2::wr<uint32_t>(rec, 0x50, h2::rd<uint32_t>(buf, 0x1C));
    h2::wr<uint32_t>(rec, 0x48, h2::rd<uint32_t>(buf, 0x14));
    h2::wr<uint32_t>(rec, 0x4C, h2::rd<uint32_t>(buf, 0x18));
    h2::wr<uint32_t>(rec, 0x5C, h2::rd<uint32_t>(buf, 0x28));
    h2::wr<uint32_t>(rec, 0x54, h2::rd<uint32_t>(buf, 0x20));
    h2::wr<uint32_t>(rec, 0x58, h2::rd<uint32_t>(buf, 0x24));
    const uint32_t last = h2::rd<uint32_t>(buf, 0x34);
    h2::wr<uint32_t>(rec, 0x68, last);
    h2::wr<uint32_t>(rec, 0x60, h2::rd<uint32_t>(buf, 0x2C));
    h2::wr<uint32_t>(rec, 0x64, h2::rd<uint32_t>(buf, 0x30));
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
