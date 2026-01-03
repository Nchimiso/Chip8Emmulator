| Opcode | Category | Pseudocode         | Description                                                               | Status      |      |
| ------ | -------- | ------------------ | ------------------------------------------------------------------------- | ----------- | ---- |
| 0NNN   | Call     | —                  | Calls RCA 1802 machine code routine at address NNN (legacy; rarely used). | DONE        |      |
| 00E0   | Display  | `disp_clear()`     | Clears the display.                                                       | DONE        |      |
| 00EE   | Flow     | `return`           | Returns from a subroutine.                                                | DONE        |      |
| 1NNN   | Flow     | `goto NNN`         | Jumps to address NNN.                                                     | DONE        |      |
| 2NNN   | Flow     | `call NNN`         | Calls subroutine at address NNN.                                          | DONE        |      |
| 3XNN   | Cond     | `if (Vx == NN)`    | Skips next instruction if VX equals NN.                                   | DONE        |      |
| 4XNN   | Cond     | `if (Vx != NN)`    | Skips next instruction if VX does not equal NN.                           | DONE        |      |
| 5XY0   | Cond     | `if (Vx == Vy)`    | Skips next instruction if VX equals VY.                                   | DONE        |      |
| 6XNN   | Const    | `Vx = NN`          | Sets VX to NN.                                                            | DONE        |      |
| 7XNN   | Const    | `Vx += NN`         | Adds NN to VX (carry flag not affected).                                  | DONE        |      |
| 8XY0   | Assign   | `Vx = Vy`          | Sets VX to VY.                                                            | DONE        |      |
| 8XY1   | BitOp    | `Vx                | = Vy`                                                                     | Bitwise OR. | DONE |
| 8XY2   | BitOp    | `Vx &= Vy`         | Bitwise AND.                                                              | DONE        |      |
| 8XY3   | BitOp    | `Vx ^= Vy`         | Bitwise XOR.                                                              | DONE        |      |
| 8XY4   | Math     | `Vx += Vy`         | Adds VY to VX; VF set on carry.                                           | DONE        |      |
| 8XY5   | Math     | `Vx -= Vy`         | Subtracts VY from VX; VF set if no borrow.                                | DONE        |      |
| 8XY6   | BitOp    | `Vx >>= 1`         | Shift right; VF = LSB before shift.                                       | DONE        |      |
| 8XY7   | Math     | `Vx = Vy - Vx`     | Sets VX to VY minus VX; VF set if no borrow.                              | DONE        |      |
| 8XYE   | BitOp    | `Vx <<= 1`         | Shift left; VF = MSB before shift.                                        | DONE        |      |
| 9XY0   | Cond     | `if (Vx != Vy)`    | Skips next instruction if VX ≠ VY.                                        | DONE        |      |
| ANNN   | Memory   | `I = NNN`          | Sets index register I.                                                    | DONE        |      |
| BNNN   | Flow     | `PC = V0 + NNN`    | Jumps to V0 + NNN.                                                        | DONE        |      |
| CXNN   | Random   | `Vx = rand() & NN` | Random value masked by NN.                                                | DONE        |      |
| DXYN   | Display  | `draw(Vx, Vy, N)`  | Draws sprite; VF set on pixel collision.                                  | DONE        |      |
| EX9E   | Key      | `if (key == Vx)`   | Skip if key in VX is pressed.                                             | DONE        |      |
| EXA1   | Key      | `if (key != Vx)`   | Skip if key in VX is not pressed.                                         | DONE        |      |
| FX07   | Timer    | `Vx = delay`       | Load delay timer into VX.                                                 | DONE        |      |
| FX0A   | Key      | `Vx = get_key()`   | Wait for key press (blocking).                                            | DONE        |      |
| FX15   | Timer    | `delay = Vx`       | Set delay timer.                                                          | DONE        |      |
| FX18   | Sound    | `sound = Vx`       | Set sound timer.                                                          | DONE        |      |
| FX1E   | Memory   | `I += Vx`          | Adds VX to I.                                                             | DONE        |      |
| FX29   | Memory   | `I = sprite[Vx]`   | Load sprite address for hex digit in VX.                                  | DONE        |      |
| FX33   | BCD      | `store BCD(Vx)`    | Store BCD of VX at I, I+1, I+2.                                           | DONE        |      |
| FX55   | Memory   | `dump V0–Vx`       | Store registers V0–VX to memory.                                          | DONE        |      |
| FX65   | Memory   | `load V0–Vx`       | Load registers V0–VX from memory.                                         | DONE        |      |
