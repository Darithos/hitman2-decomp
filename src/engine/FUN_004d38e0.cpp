// FUN_004d38e0 -- 0x004D38E0 (elevator.cpp) -- reader ("Load") of a name string: reads a C string from the stream, keeps a private copy at this+0x72, registers a ZMsg and calls virtual slot 48 of the owner.
//
//   uint32_t __thiscall FUN_004d38e0(void* this, uint32_t /*a1*/, void* stream);   // RET 8 (the FIRST stack argument is never read, the second is the stream); EAX = the slot-48 call's EAX (see below)
//
//   src = 0x005C1630(stream);                               // __thiscall on the stream, no stack argument, plain RET: returns the char* (all of EAX: `mov eax,ebx`-style; used as a pointer)
//   n = strlen(src) + 1;                                    // `or ecx,-1 ; xor eax,eax ; repne scasb ; not ecx`
//   dst = cdecl 0x004DFA10(n);                              // allocator: plain RET, ONE stack argument (`add esp,4` after), no ECX
//   copy src..NUL (inclusive) to dst, byte by byte (`mov cl,[esi] ; inc esi ; mov [eax],cl ; inc eax ; test cl,cl ; jnz`);   this[0x72] = dst;
//   r = 0x004206E0([[g_pSysInterface]+0x98], [0x0068B60C], 0, 0x0068B6AC, 0x2B7);   // RegisterZMsg: __thiscall, RET 0x10; the global dword is read BEFORE the sys pointer; SEH function: plain call exact
//   this[0x76] = (uint16_t)r;   o = [this+0x6E];   return o.vf48(1);                  // slot 48 (+0xC0), one argument, plain `call [edx+0xc0]`: its result is the EAX at the ret
// Vtable: none stored here; receiver o = [this+0x6E] unknown ("receiver unknown slot 48").
// EAX (callee-EAX rule): the slot-48 call goes through a naked thunk (VEax1) entering with EAX = r (the 0x004206E0 result, nothing writes EAX between: `mov ecx,[ebx+0x6e] ; mov [ebx+0x76],ax ; mov edx,[ecx] ; push 1`).
// String instructions: `repne scasb` = an explicit forward strlen loop; the byte copy loop is the original's own loop. Globals: g_pSysInterface 0x006A8C64 (pointer, read once), 0x0068B60C (dword, read once).
// Address-of: 0x0068B6AC (passed to 0x004206E0). Verified in tests/lab/FUN_004d38e0.cpp.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, obj ; mov edx, [ecx] ; mov eax, eaxIn ; push arg ; call [edx + slotOff]   -- a virtual call with one stack argument (RET 4) that enters with the original's EAX.
__declspec(naked) uint32_t __stdcall FUN_004d38e0_VEax1(uint32_t /*obj*/, uint32_t /*slotOff*/, uint32_t /*arg*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        add  edx, [esp + 8]
        mov  eax, [esp + 16]
        push dword ptr [esp + 12]
        call dword ptr [edx]
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_004d38e0(void* self, void* /*edx*/, uint32_t /*a1*/, void* stream) {
    const uint8_t* const src = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x005C1630, stream)));
    uint32_t n = 1u;                                                // strlen + 1
    for (const uint8_t* p = src; *p != 0u; ++p) ++n;
    uint8_t* const dst = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(h2::callCdecl<uint32_t>(0x004DFA10, n)));
    {
        const uint8_t* s = src;
        uint8_t* d = dst;
        uint8_t ch;
        do {
            ch = *s++;
            *d++ = ch;
        } while (ch != 0u);
    }
    h2::wr<uint32_t>(self, 0x72, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(dst)));
    const uint32_t g = h2::g<uint32_t>(0x0068B60C);
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x004206E0, eng, g, 0u, reinterpret_cast<uint32_t>(h2::gaddr(0x0068B6AC)), 0x2B7u);
    const uint32_t owner = h2::rd<uint32_t>(self, 0x6E);
    h2::wr<uint16_t>(self, 0x76, static_cast<uint16_t>(r));
    return FUN_004d38e0_VEax1(owner, 0xC0, 1u, r);
}

} // namespace h2::impl
