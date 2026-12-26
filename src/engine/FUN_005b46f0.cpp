// FUN_005b46f0 -- 0x005B46F0 (iozip.cpp) -- zip writer: writes the central directory. For each of the two entry tables (count this->0x56 at
// this->0x5A, then count this->0x4A at this->0x4E; 0x2A-byte central-directory headers) it writes the signature 0x02014B50 ("PK\1\2") and the
// 0x2A-byte header to the output stream, remembers the stream position, seeks to the entry's local header + 0x1E (header->0x26 + 0x1E), reads the
// file name (header->0x18 bytes, a word) into a 64 KB stack buffer, seeks back and writes the name too; it counts the entries in the words
// this->0x38 / this->0x26, copies them to this->0x3A / this->0x28 and stores the directory sizes / offsets (this->0x40, 0x3C, 0x2E, 0x2A) from Tell.
//
//   uint32_t __thiscall FUN_005b46f0(ZipWriter* this);   // plain RET, no stack arguments
//
// The stream is the object at this->0x15 (unaligned field), its handle the dword this->0x11; both are re-read before every call, as the original
// does. Stream slots (receiver class unknown: not a registered ZSTDOBJ class; pops read from the call shapes, each call pops exactly its own
// pushes): 3 Tell(handle) RET 4, 4 Seek(handle, offset, origin) RET 0xC, 5 Read(buf, size, handle) RET 0xC, 6 Write(buf, size, handle) RET 0xC.
// EAX at return: Tell() - this->0x2E (the value also stored to this->0x2A). Every Tell goes through a naked thunk that enters it with the
// original's EAX (callee-EAX rule; the receiver class is unknown, so a Tell that leaves EAX alone cannot be ruled out).
// Frame: the original reserves 0x1000C bytes (_chkstk 0x005A1750); the name buffer at [esp+0x18] has 0xFFF4 bytes of room: ours has 0x10000.
// The original's alignment filler `nop` 005B472B (1) and `lea esp,[esp]` 005B472C (4) before the loop head is not reproduced.
// Verified in the function lab (tests/lab/FUN_005b46f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* Uic46f0Stream(void* self) { return h2::rdp(self, 0x15); }
inline uint32_t Uic46f0Handle(void* self) { return h2::rd<uint32_t>(self, 0x11); }
// Tell(handle) = stream slot 3 entered with the original's EAX (callee-EAX rule: its result reaches memory and, for the last call, EAX):
// the stream's vtable pointer at 0x005B4712 / 0x005B4760 (loop 1), the handle at 0x005B47DF / 0x005B47F3 / 0x005B4838 (loop 2) / 0x005B48B7.
__declspec(naked) uint32_t __cdecl Uic46f0TellEax(void* /*stream*/, uint32_t /*handle*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 12]
        push dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 0Ch]
        ret
    }
}
inline uint32_t Uic46f0Tell(void* self, bool eaxIsVtable) {
    void* const stream = Uic46f0Stream(self);
    const uint32_t h = Uic46f0Handle(self);
    return Uic46f0TellEax(stream, h, eaxIsVtable ? h2::rd<uint32_t>(stream, 0) : h);
}

void Uic46f0WriteEntries(void* self, uint32_t countOff, uint32_t tableOff, uint32_t counterOff, bool tellEaxVtable, uint32_t* sig, uint8_t* buf) {
    for (uint32_t i = 0; i < h2::rd<uint32_t>(self, countOff); ++i) {
        uint8_t* entry = static_cast<uint8_t*>(h2::rdp(self, tableOff)) + i * 0x2Au;
        h2::vcall<uint32_t>(Uic46f0Stream(self), 6, (void*)sig, 4u, Uic46f0Handle(self));            // Write(signature, 4)
        h2::vcall<uint32_t>(Uic46f0Stream(self), 6, (void*)entry, 0x2Au, Uic46f0Handle(self));        // Write(header, 0x2A)
        const uint32_t pos = Uic46f0Tell(self, tellEaxVtable);                                         // Tell()
        const uint32_t local = h2::rd<uint32_t>(entry, 0x26) + 0x1Eu;
        h2::vcall<uint32_t>(Uic46f0Stream(self), 4, Uic46f0Handle(self), local, 0u);                  // Seek(local header + 0x1E, SET)
        h2::vcall<uint32_t>(Uic46f0Stream(self), 5, (void*)buf, (uint32_t)h2::rd<uint16_t>(entry, 0x18), Uic46f0Handle(self));   // Read(name)
        h2::vcall<uint32_t>(Uic46f0Stream(self), 4, Uic46f0Handle(self), pos, 0u);                    // Seek(back, SET)
        h2::vcall<uint32_t>(Uic46f0Stream(self), 6, (void*)buf, (uint32_t)h2::rd<uint16_t>(entry, 0x18), Uic46f0Handle(self));   // Write(name)
        h2::wr<uint16_t>(self, counterOff, (uint16_t)(h2::rd<uint16_t>(self, counterOff) + 1));
    }
}
} // namespace

uint32_t __fastcall FUN_005b46f0(void* self, void* /*edx*/) {
    uint8_t buf[0x10000];
    uint32_t sig = 0x02014B50u;
    h2::wr<uint32_t>(self, 0x40, Uic46f0Tell(self, true));
    Uic46f0WriteEntries(self, 0x56, 0x5A, 0x38, true, &sig, buf);
    h2::wr<uint16_t>(self, 0x3A, h2::rd<uint16_t>(self, 0x38));
    const uint32_t t1 = Uic46f0Tell(self, false);
    h2::wr<uint32_t>(self, 0x3C, t1 - h2::rd<uint32_t>(self, 0x40));
    h2::wr<uint32_t>(self, 0x2E, Uic46f0Tell(self, false));
    Uic46f0WriteEntries(self, 0x4A, 0x4E, 0x26, false, &sig, buf);
    h2::wr<uint16_t>(self, 0x28, h2::rd<uint16_t>(self, 0x26));
    const uint32_t t3 = Uic46f0Tell(self, false);
    const uint32_t r = t3 - h2::rd<uint32_t>(self, 0x2E);
    h2::wr<uint32_t>(self, 0x2A, r);
    return r;
}

} // namespace h2::impl
