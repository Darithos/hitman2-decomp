// FUN_0057a880 -- 0x0057A880 -- dialog_if.cpp (module guess): a script-interface callback (registered by pointer: `push 0x0057A880 ; mov ecx,edi ; call 0x0057A520`
// at 0x0057A5B6, no direct caller): fetch the current element of the argument's array and store its first dword at this+0x79.
//
//   uint32_t __thiscall FUN_0057a880(void* this, Args* args);     // RET 4; ECX read (`mov esi,ecx`) before it is written
//
//   q = args->4;
//   if (q->8 != 0) { e = &(*(q->0))[q->4 * 8];  this->0x79 = e->0;  return e; }                 // EAX = the element address
//   h = [0x006A8C88] (null handler);  if (!h) INT3;  h();  v = args->0;  this->0x79 = v;  return v;   // EAX = v
//
// EAX: the element's address on the first path, the dword args->0 on the handler path (all 32 bits on both). The handler is entered with ECX = 0 (q->8) and no
// stack argument; it is called here as a `void(*)()` (same assumption as CBar_dtor_CBar). The INT3 (+0x3C, the last byte) is reached only when the handler global
// is 0; the original then runs off its own end, so that path is not reproducible: this version stops at __debugbreak() and returns args->0 like the handler path.
// Verified in the function lab (tests/lab/FUN_0057a880.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0057a880(void* self, void* /*edx*/, void* args) {
    void* const q = h2::rdp(args, 4);
    if (h2::rd<uint32_t>(q, 8) != 0u) {
        const uint32_t idx = h2::rd<uint32_t>(q, 4);
        uint8_t* const base = static_cast<uint8_t*>(h2::rdp(h2::rdp(q, 0), 0));
        uint8_t* const e = base + idx * 8u;
        h2::wr<uint32_t>(self, 0x79, h2::rd<uint32_t>(e, 0));
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(e));
    }
    const uint32_t h = h2::g<uint32_t>(0x006A8C88);
    if (h != 0u) reinterpret_cast<void(__cdecl*)()>(h)();
    else __debugbreak();
    const uint32_t v = h2::rd<uint32_t>(args, 0);
    h2::wr<uint32_t>(self, 0x79, v);
    return v;
}

} // namespace h2::impl
