#include "sm2.h"

#define asm_modadd
#define asm_modsub
#define asm_sub

#define ADD_MOD 0
//1 asm 0 z
#define SUB_MOD 0
//1 asm 0 z

#ifndef asm_sub
void sub_carry_h(small a[], const small b[]) {
	small carry = 0;
	unsigned i;
	for (i = 0; i<S; i++) {
		if ((big)a[i] >= (big)b[i] + (big)carry) {
			a[i] -= carry + b[i];
			carry = 0;
		}
		else {
			a[i] = a[i] - carry + (_complement - b[i] + 1);
			carry = 1;
		}
	}
}
#endif

#ifdef asm_sub
__asm void sub_carry_h(void * x1,void * x2){
				PUSH {R4-R11,LR};
				LDMIA R0,{R4-R11};
				
				LDR R3,[R1];
				SUBS R4,R4,R3;
		
				LDR R3,[R1,#0x4];
				SBCS R5,R5,R3;
		
				LDR R3,[R1,#0x8];
				SBCS R6,R6,R3;
		
				LDR R3,[R1,#0xC];
				SBCS R7,R7,R3;
		
				LDR R3,[R1,#0x10];
				SBCS R8,R8,R3;
		
				LDR R3,[R1,#0x14];
				SBCS R9,R9,R3;
		
				LDR R3,[R1,#0x18];
				SBCS R10,R10,R3;
		
				LDR R3,[R1,#0x1c];
				SBC R11,R11,R3;
				STMIA R0,{R4-R11};
				POP {R4-R11,PC};
}
#endif

//void sub_carry_h(small a[], const small b[], const unsigned s) {
//	if(SUB_MOD){
//		sub_carry_h2((unsigned int)a,(unsigned int)b);
//	}
//	else{
//		sub_carry_h1(a,b,s);
//	}	
//}

#ifndef asm_modadd
void modadd(small t[S], const small d[S], const P_field *P_FIELD) {
	small T[S];
	small carry = 0;
	unsigned i;
	memcpy(T,d,sizeof(small)*S);
	for (i = 0; i<S; i++) {
		t[i] = T[i] + t[i] + carry;
		if (t[i]<T[i] || (carry&&t[i] == T[i])) {
			carry = 1;
		}
		else {
			carry = 0;
		}
	}
	//int carry = add_h(t, T, S);
	if (carry || cmp(t, S, P_FIELD->_P, S) == 1) {
		carry=0;
		for (i = 0; i<S; i++) {
			if ((big)t[i] >= (big)P_FIELD->_P[i] + (big)carry) {
				t[i] -= carry + P_FIELD->_P[i];
				carry = 0;
			}
			else {
				t[i] = t[i] - carry + (_complement - P_FIELD->_P[i] + 1);
				carry = 1;
			}
		}
		//sub_carry_h(t, P_FIELD->_P, S);
	}
}

void moddbl(small t[S], small r[S], const P_field *P_FIELD){
	modadd(t,t,P_FIELD);
	memcpy(r,t,32);
}
#endif

#ifdef asm_modadd
__asm void modadd(void* x1,void* x2,const P_field * x3){
				PUSH {R4-R11,LR};
				//PUSH {R8};
				MOV R3,R0;
				LDMIA R3,{R4-R11};
		
				LDR R3,[R1];
				ADDS R4,R4,R3;
		
				LDR R3,[R1,#0x4];
				ADCS R5,R5,R3;
		
				LDR R3,[R1,#0x8];
				ADCS R6,R6,R3;
		
				LDR R3,[R1,#0xC];
				ADCS R7,R7,R3;
		
				LDR R3,[R1,#0x10];
				ADCS R8,R8,R3;
		
				LDR R3,[R1,#0x14];
				ADCS R9,R9,R3;
		
				LDR R3,[R1,#0x18];
				ADCS R10,R10,R3;
		
				LDR R3,[R1,#0x1c];
				ADCS R11,R11,R3;
		
				BCS PART3;
		//--------------------------------------比较后判断约
				LDR R3,[R2,#0x1c];
				CMP R11,R3;
				BCC PART2;
				BHI PART3;
				LDR R3,[R2,#0x18];
				CMP R10,R3;
				BCC PART2;
				BHI PART3;
				LDR R3,[R2,#0x14];
				CMP R9,R3;
				BCC PART2;
				BHI PART3;
				LDR R3,[R2,#0x10];
				CMP R8,R3;
				BCC PART2;
				BHI PART3;
				LDR R3,[R2,#0xC];
				CMP R7,R3;
				BCC PART2;
				BHI PART3;
				LDR R3,[R2,#0x8];
				CMP R6,R3;
				BCC PART2;
				BHI PART3;
				LDR R3,[R2,#0x4];
				CMP R5,R3;
				BCC PART2;
				BHI PART3;
				LDR R3,[R2];
				CMP R4,R3;
				BCC PART2;
				
		//--------------------------------约		
PART3	
				LDR R3,[R2];
				SUBS R4,R4,R3;
		
				LDR R3,[R2,#0x4];
				SBCS R5,R5,R3;
		
				LDR R3,[R2,#0x8];
				SBCS R6,R6,R3;
		
				LDR R3,[R2,#0xC];
				SBCS R7,R7,R3;
		
				LDR R3,[R2,#0x10];
				SBCS R8,R8,R3;
		
				LDR R3,[R2,#0x14];
				SBCS R9,R9,R3;
		
				LDR R3,[R2,#0x18];
				SBCS R10,R10,R3;
		
				LDR R3,[R2,#0x1c];
				SBC R11,R11,R3;
				B PART2;

PART2
				MOV R3,R0;
				STMIA R3,{R4-R11};
				//POP {R8};
				POP {R4-R11,PC};
}

__asm void moddbl(void* x1, void* x2,const P_field * x3){
				PUSH {R4-R11,LR};
				LDMIA R0,{R4-R11};
				
				ADDS R4,R4,R4;		
				ADCS R5,R5,R5;		
				ADCS R6,R6,R6;		
				ADCS R7,R7,R7;		
				ADCS R8,R8,R8;		
				ADCS R9,R9,R9;					
				ADCS R10,R10,R10;
				ADCS R11,R11,R11;
		
				BCS PAR3;
		//--------------------------------------??????
				LDR R3,[R2,#0x1c];
				CMP R11,R3;
				BCC PAR2;
				BHI PAR3;
				LDR R3,[R2,#0x18];
				CMP R10,R3;
				BCC PAR2;
				BHI PAR3;
				LDR R3,[R2,#0x14];
				CMP R9,R3;
				BCC PAR2;
				BHI PAR3;
				LDR R3,[R2,#0x10];
				CMP R8,R3;
				BCC PAR2;
				BHI PAR3;
				LDR R3,[R2,#0xC];
				CMP R7,R3;
				BCC PAR2;
				BHI PAR3;
				LDR R3,[R2,#0x8];
				CMP R6,R3;
				BCC PAR2;
				BHI PAR3;
				LDR R3,[R2,#0x4];
				CMP R5,R3;
				BCC PAR2;
				BHI PAR3;
				LDR R3,[R2];
				CMP R4,R3;
				BCC PAR2;
				
		//--------------------------------?		
PAR3	
				LDR R3,[R2];
				SUBS R4,R4,R3;
		
				LDR R3,[R2,#0x4];
				SBCS R5,R5,R3;
		
				LDR R3,[R2,#0x8];
				SBCS R6,R6,R3;
		
				LDR R3,[R2,#0xC];
				SBCS R7,R7,R3;
		
				LDR R3,[R2,#0x10];
				SBCS R8,R8,R3;
		
				LDR R3,[R2,#0x14];
				SBCS R9,R9,R3;
		
				LDR R3,[R2,#0x18];
				SBCS R10,R10,R3;
		
				LDR R3,[R2,#0x1c];
				SBC R11,R11,R3;
				B PAR2;

PAR2
				STMIA R1,{R4-R11};
				//POP {R8};
				POP {R4-R11,PC};
}

#endif

//void modadd(small t[S], const small T[S], const P_field *P_FIELD) {
//	if(ADD_MOD){
//		modadd2((unsigned int)t,(unsigned int)T,(unsigned int)P_FIELD);
//	}
//	else{
//		modadd1(t,T,P_FIELD);
//	}
//}
#ifdef asm_modsub
__asm void modsub(unsigned int x1,unsigned int x2,unsigned int x3){
				PUSH {R4-R11,LR};
				LDMIA R0,{R4-R11};
				
				LDR R3,[R1];
				SUBS R4,R4,R3;		
				LDR R3,[R1,#0x4];
				SBCS R5,R5,R3;	
				LDR R3,[R1,#0x8];
				SBCS R6,R6,R3;		
				LDR R3,[R1,#0xC];
				SBCS R7,R7,R3;		
				LDR R3,[R1,#0x10];
				SBCS R8,R8,R3;		
				LDR R3,[R1,#0x14];
				SBCS R9,R9,R3;		
				LDR R3,[R1,#0x18];
				SBCS R10,R10,R3;		
				LDR R3,[R1,#0x1c];
				SBCS R11,R11,R3;
				
				BCS PART55
//								
				LDR R3,[R2];
				ADDS R4,R4,R3
				LDR R3,[R2,#0x4]
				ADCS R5,R5,R3
				LDR R3,[R2,#0x8]
				ADCS R6,R6,R3
				LDR R3,[R2,#0xC]
				ADCS R7,R7,R3
				LDR R3,[R2,#0x10]
				ADCS R8,R8,R3
				LDR R3,[R2,#0x14]
				ADCS R9,R9,R3
				LDR R3,[R2,#0x18]
				ADCS R10,R10,R3
				LDR R3,[R2,#0x1C]
				ADCS R11,R11,R3
PART55				
				STMIA R0,{R4-R11};
				POP {R4-R11,PC};
}

#endif

#ifndef asm_modsub
void modsub(small a[S], small b[S],const P_field *P_FIELD) {
	small temp[S];
	memcpy(temp, P_FIELD->_P, S * sizeof(small));
	sub_carry_h(temp, b);
	modadd(a, temp, P_FIELD);
}
#endif
