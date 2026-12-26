// ZGROUP::vf150 -- 0x00440520 -- resolve `entry`'s object for the group: attach it to this, then look it up by name in the object *pp (reusing an entry
// whose 0x800 flag is clear) or have `entry` create one, and store the result in *pp.
//
//   void* __thiscall ZGROUP_vf150(ZGROUP* this, void* entry, void** pp, uint32_t unused);              // RET 0xC; RETURNS the value stored in *pp (callers use EAX); see below
//
// EAX AT THE RET: the one RET is reached with EAX = the last call result: 0 when the first entry.vf9() returned 0 (early exit, nothing stored); otherwise the object
// that was stored in *pp (the candidate found by vf144, or the result of entry.vf105 when none was found).
//
// if (!entry.vf9()) return 0;
// vt = this's vtable;  r = entry.vf9(pp, 1);  this.vf150(r)                                           // slot 9 is called without and then with arguments, as in the original
// name = entry->0x4 ? entry->0x4 : <NONAME> (0x00684A94);   found = (*pp).vf144(name, 0);
// while (found && (found->0x30 & 0x800)) { name = (re-read);  found = (*pp).vf144(name, found->0x8); }
// if (!found) found = entry.vf105(*pp, 0, 0, 0, 0);
// *pp = found;
// (The vtable of `this` is read BEFORE the second vf9 call, like the original.)
//
// CALLEE-LEAK FIX (HOOKED in the played set): vf144 (RET 8) can return WITHOUT writing EAX, which hands back the EAX it was called with; the original keeps that as `found`
// (`test eax,eax`, `test [eax+0x30],ebx`, `mov [edi],eax`), so it steers the walk and is the stored/returned value. In the original:
//   first  vf144 call (0x00440561): EAX = name   (`mov eax,[esi+4]` / `mov eax,0x684a94`, the first pushed argument)
//   loop   vf144 call (0x0044058A): EAX = link   (`mov eax,[eax+8]`, the second pushed argument; the audit does not see this call: it goes through [EBP+disp])
// A plain C++ vcall returns whatever EAX the compiler held, so both calls go through a naked thunk (ZGROUP_vf150_CallThisEax2) that loads ECX, EAX and the two stack arguments like
// the original (the vtable slot is read right before each call). The slot's only leaky target the audit knows is 0x0043BA90 (ZBoxPrimitive, a one-argument method: not a valid receiver
// of this two-argument call) and the real receivers (ZGROUP family, 0x004410E0) write EAX on every path, so this is defensive, but the result is then exact for any receiver.
// The vf105 call (EAX = *pp) is left plain: every slot-105 target with five arguments (0x0043C8D0, 0x0043F9A0, 0x00460410, 0x004BFE30) writes EAX.
//
// Verified in the function lab (tests/lab/ZGROUP_vf150.cpp), full EAX compared; the slot-144 mock is a naked EAX pass-through that sometimes returns without writing EAX.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a2 ; push a1 ; call fn   -- an original __thiscall method with TWO stack arguments (RET 8) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZGROUP_vf150_CallThisEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]       // a2
        push dword ptr [esp + 20]       // a1
        mov  edx, [esp + 12]            // fn
        mov  ecx, [esp + 16]            // ecxv
        mov  eax, [esp + 20]            // eaxIn
        call edx
        ret  20
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

void* __fastcall ZGROUP_vf150(void* self, void* /*edx*/, void* entry, void* pp, uint32_t /*unused*/) {
    constexpr uint32_t kNoName = 0x00684A94u;
    if (h2::vcall<void*>(entry, 9) == nullptr) return nullptr;
    void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(rd<uint32_t>(self, 0)));
    void* const attached = h2::vcall<void*>(entry, 9, pp, 1u);
    reinterpret_cast<void(__thiscall*)(void*, void*)>(vt[150])(self, attached);
    uint32_t name = rd<uint32_t>(entry, 4);
    if (name == 0) name = kNoName;
    void* group = rdp(pp, 0);
    void* found = reinterpret_cast<void*>(static_cast<uintptr_t>(
        ZGROUP_vf150_CallThisEax2(rd<uint32_t>(rdp(group, 0), 144u * 4u), u32(group), name, name, 0u)));                       // EAX at the call = name
    if (found != nullptr) {
        while ((rd<uint32_t>(found, 0x30) & 0x800u) != 0) {
            name = rd<uint32_t>(entry, 4);
            if (name == 0) name = kNoName;
            const uint32_t link = rd<uint32_t>(found, 0x8);
            group = rdp(pp, 0);
            found = reinterpret_cast<void*>(static_cast<uintptr_t>(
                ZGROUP_vf150_CallThisEax2(rd<uint32_t>(rdp(group, 0), 144u * 4u), u32(group), link, name, link)));              // EAX at the call = link
            if (found == nullptr) break;
        }
        if (found != nullptr) {
            wr<uint32_t>(pp, 0, u32(found));
            return found;
        }
    }
    void* const made = h2::vcall<void*>(entry, 105, rdp(pp, 0), 0u, 0u, 0u, 0u);
    wr<uint32_t>(pp, 0, u32(made));
    return made;
}

} // namespace h2::impl
