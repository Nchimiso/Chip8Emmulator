
    
    | Opcode | Type | C Pseudocode | Explanation |  |
    | --- | --- | --- | --- | --- |
    | 0NNN | Call |  | Calls machine code routine ([RCA 1802](https://en.wikipedia.org/wiki/RCA_1802) for COSMAC VIP) at address NNN. Not necessary for most ROMs.[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE |
    | 00E0 | Display | `disp_clear()` | Clears the screen.[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE  |
    | 00EE | Flow | **`return**;` | Returns from a subroutine.[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE  |
    | 1NNN | Flow | **`goto** NNN;` | Jumps to address NNN.[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE |
    | 2NNN | Flow | `*(0xNNN)()` | Calls subroutine at NNN.[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE |
    | 3XNN | Cond | **`if** (Vx == NN)` | Skips the next instruction if VX equals NN (usually the next instruction is a jump to skip a code block).[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE |
    | 4XNN | Cond | **`if** (Vx != NN)` | Skips the next instruction if VX does not equal NN (usually the next instruction is a jump to skip a code block).[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE |
    | 5XY0 | Cond | **`if** (Vx == Vy)` | Skips the next instruction if VX equals VY (usually the next instruction is a jump to skip a code block).[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE |
    | 6XNN | Const | `Vx = NN` | Sets VX to NN.[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE |
    | 7XNN | Const | `Vx += NN` | Adds NN to VX (carry flag is not changed).[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE |
    | 8XY0 | Assig | `Vx = Vy` | Sets VX to the value of VY.[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE |
    | 8XY1 | BitOp | `Vx |= Vy` | Sets VX to VX [or](https://en.wikipedia.org/wiki/Logical_disjunction) VY. (bitwise OR operation).[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE |
    | 8XY2 | BitOp | `Vx &= Vy` | Sets VX to VX [and](https://en.wikipedia.org/wiki/Logical_conjunction) VY. (bitwise AND operation).[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE |
    | 8XY3[[a]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-rcaops-25) | BitOp | `Vx ^= Vy` | Sets VX to VX [xor](https://en.wikipedia.org/wiki/Xor) VY.[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE |
    | 8XY4 | Math | `Vx += Vy` | Adds VY to VX. VF is set to 1 when there's an overflow, and to 0 when there is not.[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE |
    | 8XY5 | Math | `Vx -= Vy` | VY is subtracted from VX. VF is set to 0 when there's an underflow, and 1 when there is not. (i.e. VF set to 1 if VX >= VY and 0 if not).[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE |
    | 8XY6[[a]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-rcaops-25) | BitOp | `Vx >>= 1` | Shifts VX to the right by 1, then stores the least significant bit of VX prior to the shift into VF.[[b]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-bitshift-26)[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE  |
    | 8XY7[[a]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-rcaops-25) | Math | `Vx = Vy - Vx` | Sets VX to VY minus VX. VF is set to 0 when there's an underflow, and 1 when there is not. (i.e. VF set to 1 if VY >= VX).[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE  |
    | 8XYE[[a]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-rcaops-25) | BitOp | `Vx <<= 1` | Shifts VX to the left by 1, then sets VF to 1 if the most significant bit of VX prior to that shift was set, or to 0 if it was unset.[[b]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-bitshift-26)[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE |
    | 9XY0 | Cond | **`if** (Vx != Vy)` | Skips the next instruction if VX does not equal VY. (Usually the next instruction is a jump to skip a code block).[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE |
    | ANNN | MEM | `I = NNN` | Sets I to the address NNN.[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE |
    | BNNN | Flow | `PC = V0 + NNN` | Jumps to the address NNN plus V0.[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE |
    | CXNN | Rand | `Vx = rand() & NN` | Sets VX to the result of a bitwise and operation on a random number (Typically: 0 to 255) and NN.[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE |
    | DXYN | Display | `draw(Vx, Vy, N)` | Draws a sprite at coordinate (VX, VY) that has a width of 8 pixels and a height of N pixels. Each row of 8 pixels is read as bit-coded starting from memory location I; I value does not change after the execution of this instruction. As described above, VF is set to 1 if any screen pixels are flipped from set to unset when the sprite is drawn, and to 0 if that does not happen.[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE |
    | EX9E | KeyOp | **`if** (key() == Vx)` | Skips the next instruction if the key stored in VX(only consider the lowest nibble) is pressed (usually the next instruction is a jump to skip a code block).[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE |
    | EXA1 | KeyOp | **`if** (key() != Vx)` | Skips the next instruction if the key stored in VX(only consider the lowest nibble) is not pressed (usually the next instruction is a jump to skip a code block).[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE |
    | FX07 | Timer | `Vx = get_delay()` | Sets VX to the value of the delay timer.[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE |
    | FX0A | KeyOp | `Vx = get_key()` | A key press is awaited, and then stored in VX (blocking operation, all instruction halted until next key event, delay and sound timers should continue processing).[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE |
    | FX15 | Timer | `delay_timer(Vx)` | Sets the delay timer to VX.[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE |
    | FX18 | Sound | `sound_timer(Vx)` | Sets the sound timer to VX.[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE |
    | FX1E | MEM | `I += Vx` | Adds VX to I. VF is not affected.[[c]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-28)[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE |
    | FX29 | MEM | `I = sprite_addr[Vx]` | Sets I to the location of the sprite for the character in VX(only consider the lowest nibble). Characters 0-F (in hexadecimal) are represented by a 4x5 font.[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE |
    | FX33 | BCD | `set_BCD(Vx)
    *(I+0) = BCD(3);
    *(I+1) = BCD(2);
    *(I+2) = BCD(1);` | Stores the [binary-coded decimal](https://en.wikipedia.org/wiki/Binary-coded_decimal) representation of VX, with the hundreds digit in memory at location in I, the tens digit at location I+1, and the ones digit at location I+2.[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE |
    | FX55 | MEM | `reg_dump(Vx, &I)` | Stores from V0 to VX (including VX) in memory, starting at address I. The offset from I is increased by 1 for each value written, but I itself is left unmodified.[[d]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-increment-29)[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE |
    | FX65 | MEM | `reg_load(Vx, &I)` | Fills from V0 to VX (including VX) with values from memory, starting at address I. The offset from I is increased by 1 for each value read, but I itself is left unmodified.[[d]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-increment-29)[[24]](https://en.wikipedia.org/wiki/CHIP-8#cite_note-:0-24) | DONE |
