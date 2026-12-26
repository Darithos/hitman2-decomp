// ZItemTemplate vtable slot 183 -- 0x00473090 -- walk the list at this+0x70; for every entry whose id (+0) equals `id`: resolve its geometry reference (+4); an unresolvable entry is removed from the list,
// a resolvable one is forwarded to `sink` unless the geometry's name (+4 of the resolved object, "" default) matches the pattern `name`.
//
//   uint32_t __thiscall ZItemTemplate_vf183(ZItemTemplate* this, ZObject* sink, uint32_t id, const char* name);     // RET 12; second parameter = entry EAX (see below)
//
// L = [this+0x70];  if (L == 0) return <caller's EAX on entry>;                          // `test ecx,ecx; jz` straight to the epilogue: EAX never written
// L.vf18(&it);                                                                           // vtable +0x48, 1 stack arg (RET 4); it = the 12-byte iterator of the original's frame (`sub esp,0xC`)
// e = [this+0x70].vf21(&it);                                                             // vtable +0x54, 1 stack arg; [this+0x70] RE-READ before every list call; the result is a pointer (ESI)
// while (e != 0) {                                                                       // the whole EAX is tested (`mov esi,eax; test esi,esi`)
//     if (id == [e+0]) {                                                                 // dword compare of the 2nd argument with the entry's first dword
//         g = 0x00424330([g_pSysInterface]->0x98 /*ECX*/, [e+4]);                        // GeomRefToPtr (__thiscall, 1 stack arg); the global is read first, then [+0x98]
//         if (g == 0)            [this+0x70].vf17(&it);                                  // vtable +0x44, 1 stack arg: remove the current entry
//         else if (name == 0 || 0x005B2020(s, name) == 0) sink.vf1([e+4]);               // s = [g+4] or &"" (0x00684A94) when null; __fastcall(ECX = s, EDX = name), plain RET; sink.vf1 = vtable +0x04, 1 stack arg; [e+4] RE-READ
//     }
//     e = [this+0x70].vf21(&it);
// }
// return 0;
//
// EAX AT THE RET: the loop only ends when the last slot-21 result is 0 (the full EAX is zero: `mov esi,eax; test esi,esi; jz`), so EAX = 0 on every path that reaches the loop test (including an
// empty list on the very first call); the ONLY other path -- this+0x70 == 0 -- never writes EAX, so it returns the CALLER's EAX on entry: hence the second parameter `uint32_t entryEax` (the hook stub
// copies the caller's EAX into EDX for it). Callee-EAX: the slot-21 results are consumed as full pointers (statically no target of slot 21 leaves EAX untouched: tools/audit_callee_eax.py `leaky`
// is False for all 3), slot-17 / slot-1 results are ignored, 0x00424330 / 0x005B2020 are plain `leaky=False`. No preload thunk needed (checked statically; the lab mocks always write EAX).
// Locals (R2): `it` is 12 bytes in the original (`sub esp,0xC`); the slot-18/17/21 targets may write all of it. The MSVC exception frame is absent in this function (none).
// Global read: 0x006A8C64 (g_pSysInterface pointer, used unchecked, once per matching entry). Address-of: 0x00684A94. Verified in the function lab (tests/lab/ZItemTemplate_vf183.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZItemTemplate_vf183(void* self, uint32_t entryEax, void* sink, uint32_t id, const char* name) {
    if (h2::rdp(self, 0x70) == nullptr) return entryEax;
    uint32_t it[3];                                             // the original's 12-byte iterator
    h2::vcall<uint32_t>(h2::rdp(self, 0x70), 18, static_cast<void*>(it));
    void* e = h2::vcall<void*>(h2::rdp(self, 0x70), 21, static_cast<void*>(it));
    while (e != nullptr) {
        if (id == h2::rd<uint32_t>(e, 0)) {
            const uint32_t ref = h2::rd<uint32_t>(e, 4);
            const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
            void* const g = h2::callThis<void*>(0x00424330, engine, ref);
            if (g == nullptr) {
                h2::vcall<uint32_t>(h2::rdp(self, 0x70), 17, static_cast<void*>(it));
            } else {
                bool skip = false;
                if (name != nullptr) {
                    const void* s = h2::rdp(g, 4);
                    if (s == nullptr) s = h2::gaddr(0x00684A94);
                    skip = reinterpret_cast<uint32_t(__fastcall*)(const void*, const void*)>(h2::resolveCall(0x005B2020))(s, name) != 0u;
                }
                if (!skip) h2::vcall<uint32_t>(sink, 1, h2::rd<uint32_t>(e, 4));
            }
        }
        e = h2::vcall<void*>(h2::rdp(self, 0x70), 21, static_cast<void*>(it));
    }
    return 0u;
}

} // namespace h2::impl
