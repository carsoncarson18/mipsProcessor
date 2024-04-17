#include "spimcore.h"

/* ALU */
/* 10 Points */
void ALU(unsigned A, unsigned B, char ALUControl, unsigned *ALUresult, char *Zero)
{

    switch (ALUControl)
    {
    case 0:
        *ALUresult = A + B; // Addition
        break;
    case 1:
        *ALUresult = A - B; // Subtraction
        break;
    case 2:
        if (A < B)
            *ALUresult = 1;
        else
            *ALUresult = 0;
        break;
    case 3:
        if ((unsigned)A < (unsigned)B)
            *ALUresult = 1;
        else
            *ALUresult = 0;
        break;
    case 4:
        *ALUresult = A & B; // Bitwise AND
        break;
    case 5:
        *ALUresult = A | B; // Bitwise OR
        break;
    case 6:
        *ALUresult = B << 16; // Shift left by 16 bits
        break;
    case 7:
        *ALUresult = ~A; // Bitwise NOT
        break;
    default:
        break;
    }

    // Set Zero flag
    if (*ALUresult == 0)
        *Zero = 1;
    else
        *Zero = 0;
}

/* instruction fetch */
/* 10 Points */
int instruction_fetch(unsigned PC, unsigned *Mem, unsigned *instruction)
{
    if ((PC % 4) != 0)
    {
        return 1; // Halt contition
    }
    *instruction = Mem[PC >> 2];
    return 0; // No Halt
}

/* instruction partition */
/* 10 Points */
void instruction_partition(unsigned instruction, unsigned *op, unsigned *r1, unsigned *r2, unsigned *r3, unsigned *funct, unsigned *offset, unsigned *jsec)
{
    // Right shift to get align the bit to the range then use the bit mask to set the value "&"
    *op = (instruction >> 26) & 0x3F; // Bits [31-26]
    *r1 = (instruction >> 21) & 0x1F; // Bits [25-21]
    *r2 = (instruction >> 16) & 0x1F; // Bits [20-16]
    *r3 = (instruction >> 11) & 0x1F; // Bits [15-11]
    *funct = instruction & 0x3F;      // Bits [5-0]
    *offset = instruction & 0xFFFF;   // Bits [15-0]
    *jsec = instruction & 0x3FFFFFF;  // Bits [25-0]
}

/* instruction decode */
/* 15 Points */
int instruction_decode(unsigned op, struct_controls *controls)
{

    switch (op)
    {
    case 8:
        // addition or "don't care"
        controls->RegDst = 0;
        controls->ALUOp = 0;
        controls->Jump = 0;
        controls->Branch = 0;
        controls->MemRead = 0;
        controls->MemtoReg = 0;
        controls->MemWrite = 0;
        controls->ALUSrc = 1;
        controls->RegWrite = 1;
        break;
    case 0:
        // subtraction
        controls->RegDst = 1;
        controls->ALUOp = 7;
        controls->Jump = 0;
        controls->Branch = 0;
        controls->MemRead = 0;
        controls->MemtoReg = 0;
        controls->MemWrite = 0;
        controls->ALUSrc = 1;
        controls->RegWrite = 1;
        break;
    case 34:
        // set less than opperation
        controls->RegDst = 1;
        controls->ALUOp = 1;
        controls->Jump = 0;
        controls->Branch = 0;
        controls->MemRead = 0;
        controls->MemtoReg = 0;
        controls->MemWrite = 1;
        controls->ALUSrc = 1;
        controls->RegWrite = 1;
        break;
    case 43:
        // set less than unsigned opperation
        controls->RegDst = 0;
        controls->ALUOp = 0;
        controls->Jump = 0;
        controls->Branch = 0;
        controls->MemRead = 0;
        controls->MemtoReg = 0;
        controls->MemWrite = 1;
        controls->ALUSrc = 1;
        controls->RegWrite = 0;
        break;
    case 35:
        // load word
        controls->RegDst = 0;
        controls->ALUOp = 0;
        controls->Jump = 0;
        controls->Branch = 0;
        controls->MemRead = 1;
        controls->MemtoReg = 1;
        controls->MemWrite = 0;
        controls->ALUSrc = 1;
        controls->RegWrite = 1;
        break;
    case 4:
        // or operation
        controls->RegDst = 2;
        controls->ALUOp = 1;
        controls->Jump = 0;
        controls->Branch = 1;
        controls->MemRead = 0;
        controls->MemtoReg = 2;
        controls->MemWrite = 0;
        controls->ALUSrc = 0;
        controls->RegWrite = 0;
        break;
    case 2:
        // shift b left by 16 bits
        controls->RegDst = 0;
        controls->ALUOp = 0;
        controls->Jump = 1;
        controls->Branch = 0;
        controls->MemRead = 0;
        controls->MemtoReg = 0;
        controls->MemWrite = 1;
        controls->ALUSrc = 0;
        controls->RegWrite = 0;
        break;
    case 15:
        // R-type instruction
        controls->RegDst = 0;
        controls->ALUOp = 6;
        controls->Jump = 0;
        controls->Branch = 0;
        controls->MemRead = 0;
        controls->MemtoReg = 0;
        controls->MemWrite = 0;
        controls->ALUSrc = 1;
        controls->RegWrite = 1;
        break;
    default:
        return 1; // illegal intruction encountered
    }
    return 0; // No Halt Occurred
}

/* Read Register */
/* 5 Points */
void read_register(unsigned r1, unsigned r2, unsigned *Reg, unsigned *data1, unsigned *data2)
{
    *data1 = Reg[r1];
    *data2 = Reg[r2];
}

/* Sign Extend */
/* 10 Points */
void sign_extend(unsigned offset, unsigned *extended_value)
{
    if (offset & 0x8000)
    {
        *extended_value = offset | 0xFFFF0000; // Sign extend negative value
    }
    else
    {
        *extended_value = offset; // Sign extend positive value
    }
}

/* ALU operations */
/* 10 Points */
int ALU_operations(unsigned data1, unsigned data2, unsigned extended_value, unsigned funct, char ALUOp, char ALUSrc, unsigned *ALUresult, char *Zero)
{
    unsigned A = data1;
    unsigned B;
    if (ALUSrc)
    {
        B = extended_value;
    }
    else
    {
        B = data2;
    }

    ALU(A, B, ALUOp, ALUresult, Zero);

    return 0;
}

/* Read / Write Memory */
/* 10 Points */
int rw_memory(unsigned ALUresult, unsigned data2, char MemWrite, char MemRead, unsigned *memdata, unsigned *Mem)
{
    if (MemRead)
    {
        *memdata = Mem[ALUresult];
    }
    if (MemWrite)
    {
        Mem[ALUresult] = data2;
    }
    return 0;
}

/* Write Register */
/* 10 Points */
void write_register(unsigned r2, unsigned r3, unsigned memdata, unsigned ALUresult, char RegWrite, char RegDst, char MemtoReg, unsigned *Reg)
{
    if (RegWrite)
    {
        if (MemtoReg)
        {
            Reg[r2] = memdata;
        }
        else
        {
            Reg[r3] = ALUresult;
        }
    }
}

/* PC update */
/* 10 Points */
void PC_update(unsigned jsec, unsigned extended_value, char Branch, char Jump, char Zero, unsigned *PC)
{
    *PC += 4; // Increment PC by 4 for the next instruction by default

    if (Branch && Zero)
    {
        *PC += extended_value << 2; // Update PC if branching and Zero flag is set
    }

    if (Jump)
    {
        *PC = (*PC & 0xF0000000) | (jsec << 2); // Update PC for jump instruction
    }
}
