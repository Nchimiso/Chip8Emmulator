#include "chip8.h"
#include <fstream>
#include <cstring>  
#include <cstdlib>
#include <cstdio>
#include <iostream>



chip8::chip8()
{
	initialize();
}
chip8::~chip8()
{
}

void chip8::initialize()
{
	pc = 0x200;
	opcode = 0;
	index = 0;
	sp = 0;

	memset(memory, 0, sizeof(memory));
	memset(gfx, 0, sizeof(gfx));
	memset(R, 0, sizeof(R));
	memset(stack, 0, sizeof(stack));
	memset(key, 0, sizeof(key));

	delayTimer = 0;
	soundTimer = 0;
	drawing = false;

	// Load fontset into memory
	for (int i = 0; i < 80; ++i)
	{
		memory[i] = chip8_fontset[i];
	}
}



void chip8::loadGame(const char* filename)
{

	std::ifstream file(filename, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        std::cout << "FAILED TO OPEN ROM: " << filename << "\n";
    }
	if (file.is_open()) {
		std::streamsize size = file.tellg();
		char* buffer = new char[size];

		file.seekg(0, std::ios::beg);
		file.read(buffer, size);
		file.close();

		for (int i = 0; i < size && i < 4096 - 512; ++i) {
			memory[512 + i] = static_cast<uint8_t>(buffer[i]);
		}
		delete[] buffer;

	}

}
void chip8::cycle()
{
    opcode = memory[pc] << 8 | memory[pc + 1];

    switch (opcode & 0xF000)
    {
        // ------------------------------------------------ 0x0___
    case 0x0000:
        switch (opcode & 0x000F)
        {
        case 0x0000: // 00E0: Clear the display
            memset(gfx, 0, sizeof(gfx)); // Clear the display
            drawing = true;
            pc += 2;
            break;

        case 0x000E: // 00EE: Return from subroutine
            sp--;
            pc = stack[sp];
            break;

        default:
            printf("Unkown opcode: 0x%X\n", opcode);
            pc += 2;
            break;
        }
        break;

        // ------------------------------------------------ 0x1NNN
    case 0x1000:
        pc = opcode & 0x0FFF; // Jump to address NNN
        break;

        // ------------------------------------------------ 0x2NNN
    case 0x2000:
        stack[sp] = pc + 2;   // store next instruction
        sp++;
        pc = opcode & 0x0FFF;
        break;

        // ------------------------------------------------ 0x3XNN
    case 0x3000: {
        uint8_t x = (opcode & 0x0F00) >> 8; // Get X register
        if (R[x] == (opcode & 0x00FF))
            pc += 4;
        else
            pc += 2;
    } break;

               // ------------------------------------------------ 0x4XNN
    case 0x4000: {
        uint8_t x = (opcode & 0x0F00) >> 8; // Get X register
        if (R[x] != (opcode & 0x00FF))
            pc += 4;
        else
            pc += 2;
    } break;

               // ------------------------------------------------ 0x5XY0
    case 0x5000: {
        uint8_t x = (opcode & 0x0F00) >> 8; // Get X register
        uint8_t y = (opcode & 0x00F0) >> 4; // Get Y register
        if (R[x] == R[y])
            pc += 4;
        else
            pc += 2;
    } break;

               // ------------------------------------------------ 0x6XNN
    case 0x6000: {
        uint8_t x = (opcode & 0x0F00) >> 8; // Get X register
        R[x] = (opcode & 0x00FF); // Set Vx to nn
        pc += 2; // Move to next instruction
    } break;

               // ------------------------------------------------ 0x7XNN
    case 0x7000: {
        uint8_t x = (opcode & 0x0F00) >> 8; // Get X register
        R[x] += (opcode & 0x00FF); // Add nn to Vx
        pc += 2;
    } break;

               // ------------------------------------------------ 0x8XY_
    case 0x8000:
        switch (opcode & 0x000F)
        {
        case 0x0000: {
            uint8_t x = (opcode & 0x0F00) >> 8; // Get X register
            uint8_t y = (opcode & 0x00F0) >> 4; // Get Y register
            R[x] = R[y]; // Set Vx to Vy
            pc += 2;
        } break;

        case 0x0001: {
            uint8_t x = (opcode & 0x0F00) >> 8;
            uint8_t y = (opcode & 0x00F0) >> 4;
            R[x] |= R[y];
            pc += 2;
        } break;

        case 0x0002: {
            uint8_t x = (opcode & 0x0F00) >> 8;
            uint8_t y = (opcode & 0x00F0) >> 4;
            R[x] &= R[y];
            pc += 2;
        } break;

        case 0x0003: {
            uint8_t x = (opcode & 0x0F00) >> 8;
            uint8_t y = (opcode & 0x00F0) >> 4;
            R[x] ^= R[y];
            pc += 2;
        } break;

        case 0x0004: {
            uint8_t x = (opcode & 0x0F00) >> 8;
            uint8_t y = (opcode & 0x00F0) >> 4;
            if (R[y] > 0x0FF - R[x])
                R[0xF] = 1; // Set carry flag
            else
                R[0xF] = 0; // Clear carry flag
            R[x] += R[y];
            pc += 2;
        } break;

        case 0x0005: {
            uint8_t x = (opcode & 0x0F00) >> 8;
            uint8_t y = (opcode & 0x00F0) >> 4;
            if (R[x] < R[y])
                R[0xF] = 0; // Clear borrow flag
            else
                R[0xF] = 1; // Set borrow flag
            R[x] -= R[y];
            pc += 2;
        } break;

        case 0x0006: {
            uint8_t x = (opcode & 0x0F00) >> 8;
            uint8_t y = (opcode & 0x00F0) >> 4;
            R[0xF] = R[y] & 0x1;
            R[x] = R[y] >> 1;
            pc += 2;
        } break;

        case 0x0007: {
            uint8_t x = (opcode & 0x0F00) >> 8;
            uint8_t y = (opcode & 0x00F0) >> 4;
            if (R[y] < R[x])
                R[0xF] = 0; // Clear borrow flag
            else
                R[0xF] = 1; // Set borrow flag
            R[x] = R[y] - R[x];
            pc += 2;
        } break;

        case 0x000E: {
            uint8_t x = (opcode & 0x0F00) >> 8;
            uint8_t y = (opcode & 0x00F0) >> 4;
            R[0xF] = (R[y] & 0x80) >> 7;
            R[x] = R[y] << 1;
            pc += 2;
        } break;

        default:
            printf("Unkown opcode: 0x%X\n", opcode);
            pc += 2;
            break;
        }
        break;

    case 0x9000: {
        uint8_t x = (opcode & 0x0F00) >> 8; // Get X register
        uint8_t y = (opcode & 0x00F0) >> 4; // Get Y register
        if (R[x] != R[y])
            pc += 4;
        else
            pc += 2;
    } break;

    case 0xA000:
        index = opcode & 0x0FFF; // Set index register to NNN
        pc += 2;
        break;

    case 0xB000:
        pc = R[0] + (opcode & 0x0FFF); // Set PC to V0 + NNN
        break;

    case 0xC000: {
        uint8_t x = (opcode & 0x0F00) >> 8; // Get X register
        uint8_t nn = opcode & 0x00FF; // Get byte
        R[x] = (rand() % 256) & nn; // Set Vx to random byte AND nn
        pc += 2;
    } break;

    case 0xD000: {
        uint8_t x = R[(opcode & 0x0F00) >> 8];
        uint8_t y = R[(opcode & 0x00F0) >> 4];
        uint8_t h = opcode & 0x000F;
        uint8_t pixel;
        R[0xF] = 0;
        for (int yline = 0; yline < h; yline++)
        {
            pixel = memory[index + yline];
            for (int xline = 0; xline < 8; xline++)
            {
                if ((pixel & (0x80 >> xline)) != 0)
                {
                    int px = (x + xline) % 64;
                    int py = (y + yline) % 32;
                    int idx = px + (py * 64);

                    if (gfx[idx])
                        R[0xF] = 1;

                    gfx[idx] ^= 1;
                }
            }
        }
        drawing = true;
        pc += 2;
    } break;

    case 0xE000:
        switch (opcode & 0x00FF)
        {
        case 0x009E: { // Skip next instruction if key in Vx is pressed
            uint8_t x = (opcode & 0x0F00) >> 8;
            if (key[R[x]] != 0)
                pc += 4;
            else
                pc += 2;
        } break;

        case 0x00A1: { // Skip next instruction if key in Vx is NOT pressed
            uint8_t x = (opcode & 0x0F00) >> 8;
            if (key[R[x]] == 0)
                pc += 4;
            else
                pc += 2;
        } break;

        default:
            printf("Unkown opcode: 0x%X\n", opcode);
            pc += 2;
            break;
        }
        break;

    case 0xF000:
        switch (opcode & 0x00FF)
        {
        case 0x0007: { // LD Vx, DT
            uint8_t x = (opcode & 0x0F00) >> 8;
            R[x] = delayTimer;
            pc += 2;
        } break;

        case 0x000A: { // LD Vx, K
            uint8_t x = (opcode & 0x0F00) >> 8;
            bool keyPress = false;
            for (int i = 0; i < 16; ++i)
            {
                if (key[i] != 0)
                {
                    R[x] = i;
                    keyPress = true;
                    break;
                }
            }
            if (!keyPress)
                return; // Skip this cycle and wait for a key press
            pc += 2;
        } break;

        case 0x0015: { // LD DT, Vx
            uint8_t x = (opcode & 0x0F00) >> 8;
            delayTimer = R[x];
            pc += 2;
        } break;

        case 0x0018: { // LD ST, Vx
            uint8_t x = (opcode & 0x0F00) >> 8;
            soundTimer = R[x];
            pc += 2;
        } break;

        case 0x001E: { // ADD I, Vx
            uint8_t x = (opcode & 0x0F00) >> 8;
            index += R[x];
            pc += 2;
        } break;

        case 0x0029: { // LD F, Vx
            uint8_t x = (opcode & 0x0F00) >> 8;
            index = R[x] * 5; // Set index to location of sprite for digit Vx
            pc += 2;
        } break;

        case 0x0033: { // LD B, Vx
            uint8_t x = (opcode & 0x0F00) >> 8;
            memory[index] = R[x] / 100;
            memory[index + 1] = (R[x] / 10) % 10;
            memory[index + 2] = R[x] % 10;
            pc += 2;
        } break;

        case 0x0055: { // LD [I], Vx
            uint8_t x = (opcode & 0x0F00) >> 8;
            for (int i = 0; i <= x; ++i)
                memory[index + i] = R[i];
            pc += 2;
        } break;

        case 0x0065: { // LD Vx, [I]
            uint8_t x = (opcode & 0x0F00) >> 8;
            for (int i = 0; i <= x; ++i)
                R[i] = memory[index + i];
            pc += 2;
        } break;

        default:
            printf("Unkown opcode: 0x%X\n", opcode);
            pc += 2;
            break;
        }
        break;

    default:
        printf("Unkown opcode: 0x%X\n", opcode);
        pc += 2;
        break;
    }

    // ------------------------------------------------ timers
    if (delayTimer > 0)
        --delayTimer; // Decrement delay timer

    if (soundTimer > 0)
    {
        if (soundTimer == 1)
            printf("BEEPBEEPBEEPBEEP!\n");
        --soundTimer; // Decrement sound timer
    }
}


