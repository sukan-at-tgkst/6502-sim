#include <stdint.h>
#include <iostream>
#include <stdio.h>
using namespace std;
uint8_t address16_to_value(uint16_t input);
uint8_t address8_to_value(uint8_t input);
void read_from_rom();
void _reg(uint8_t, bool);
// regs:
//reg specs for 6502: stack_pointer have 0xFD after a reset;
uint8_t accumulator = 0, x_reg = 0, y_reg = 0, stack_pointer = 0xFD, result_8, status_register = 0x00;
//bool status_register[8] = {0,0,0,0,0,0,0,0}; // C, Z, I, D, B, -, V, N
uint16_t program_counter = 0;
int memsize = 65536, cycle = 0;
uint16_t temp_address = 0, reset_vector_address = 0, temp_variable = 0;
int16_t stemp_variable;
uint8_t memory[65536];
//reset vector
///
//const uint16_t reset_vec_low = 0xFFFC, reset_vec_high = 0xFFFD;
///
//char reg = '0';
unsigned int byte_count = 15;
uint8_t eff_mem;
uint8_t input_code[15] = {0xA9, 0x00, 0xA9, 0x42, 0xA9, 0x00, 0xA2, 0x00, 0xA0, 0x05, 0xE8, 0xCA, 0x4C, 0xFF, 0xFF}; //0xA9, 0x07, 0xA2, 0x05
void opcode_parser(uint8_t input)
{
	if(input == 0xA9) //lda #$54
	{
		accumulator = memory[program_counter + 1];
		if(accumulator == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((accumulator & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		program_counter+=2;
		cycle+=2;
	}
	else if(input == 0xA2) //ldx #$54
	{
		x_reg = memory[program_counter + 1];
		if(x_reg == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((x_reg & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		program_counter+=2;
		cycle+=2;
	}
	else if(input == 0xA0) // ldy #$54
	{
		y_reg = memory[program_counter + 1];
		if(y_reg == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((y_reg & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		program_counter+=2;
		cycle+=2;
	}
	else if(input == 0xAD)
	{
		temp_address = ((int)memory[program_counter + 2] * 256) + (int)memory[program_counter + 1];
		accumulator = address16_to_value(temp_address);
		if(accumulator == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((accumulator & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		program_counter+=3;
		cycle+=4;
	}
	else if(input == 0x4C)
	{
		temp_address = ((int)memory[program_counter + 2] * 256) + (int)memory[program_counter + 1];
		program_counter = temp_address;
		cycle+=3;
	}
	else if(input == 0x6C)
	{
		temp_address = ((int)memory[program_counter + 2] * 256) + (int)memory[program_counter + 1];
		temp_address = ((address16_to_value(temp_address + 1) * 256) + address16_to_value(temp_address));
		program_counter = temp_address;
		cycle = cycle + 5;
	}
	else if(input == 0x09) // ora #$56
	{
		accumulator = accumulator | memory[program_counter + 1];
		if(accumulator == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((accumulator & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		program_counter+=2;
		cycle+=2;
	}
	else if(input == 0x29) // and #$56
	{
		accumulator = accumulator & memory[program_counter + 1];
		if(accumulator == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((accumulator & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		program_counter+=2;
		cycle+=2;
	}
	else if(input == 0x49) // eor #$56
	{
		accumulator = accumulator ^ memory[program_counter + 1];
		if(accumulator == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((accumulator & 0x80) == 0x80)
			_reg(0x80, 1);
		else
		_reg(0x80, 0);
		program_counter+=2;
		cycle+=2;
	}
	else if(input == 0xAA) // tax
	{
		x_reg = accumulator;
		if(x_reg == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((x_reg & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		program_counter+=1;
		cycle+=2;
	}
	else if(input == 0xA8)
	{
		y_reg = accumulator;
		if(y_reg == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((y_reg & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		program_counter+=1;
		cycle+=2;
	}
	else if(input == 0x8A)
	{
		accumulator = x_reg;
		if(accumulator == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((accumulator & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		program_counter+=1;
		cycle+=2;
	}
	else if(input == 0x98)
	{
		accumulator = y_reg;
		if(accumulator == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((accumulator & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		program_counter+=1;
		cycle+=2;
	}
	else if(input == 0xBA) // tsx
	{
		x_reg = stack_pointer;
		if(x_reg == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((x_reg & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		program_counter+=1;
		cycle+=2;
	}
	else if(input == 0x9A) // txs
	{
		stack_pointer = x_reg;
		program_counter+=1;
		cycle+=2;
	}
	else if(input == 0xE8) //inx
	{
		x_reg+=1;
		if(x_reg == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((x_reg & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		program_counter+=1;
		cycle+=2;
	}
	else if(input == 0xC8) //iny
	{
		y_reg+=1;
		if(y_reg == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((y_reg & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		program_counter+=1;
		cycle+=2;
	}
	else if(input == 0xCA) //dex
	{
		x_reg-=1;
		if(x_reg == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((x_reg & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		program_counter+=1;
		cycle+=2;
	}
	else if(input == 0x88) //dey
	{
		y_reg-=1;
		if(y_reg == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((y_reg & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		program_counter+=1;
		cycle+=2;
	}
	else if(input == 0x48)
	{
		memory[0x100 + stack_pointer] = accumulator;
		stack_pointer-=1;
		program_counter+=1;
		cycle+=3;
	}
	else if(input == 0x68) // pla (not ordinary pull)
	{
		stack_pointer+=1;
		accumulator = memory[0x100 + stack_pointer];
		if(accumulator == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((accumulator & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		program_counter+=1;
		cycle+=4;
	}
	else if(input == 0x08) //php
	{
		memory[0x100 + stack_pointer] = ((status_register | 0x20) | 0x10);
		stack_pointer-=1;
		program_counter+=1;
		cycle+=3;
	}
	else if(input == 0x28) // plp
	{
		stack_pointer+=1;
		status_register = (memory[0x100 + stack_pointer] & ~0x10) | 0x20;
		cycle+=4;
		program_counter+=1;
	}
	else if(input == 0x20) // jsr
	{
		memory[0x100 + stack_pointer] = (program_counter + 0x02) >> 8;
		memory[0x100 + stack_pointer - 1] = (program_counter + 0x02) & 0xFF;
		stack_pointer-=2;
		program_counter = ((int)memory[program_counter + 2] * 256) + (int)memory[program_counter + 1];
		cycle+=6;
	}
	else if(input == 0x60) // rts
	{
		program_counter = ((int)memory[0x100 + stack_pointer + 2] * 256) + ((int)memory[0x100 + stack_pointer + 1]) + 0x01;
		stack_pointer+=2;
		cycle+=6;
	}
	else if(input == 0x85) //sta zero page
	{
		memory[memory[program_counter + 1]] = accumulator;
		cycle+=3;
		program_counter+=2;
	}
	else if(input == 0x8D) // sta  #$1234
	{
		memory[((int)memory[program_counter + 2] * 256) + (int)memory[program_counter + 1]] = accumulator;
		cycle+=4;
		program_counter+=3;
	}
	else if(input == 0x86) // stx zero page
	{
		memory[memory[program_counter + 1]] = x_reg;
		cycle+=3;
		program_counter+=2;
	}
	else if(input == 0x84) // sty zero page
	{
		memory[memory[program_counter + 1]] = y_reg;
		cycle+=3;
		program_counter+=2;
	}
	else if(input == 0xAE) //ldx absolute
	{
		x_reg = memory[((int)memory[program_counter + 2] * 256) + (int)memory[program_counter + 1]];
		if(x_reg == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((x_reg & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		cycle+=4;
		program_counter+=3;
	}
	else if(input == 0xAC) // ldy absolute
	{
		y_reg = memory[((int)memory[program_counter + 2] * 256) + (int)memory[program_counter + 1]];
		if(y_reg == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((y_reg & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		cycle+=4;
		program_counter+=3;
	}
	else if(input == 0xA5) // lda zero page
	{
		accumulator = memory[memory[program_counter + 1]];
		if(accumulator == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((accumulator & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		cycle+=3;
		program_counter+=2;
	}
	else if(input == 0xA6)// ldx zero page
	{
		x_reg = memory[memory[program_counter + 1]];
		if(x_reg == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((x_reg & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		cycle+=3;
		program_counter+=2;
	}
	else if(input == 0xA4) // ldy zero page
	{
		y_reg = memory[memory[program_counter + 1]];
		if(y_reg == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((y_reg & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		cycle+=3;
		program_counter+=2;
	}
	else if(input == 0x8E) // stx absolute
	{
		memory[((int)memory[program_counter + 2] * 256 ) + (int)memory[program_counter + 1]] = x_reg;
		cycle+=4;
		program_counter+=3;
	}
	else if(input == 0x8C) // sty absolte
	{
		memory[((int)memory[program_counter + 2] * 256 ) + (int)memory[program_counter + 1]] = y_reg;
		cycle+=4;
		program_counter+=3;
	}
	else if(input == 0xBD) // lda absolute, x
	{
		temp_address = ((int)memory[program_counter + 2] * 256) + (int)memory[program_counter + 1];
		accumulator = memory[temp_address + x_reg];
		if(accumulator == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((accumulator & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		if((temp_address >> 8) == ((temp_address + x_reg) >> 8))
		cycle+=4;
		else
		cycle+=5;
		program_counter+=3;
	}
	else if(input == 0xB9) // lda absolute, y
	{
		temp_address = ((int)memory[program_counter + 2] * 256) + (int)memory[program_counter + 1];
		accumulator = memory[temp_address + y_reg];
		if(accumulator == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((accumulator & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		if((temp_address >> 8) == ((temp_address + y_reg) >> 8))
		cycle+=4;
		else
		cycle+=5;
		program_counter+=3;
	}
	else if(input == 0xBE) // ldx absolute, y
	{
		temp_address = ((int)memory[program_counter + 2] * 256) + (int)memory[program_counter + 1];
		x_reg = memory[temp_address + y_reg];
		if(x_reg == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((x_reg & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		if((temp_address >> 8) == ((temp_address + y_reg) >> 8))
		cycle+=4;
		else
		cycle+=5;
		program_counter+=3;
	}
	else if(input == 0xBC) // ldy absolute, x
	{
		temp_address = ((int)memory[program_counter + 2] * 256) + (int)memory[program_counter + 1];
		y_reg = memory[temp_address + x_reg];
		if(y_reg == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((y_reg & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		if((temp_address >> 8) == ((temp_address + x_reg) >> 8))
		cycle+=4;
		else
		cycle+=5;
		program_counter+=3;
	}
	else if(input == 0x9D) // sta absolute, x
	{
		temp_address = ((int)memory[program_counter + 2] * 256) + (int)memory[program_counter + 1];
		memory[temp_address + x_reg] = accumulator;
		cycle+=5;
		program_counter+=3;
	}
	else if(input == 0x99)
	{
		temp_address = ((int)memory[program_counter + 2] * 256) + (int)memory[program_counter + 1];
		memory[temp_address + y_reg] = accumulator;
		cycle+=5;
		program_counter+=3;
	}
	else if(input == 0x95) // sta zero page, x
	{
		memory[(memory[program_counter + 1] + x_reg)%256] = accumulator;
		cycle+=4;
		program_counter+=2;
	}
	else if(input == 0x69) // adc immediate
	{
		temp_variable = accumulator + memory[program_counter + 1] + (status_register & 0x01);
		if(((((accumulator >> 7) & 0x01) & ((memory[program_counter + 1] >> 7) & 0x01) & ~((temp_variable >> 7) & 0x01) || ~((accumulator >> 7) & 0x01) & ~((memory[program_counter + 1] >> 7) & 0x01) & ((temp_variable >> 7) & 0x01))) == 1)
			_reg(0x40, 1);
		else
			_reg(0x40, 0);
		if(temp_variable > 255) // carry bit
		{
			accumulator = temp_variable & 0xFF;
			_reg(0x01, 1);
		}
		else
		{
			accumulator = temp_variable;
			_reg(0x01, 0);
		}
		if(accumulator == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((accumulator & 0x80) == 0x80)
		{
			_reg(0x80, 1);
		}
		else
			_reg(0x80, 0);
		program_counter+=2;
		cycle+=2;
	}
	else if(input == 0x65) // adc zero page
	{
		eff_mem = memory[program_counter + 1];
		temp_variable = accumulator + memory[eff_mem] + (status_register & 0x01);
		if(((((accumulator >> 7) & 0x01) & ((memory[eff_mem] >> 7) & 0x01) & ~((temp_variable >> 7) & 0x01) || ~((accumulator >> 7) & 0x01) & ~((memory[eff_mem] >> 7) & 0x01) & ((temp_variable >> 7) & 0x01))) == 1)
			_reg(0x40, 1);
		else
			_reg(0x40, 0);
		if(temp_variable > 255) // carry bit
		{
			accumulator = temp_variable & 0xFF;
			_reg(0x01, 1);
		}
		else
		{
			accumulator = temp_variable;
			_reg(0x01, 0);
		}
		if(accumulator == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((accumulator & 0x80) == 0x80)
		{
			_reg(0x80, 1);
		}
		else
			_reg(0x80, 0);
		program_counter+=2;
		cycle+=3;
	}
	else if(input == 0x75) // adc zero page, x
	{
		eff_mem = memory[(memory[program_counter + 1] + x_reg) % 256];
		temp_variable = accumulator + eff_mem + (status_register & 0x01);
		if(((((accumulator >> 7) & 0x01) & ((eff_mem >> 7) & 0x01) & ~((temp_variable >> 7) & 0x01) || ~((accumulator >> 7) & 0x01) & ~((eff_mem >> 7) & 0x01) & ((temp_variable >> 7) & 0x01))) == 1)
			_reg(0x40, 1);
		else
			_reg(0x40, 0);
		if(temp_variable > 255) // carry bit
		{
			accumulator = temp_variable & 0xFF;
			_reg(0x01, 1);
		}
		else
		{
			accumulator = temp_variable;
			_reg(0x01, 0);
		}
		if(accumulator == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((accumulator & 0x80) == 0x80)
		{
			_reg(0x80, 1);
		}
		else
			_reg(0x80, 0);
		program_counter+=2;
		cycle+=4;
	}
	else if(input == 0x6D) // adc absolute
	{
		temp_address = (int)(memory[program_counter + 2] * 256) + (int)(memory[program_counter + 1]);
		eff_mem = memory[temp_address];
		temp_variable = accumulator + eff_mem + (status_register & 0x01);
		if(((((accumulator >> 7) & 0x01) & ((eff_mem >> 7) & 0x01) & ~((temp_variable >> 7) & 0x01) || ~((accumulator >> 7) & 0x01) & ~((eff_mem >> 7) & 0x01) & ((temp_variable >> 7) & 0x01))) == 1)
			_reg(0x40, 1);
		else
			_reg(0x40, 0);
		if(temp_variable > 255) // carry bit
		{
			accumulator = temp_variable & 0xFF;
			_reg(0x01, 1);
		}
		else
		{
			accumulator = temp_variable;
			_reg(0x01, 0);
		}
		if(accumulator == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((accumulator & 0x80) == 0x80)
		{
			_reg(0x80, 1);
		}
		else
			_reg(0x80, 0);
		program_counter+=3;
		cycle+=4;
	}
	else if(input == 0x7D) // adc absolute, x
	{
		temp_address = (int)(memory[program_counter + 2] * 256) + (int)(memory[program_counter + 1]);
		eff_mem = memory[(temp_address + x_reg) & 0xFFFF];
		temp_variable = accumulator + eff_mem + (status_register & 0x01);
		if(((((accumulator >> 7) & 0x01) & ((eff_mem >> 7) & 0x01) & ~((temp_variable >> 7) & 0x01) || ~((accumulator >> 7) & 0x01) & ~((eff_mem >> 7) & 0x01) & ((temp_variable >> 7) & 0x01))) == 1)
			_reg(0x40, 1);
		else
			_reg(0x40, 0);
		if(temp_variable > 255) // carry bit
		{
			accumulator = temp_variable & 0xFF;
			_reg(0x01, 1);
		}
		else
		{
			accumulator = temp_variable;
			_reg(0x01, 0);
		}
		if(accumulator == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((accumulator & 0x80) == 0x80)
		{
			_reg(0x80, 1);
		}
		else
			_reg(0x80, 0);
		program_counter+=3;
		if((((temp_address + x_reg) & 0xFFFF) >> 8) == ((temp_address) >> 8))	
		cycle+=4;
		else
		cycle+=5;
	}
	else if(input == 0x79) // adc absolute, y
	{
		temp_address = (int)(memory[program_counter + 2] * 256) + (int)(memory[program_counter + 1]);
		eff_mem = memory[(temp_address + y_reg) & 0xFFFF];
		temp_variable = accumulator + eff_mem + (status_register & 0x01);
		if(((((accumulator >> 7) & 0x01) & ((eff_mem >> 7) & 0x01) & ~((temp_variable >> 7) & 0x01) || ~((accumulator >> 7) & 0x01) & ~((eff_mem >> 7) & 0x01) & ((temp_variable >> 7) & 0x01))) == 1)
			_reg(0x40, 1);
		else
			_reg(0x40, 0);
		if(temp_variable > 255) // carry bit
		{
			accumulator = temp_variable & 0xFF;
			_reg(0x01, 1);
		}
		else
		{
			accumulator = temp_variable;
			_reg(0x01, 0);
		}
		if(accumulator == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((accumulator & 0x80) == 0x80)
		{
			_reg(0x80, 1);
		}
		else
			_reg(0x80, 0);
		program_counter+=3;
		if((((temp_address + y_reg) & 0xFFFF) >> 8) == ((temp_address) >> 8))	
		cycle+=4;
		else
		cycle+=5;
	}
	else if(input == 0xE9) // sbc immediate
	{
		eff_mem = memory[program_counter + 1];
		temp_variable = accumulator - eff_mem - (1 - (status_register & 0x01));
//		overflow mech by me with sop-- if(((((accumulator >> 7) & 0x01) & ((eff_mem>> 7) & 0x01) & ~((temp_variable >> 7) & 0x01) || ~((accumulator >> 7) & 0x01) & ~((eff_mem >> 7) & 0x01) & ((temp_variable >> 7) & 0x01))) == 1)
		if((((accumulator ^ eff_mem) & (accumulator ^ temp_variable)) & 0x80) != 0) // overflow logic by ai(chatgot)
			_reg(0x40, 1);
		else
			_reg(0x40, 0);
		if(temp_variable >= 0) // carry bit
			_reg(0x01, 1);
		else
			_reg(0x01, 0);
		temp_variable = temp_variable & 0xFF;
		accumulator = temp_variable;
		if(accumulator == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((accumulator & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		program_counter += 2;
		cycle += 2;
	}
	else if(input == 0xE5) // sbc zero page
	{
		eff_mem = memory[memory[program_counter + 1]];
		temp_variable = accumulator - eff_mem - (1 - (status_register & 0x01));
		if((((accumulator ^ eff_mem) & (accumulator ^ temp_variable)) & 0x80) != 0) // overflow logic by ai(chatgot)
			_reg(0x40, 1);
		else
			_reg(0x40, 0);
		if(temp_variable >= 0) // carry bit
			_reg(0x01, 1);
		else
			_reg(0x01, 0);
		temp_variable = temp_variable & 0xFF;
		accumulator = temp_variable;
		if(accumulator == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((accumulator & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		program_counter += 2;
		cycle+=3;
	}
	else if(input == 0xF5) // sbc zero page, x
	{
		eff_mem = memory[(memory[program_counter + 1] + x_reg) & 0xFF];
		temp_variable = accumulator - eff_mem - (1 - (status_register & 0x01));
		if((((accumulator ^ eff_mem) & (accumulator ^ temp_variable)) & 0x80) != 0) // overflow logic by ai(chatgot)
			_reg(0x40, 1);
		else
			_reg(0x40, 0);
		if(temp_variable >= 0) // carry bit
			_reg(0x01, 1);
		else
			_reg(0x01, 0);
		temp_variable = temp_variable & 0xFF;
		accumulator = temp_variable;
		if(accumulator == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((accumulator & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		program_counter+=2;
		cycle+=4;
	}
//	else if(input == 0xED) // sbc absolute
//	{
//		temp_address = (memory[program_counter + 2] << 8) | (memory[program_counter + 1]);
//		eff_mem = memory[temp_address];
//		temp_variable = accumulator - eff_mem - (1 - (status_register & 0x01));
//		if((((accumulator ^ eff_mem) & (accumulator ^ temp_variable)) & 0x80) != 0) // overflow logic by ai(chatgot)
//			_reg(0x40, 1);
//		else
//			_reg(0x40, 0);
//		if(temp_variable >= 0) // carry bit
//			_reg(0x01, 1);
//		else
//			_reg(0x01, 0);
//		temp_variable = temp_variable & 0xFF;
//		accumulator = temp_variable;
//		if(accumulator == 0x00)
//			_reg(0x02, 1);
//		else
//			_reg(0x02, 0);
//		if((accumulator & 0x80) == 0x80)
//			_reg(0x80, 1);
//		else
//			_reg(0x80, 0);
//		program_counter+=3;
//		cycle+=4;
//	}
	else if(input == 0xFD) // sbc absolute, x_reg
	{
		temp_address = (memory[program_counter + 2] << 8) | (memory[program_counter + 1]);
		eff_mem = memory[(temp_address + x_reg) & 0xFFFF];
		temp_variable = accumulator - eff_mem - (1 - (status_register & 0x01));
		if((((accumulator ^ eff_mem) & (accumulator ^ temp_variable)) & 0x80) != 0) // overflow logic by ai(chatgot)
			_reg(0x40, 1);
		else
			_reg(0x40, 0);
		if(temp_variable >= 0) // carry bit
			_reg(0x01, 1);
		else
			_reg(0x01, 0);
		temp_variable = temp_variable & 0xFF;
		accumulator = temp_variable;
		if(accumulator == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((accumulator & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		program_counter+=3;
	if((temp_address >> 8) == (((temp_address + x_reg) & 0xFFFF) >> 8))
		cycle+=4;
		else
		cycle+=5;
	}
	else if(input == 0xF9) // sbc absolute, y_reg
	{
		temp_address = (memory[program_counter + 2] << 8) | (memory[program_counter + 1]);
		eff_mem = memory[(temp_address + y_reg) & 0xFFFF];
		temp_variable = accumulator - eff_mem - (1 - (status_register & 0x01));
		if((((accumulator ^ eff_mem) & (accumulator ^ temp_variable)) & 0x80) != 0) // overflow logic by ai(chatgot)
			_reg(0x40, 1);
		else
			_reg(0x40, 0);
		if(temp_variable >= 0) // carry bit
			_reg(0x01, 1);
		else
			_reg(0x01, 0);
		temp_variable = temp_variable & 0xFF;
		accumulator = temp_variable;
		if(accumulator == 0x00)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		if((accumulator & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		program_counter+=3;
	if((temp_address >> 8) == (((temp_address + y_reg) & 0xFFFF) >> 8))
		cycle+=4;
		else
		cycle+=5;
	}
	else if(input == 0xEA) // nop
	{
		;
		program_counter+=1;
		cycle+=2;
	}
	else if(input == 0x18) // clc
	{
		_reg(0x01, 0);
		program_counter += 1;
		cycle += 2;
	}
	else if(input == 0x38) // sec
	{
		_reg(0x01, 1);
		program_counter += 1;
		cycle += 2;
	}
	else if(input == 0x58) // cli
	{
		_reg(0x04, 0);
		program_counter += 1;
		cycle += 2;
	}
	else if(input == 0x78) // sei
	{
		_reg(0x04, 1);
		program_counter += 1;
		cycle += 2;
	}
	else if(input == 0xB8) // clv
	{
		_reg(0x40, 0);
		program_counter += 1;
		cycle += 2;
	}
	else if(input == 0xD8) // cld
	{
		_reg(0x08, 0);
		program_counter += 1;
		cycle += 2;
	}
	else if(input == 0xF8) // sed
	{
		_reg(0x08, 1);
		program_counter += 1;
		cycle += 2;
	}
	else if(input == 0xC9) // cmp immediate
	{
		stemp_variable = accumulator - memory[program_counter + 1];
		if(stemp_variable >= 0)
			_reg(0x01, 1);
		else
			_reg(0x01, 0);
		if(stemp_variable == 0)
			_reg(0x02, 1)
		else
			_reg(0x02, 0);
		if((stemp_variable & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		program_counter += 2;
		cycle += 2;
	}
	else if(input == 0xC5) // cmp zero page
	{
		stemp_variable = accumulator - memory[memory[program_counter + 1]];
		if(stemp_variable >= 0)
			_reg(0x01, 1);
		else
			_reg(0x01, 0);
		if(stemp_variable == 0)
			_reg(0x02, 1)
		else
			_reg(0x02, 0);
		if((stemp_variable & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		program_counter += 2;
		cycle += 3;
	}
	else if(input == 0xD5) // cmp zero page, x_reg
	{
		temp_address = (memory[program_counter + 1] + x_reg) & 0xFF;
		stemp_variable = accumulator - memory[temp_address];
		if(stemp_variable >= 0)
			_reg(0x01, 1);
		else
			_reg(0x01, 0);
		if(stemp_variable == 0)
			_reg(0x02, 1)
		else
			_reg(0x02, 0);
		if((stemp_variable & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		program_counter += 2;
		cycle += 4;
	}
	else if(input == 0xCD) // cmp absolute
	{
		temp_address = (memory[program_counter + 2] << 8) | memory[program_counter + 1];
		stemp_variable = accumulator - memory[temp_address];
		if(stemp_variable >= 0)
			_reg(0x01, 1);
		else
			_reg(0x01, 0);
		if(stemp_variable == 0)
			_reg(0x02, 1)
		else
			_reg(0x02, 0);
		if((stemp_variable & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		program_counter += 3;
		cycle += 4;
	}
	else if(input == 0xDD) //cmp absolute, x_reg
	{
		temp_address = (memory[program_counter + 2] << 8) | memory[program_counter + 1];
		temp_variable = memory[(temp_address + x_reg)];
		stemp_variable = accumulator - temp_variable;
		if(stemp_variable >= 0)
			_reg(0x01, 1);
		else
			_reg(0x01, 0);
		if(stemp_variable == 0)
			_reg(0x02, 1)
		else
			_reg(0x02, 0);
		if((stemp_variable & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		program_counter += 3;
		if((((temp_address + x_reg) & 0xFFFF) >> 8) == ((temp_address) >> 8))	
		cycle+=4;
		else
		cycle+=5;
	}
	else if(input == 0xD9) //cmp abs, y_reg
	{
		temp_address = (memory[program_counter + 2] << 8) | memory[program_counter + 1];
		temp_variable = memory[(temp_address + y_reg)];
		stemp_variable = accumulator - temp_variable;
		if(stemp_variable >= 0)
			_reg(0x01, 1);
		else
			_reg(0x01, 0);
		if(stemp_variable == 0)
			_reg(0x02, 1)
		else
			_reg(0x02, 0);
		if((stemp_variable & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		program_counter += 3;
		if((((temp_address + y_reg) & 0xFFFF) >> 8) == ((temp_address) >> 8))	
		cycle+=4;
		else
		cycle+=5;
	}
	else if(input == 0xC1) // cmp indirect, x_reg
	{
		temp_address = (memory[program_counter + 1] + x_reg) & 0xFF;
		temp_address = (memory[(temp_address + 1) & 0xFF] << 8) | memory[temp_address];
		stemp_variable = accumulator - memory[temp_address];
		if(stemp_variable >= 0)
			_reg(0x01, 1);
		else
			_reg(0x01, 0);
		if(stemp_variable == 0)
			_reg(0x02, 1)
		else
			_reg(0x02, 0);
		if((stemp_variable & 0x80) == 0x80)
			_reg(0x80, 1);
		else
			_reg(0x80, 0);
		program_counter += 2;
		cycle += 6;
	}
//	else if(input == 0xD1) // cmp indirect, y_reg
//	{
//		//temp_address = (memory[temp_address + 1] + y_reg) & 0xFF;
//		temp_address = (memory[(temp_address + 1) & 0xFF] << 8) | memory[temp_address];
//		stemp_variable = accumulator - memory[temp_address];
//		if(stemp_variable >= 0)
//			_reg(0x01, 1);
//		else
//			_reg(0x01, 0);
//		if(stemp_variable == 0)
//			_reg(0x02, 1)
//		else
//			_reg(0x02, 0);
//		if((stemp_variable & 0x80) == 0x80)
//			_reg(0x80, 1);
//		else
//			_reg(0x80, 0);
//		program_counter += 2;
//		cycle += 5;
//	}
	else if(input == 0x24) //bit zero page
	{
		eff_mem = memory[program_counter + 1];
		temp_variable = accumulator & eff_mem;
		if(temp_variable == 0)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		_reg(0x80, ((eff_mem & 0x80) >> 7));
		_reg(0x40, ((eff_mem & 0x40) >> 6));
			program_counter += 2;
			cycle += 3;
	}
	else if(input == 0x2C) // bit absolute
	{
		temp_address = (memory[program_counter + 2] << 8) | memory[program_counter + 1];
		eff_mem = memory[temp_address];
		temp_variable = accumulator & eff_mem;
		if(temp_variable == 0)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		_reg(0x80, ((eff_mem & 0x80) >> 7));
		_reg(0x40, ((eff_mem & 0x40) >> 6));
		program_counter += 3;
		cycle += 4;
	}
	else if(input == 0xE0) // cpx immediate
	{
		eff_mem = memory[program_counter + 1];
		stemp_variable = x_reg - eff_mem;
		if(stemp_variable >= 0)
			_reg(0x01, 1);
		else
			_reg(0x01, 0);
		if(stemp_variable == 0)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		_reg(0x80, (stemp_variable >> 7) & 0x01);
		program_counter += 2;
		cycle += 2;
	}
	else if(input == 0xE4) // cpx zero page
	{
		eff_mem = memory[memory[program_counter + 1]];
		stemp_variable = x_reg - eff_mem;
		if(stemp_variable >= 0)
			_reg(0x01, 1);
		else
			_reg(0x01, 0);
		if(stemp_variable == 0)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		_reg(0x80, (stemp_variable >> 7) & 0x01);
		program_counter += 2;
		cycle += 3;
	}
	else if(input == 0xEC) // cpx absolute
	{
		temp_address = (memory[program_counter + 2] << 8) | memory[program_counter + 1];
		eff_mem = memory[temp_address];
		stemp_variable = x_reg - eff_mem;
		if(stemp_variable >= 0)
			_reg(0x01, 1);
		else
			_reg(0x01, 0);
		if(stemp_variable == 0)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		_reg(0x80, (stemp_variable >> 7) & 0x01);
		program_counter += 3;
		cycle += 4;
	}
	else if(input == 0xC0) // cpy immediate
	{
		eff_mem = memory[program_counter + 1];
		stemp_variable = y_reg - eff_mem;
		if(stemp_variable >= 0)
			_reg(0x01, 1);
		else
			_reg(0x01, 0);
		if(stemp_variable == 0)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		_reg(0x80, (stemp_variable >> 7) & 0x01);
		program_counter += 2;
		cycle += 2;
	}
	else if(input == 0xC4) // cpy zero page
	{
		eff_mem = memory[memory[program_counter + 1]];
		stemp_variable = y_reg - eff_mem;
		if(stemp_variable >= 0)
			_reg(0x01, 1);
		else
			_reg(0x01, 0);
		if(stemp_variable == 0)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		_reg(0x80, (stemp_variable >> 7) & 0x01);
		program_counter += 2;
		cycle += 3;
	}
	else if(input == 0xCC) // cpy absolute
	{
		temp_address = (memory[program_counter + 2] << 8) | memory[program_counter + 1];
		eff_mem = memory[temp_address];
		stemp_variable = y_reg - eff_mem;
		if(stemp_variable >= 0)
			_reg(0x01, 1);
		else
			_reg(0x01, 0);
		if(stemp_variable == 0)
			_reg(0x02, 1);
		else
			_reg(0x02, 0);
		_reg(0x80, (stemp_variable >> 7) & 0x01);
		program_counter += 3;
		cycle += 4;
	}
	else if(input == 0xB6) // ldx zero page, y_reg
	{
		eff_mem = (memory[program_counter + 1] + y_reg) & 0xFF;
		x_reg = memory[eff_mem];
			_reg(0x02, !x_reg);
			_reg(0x80, x_reg >> 7);
		program_counter += 2;
		cycle += 4;
	}
	else if(input == 0xB4)
	{
		eff_mem = (memory[program_counter + 1] + x_reg) & 0xFF;
		y_reg = memory[eff_mem];
			_reg(0x02, !y_reg);
			_reg(0x80, y_reg >> 7);
		program_counter += 2;
		cycle += 4;
	}
	else
	program_counter+=1;
}
//uint8_t 2scomplement(uint8_t input)
//{
//	~input + 0x01;
//}
void _reg(uint8_t mask, bool sr_switch) // sr_switch = 1 >>  
{
if((status_register & mask) == 0x00)
{
if(sr_switch == 1)
	status_register = status_register ^ mask;
else
	status_register = status_register & (~mask);
}
else
{
	if(sr_switch == 0)
	status_register = status_register & (~mask);
}
}
uint8_t address8_to_value(uint8_t input) // only for zero paged addresses
{
	return memory[input];
}
uint8_t address16_to_value(uint16_t input)
{
	return memory[input];
}
void reset_vector()
{
	reset_vector_address = ((int)memory[0xFFFD] * 256) + (int)memory[0xFFFC];
}
void read_from_rom()
{
	int result = 0, i = 0;
	FILE *file_pointer;
	file_pointer = fopen("rom1.bin", "rb");
	if(file_pointer == NULL)
	{
		printf("Error in Opening the File!!\n");
	}
	else{
	do
	{
	result = fread(&memory[i + reset_vector_address], 1, 1, file_pointer);
	i++;
	}
	while(result == 1);
	byte_count = i - 1;
	}
}
int main()
{
	memory[0xFFFC] = 0x00;
	memory[0xFFFD] = 0x80;
	reset_vector();
	// for preparing the code in the memory(simulating)
//	for(int i = reset_vector_address; i < reset_vector_address + byte_count; i++)
//	{
//		memory[i] = input_code[i - reset_vector_address];
//		cout << (int)memory[i] << endl;
//	}
	read_from_rom();
	program_counter = reset_vector_address;
	while(program_counter < 0xFFFF)
	{
		opcode_parser(memory[program_counter]);
		printf("A:  %02X\n", accumulator);
		printf("X:  %02X\n", x_reg);
		printf("Y:  %02X\n", y_reg);
		printf("PC: %04X\n", program_counter);
		//printf("P:  %02X\n");
		printf("SP: %02X\n", stack_pointer);
		printf("Cycle: %d\n", cycle);
		printf("StatusP: ");
		for (int i = 7; i > -1; i-- )
		printf("%d", (status_register >> i) & 1);
		printf("\n\n");
	}
	return 0;
}