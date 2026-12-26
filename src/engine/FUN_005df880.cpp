// FUN_005df880 -- 0x005DF880 (hostinterface.cpp) -- script call method of the String opaque type (registered twice by
// OpaqueString_t::addMethodDefinitions 0x005E0740: the two compare operators): compares the strings (object->0x0C) of call arguments 0 and 1 with
// strcmp 0x00619070 and stores the result as an 8-byte value (dword value, byte 1) in result slot 0. An operator whose name starts with '!' stores
// strcmp's result (0 when equal, else a second strcmp's result); any other stores 1 when equal, else (second strcmp == 0).
// Arguments / results are arrays {T** data, idx, count} at p->4 / p->8; element k = (*data)[idx*8 + k*8]. An index past the count calls the
// engine's null handler [0x006A8C88] (read through the .rdata cell 0x006643D4) and then uses p ITSELF as the element (what the original does: EAX
// = [esp+0x14] after the call), or executes INT3 when the handler is 0 (the original then dereferences 0: not driven in the lab).
//
//   void* __stdcall FUN_005df880(OpaqueCallParameters_t* p);   // RET 4, ECX not read (no direct caller: method-table data only)
//
// EAX at return: the address of the result slot written (or p after the handler path). The handler is called through a naked thunk with EAX =
// the handler pointer, as the original's `call eax` (the handler takes no arguments; ECX / EDX at its entry are not reproduced).
// strcmp 0x00619070: __cdecl, 2 arguments (`add esp,8`), plain RET, reads no ECX.
// Trailing INT3 at 0x005DFA65 inside the size (486): the null-handler `je` jumps to it.
// Verified in the function lab (tests/lab/FUN_005df880.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
__declspec(naked) void __cdecl Uic880CallHandler(uint32_t /*h*/) {
    __asm {
        mov  eax, dword ptr [esp + 4]
        call eax
        ret
    }
}
// The null handler: [[0x006643D4]] called when non-zero, else INT3. Returns false on the INT3 path.
inline bool Uic880Handler() {
    const uint32_t cell = h2::g<uint32_t>(0x006643D4);       // .rdata: the address of the handler global (0x006A8C88)
    const uint32_t h = h2::g<uint32_t>(cell);
    if (h == 0) { __debugbreak(); return false; }
    Uic880CallHandler(h);
    return true;
}
inline uint8_t* Uic880Element(uint8_t* p, uint32_t k) {
    void* const arr = h2::rdp(p, 4);
    if (h2::rd<uint32_t>(arr, 8) > k) {
        const uint32_t idx = h2::rd<uint32_t>(arr, 4);
        return static_cast<uint8_t*>(h2::rdp(h2::rdp(arr, 0), 0)) + idx * 8 + k * 8;
    }
    return Uic880Handler() ? p : nullptr;                     // nullptr: the original dereferences EAX = 0 after the INT3
}
inline uint32_t Uic880Strcmp(void* a, void* b) {
    return h2::callCdecl<uint32_t>(0x00619070, h2::rdp(a, 0xC), h2::rdp(b, 0xC));
}
} // namespace

void* __fastcall FUN_005df880(void* /*ecx*/, void* /*edx*/, void* params) {
    uint8_t* const p = static_cast<uint8_t*>(params);
    void* const a = h2::rdp(Uic880Element(p, 0), 0);
    void* const b = h2::rdp(Uic880Element(p, 1), 0);
    const bool negate = *static_cast<const uint8_t*>(h2::rdp(p, 0)) == '!';
    uint32_t value;
    if (negate) {
        value = Uic880Strcmp(a, b) == 0 ? 0u : Uic880Strcmp(a, b);
    } else {
        value = Uic880Strcmp(a, b) == 0 ? 1u : (Uic880Strcmp(a, b) == 0 ? 1u : 0u);
    }
    void* const res = h2::rdp(p, 8);
    uint8_t* slot;
    if (h2::rd<uint32_t>(res, 8) > 0) {
        slot = static_cast<uint8_t*>(h2::rdp(h2::rdp(res, 0), 0)) + h2::rd<uint32_t>(res, 4) * 8;
    } else {
        slot = Uic880Handler() ? p : nullptr;
    }
    h2::wr<uint32_t>(slot, 0, value);
    h2::wr<uint8_t>(slot, 4, 1);
    return slot;
}

} // namespace h2::impl
