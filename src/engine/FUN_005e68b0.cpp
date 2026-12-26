// FUN_005e68b0 -- 0x005E68B0 -- scriptvm.cpp: walk an array of 8-byte {value, kind} records and hand every record to a sink object according to its kind.
//
//   uint32_t __stdcall FUN_005e68b0(void* arr, void* sink);      // RET 8, ECX is NOT read (written first as scratch): __fastcall(ecx, edx, arr, sink); EAX = [arr+8] as last loaded (the count)
//
//   arr: [arr+0] = record array, [arr+8] = record count;  record i at [arr+0] + 8*i: dword value, byte kind at +4.
//   for (i = 0; i < count; ++i) {                       // count re-read at the bottom of the loop (`mov eax,[ebx+8]`)
//       switch (kind) {
//       case 3:  sink.vf0(value);                       // `mov edx,[esi]; push eax; mov ecx,esi; call [edx]` (the vtable of sink read right before the call)
//       case 4:  p = value;  vt = [sink];               // EBP = [esi] is loaded BEFORE the call below
//                r = p.vf14();                          // `call [edx+0x38]`, no stack argument (edx = [p])
//                call [vt+0] with ECX = sink and r pushed;     // the vtable pointer saved in EBP, not re-read
//                rec[i].value.vf15(sink);               // `mov ecx,[[ebx]+edi*8]; mov edx,[ecx]; push esi; call [edx+0x3c]`  (value re-read from memory)
//                0x005DEC70(ECX = sink, rec[i].value);  // __thiscall, one stack argument (RET 4); value re-read again
//       default: nothing
//   }}
//   Slots (receivers are the script value objects and the sink, class unknown: `receiver unknown slot 14 / 15 / 0`).
//
// Verified in the function lab (tests/lab/FUN_005e68b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e68b0(void* /*ecx*/, void* /*edx*/, void* arr, void* sink) {
    uint32_t cnt = h2::rd<uint32_t>(arr, 8);
    if (cnt != 0) {
        uint32_t i = 0;
        do {
            const uint32_t base = h2::rd<uint32_t>(arr, 0);
            const uint8_t* const rec = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(base)) + i * 8u;
            const uint32_t k = static_cast<uint32_t>(h2::rd<uint8_t>(rec, 4)) - 3u;
            if (k == 0) {
                h2::vcall<uint32_t>(sink, 0, h2::rd<uint32_t>(rec, 0));
            } else if (k == 1) {
                void* const p = h2::rdp(rec, 0);
                const uint32_t vt = h2::rd<uint32_t>(sink, 0);
                const uint32_t r = h2::vcall<uint32_t>(p, 14);
                h2::callThis<uint32_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0), sink, r);
                const uint32_t base2 = h2::rd<uint32_t>(arr, 0);
                void* const p2 = h2::rdp(reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(base2)) + i * 8u, 0);
                h2::vcall<uint32_t>(p2, 15, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sink)));
                const uint32_t base3 = h2::rd<uint32_t>(arr, 0);
                const uint32_t v3 = h2::rd<uint32_t>(reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(base3)) + i * 8u, 0);
                h2::callThis<uint32_t>(0x005DEC70, sink, v3);
            }
            cnt = h2::rd<uint32_t>(arr, 8);
            ++i;
        } while (i < cnt);
    }
    return cnt;
}

} // namespace h2::impl
