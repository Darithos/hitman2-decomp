// ZEngineDataBase::PushScene -- 0x0041CC70 -- allocate a NewScene record (0x115C bytes) through the allocator sub-object at this+0x18, zero it, mark it used, store the scene name
// (path separators '/' turned into '\') at record+2 and flag the database as having a pushed scene (this+0xBA9). Returns the record, or 0 for a null / empty name.
//
//   NewScene* __thiscall ZEngineDataBase::PushScene(ZEngineDataBase* this, char* name);       // RET 4; EAX = the record, or 0 (xor eax,eax: full write)
//
// if (name == 0 || name[0] == 0) return 0;
// rec = this->+0x18 (object).vf27(1);                  // `mov eax,[ebx+0x18]; lea ecx,[ebx+0x18]; push 1; call [eax+0x6C]` (slot 27, one stack argument); result kept in ESI, never re-read
// rep stosd, ecx = 0x457, eax = 0: zero 0x115C bytes of rec (done BEFORE the copy: a name that lies inside the record reads zeros)
// rec[0] = 1; rec[1] = 1;                              // two byte stores
// copy loop: do { c = *src; dst[0] = c; ++src; ++dst; } while (c);       // byte by byte, forward, the terminator included, dst = rec + 2 (source re-read per byte: overlap-exact)
// while ((p = strchr(rec + 2, '/'))) *p = '\\';        // 0x005A0ED0 is a __cdecl strchr(const char*, int): push 0x2F; push rec+2; add esp,8 -- the search always restarts at rec+2
// this->+0xBA9 = 1;  return rec;                       // `mov eax,esi` (full): EAX = the record at the ret, never a callee's EAX
//
// Stack: none (no locals). Registers: EBX/EBP/ESI/EDI are preserved by the original (push/pop) and by the compiler; ECX/EDX/EAX scratch.
// Unchecked by the lab: the real allocator slot 27 (mocked; a null result would fault in the original at `rep stosd` and cannot be driven: page 0 cannot be mapped), the real strchr (mocked
// with scripted results), a source name that starts at rec or rec+1 (the byte copy then never meets a terminator: an endless copy in the original too), allocator results that are not
// 0x115C bytes of writable memory.
// Verified in the function lab (tests/lab/ZEngineDataBase_PushScene.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZEngineDataBase_PushScene(void* self, void* /*edx*/, const char* name) {
    if (name == nullptr) return 0u;
    if (*name == '\0') return 0u;
    uint8_t* const rec = static_cast<uint8_t*>(h2::vcall<void*>(static_cast<uint8_t*>(self) + 0x18, 0x6C / 4, 1u));
    // rep stosd with ECX = 0x457, EAX = 0 (dword stores, forward)
    volatile uint32_t* z = reinterpret_cast<volatile uint32_t*>(rec);
    for (uint32_t i = 0; i < 0x457; ++i) z[i] = 0;
    rec[0] = 1;
    rec[1] = 1;
    uint8_t* const dst0 = rec + 2;
    {
        const volatile uint8_t* s = reinterpret_cast<const volatile uint8_t*>(name);
        volatile uint8_t* d = dst0;
        uint8_t ch;
        do {
            ch = *s;
            *d = ch;
            ++s;
            ++d;
        } while (ch != 0);
    }
    uint8_t* p = static_cast<uint8_t*>(h2::callCdecl<void*>(0x005A0ED0, static_cast<const void*>(dst0), 0x2Fu));
    while (p != nullptr) {
        *p = 0x5C;
        p = static_cast<uint8_t*>(h2::callCdecl<void*>(0x005A0ED0, static_cast<const void*>(dst0), 0x2Fu));
    }
    h2::wr<uint8_t>(self, 0xBA9, 1);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec));
}

} // namespace h2::impl
