#include "sm2.h"

#ifndef SPEEDSM2
#define ml_cios
#endif

#ifdef SPEEDSM2
#define mt_cios
#endif

void multiply_h(const small a[], const small b[], small c[]) {
	union Big cs;
	unsigned i,j;
	for (i = 0; i<S; i++) {
		cs._small.u = 0;
		for (j = 0; j<S; j++) {
			cs._big = (big)c[i + j] + (big)a[j] * (big)b[i] + (big)cs._small.u;
			c[i + j] = cs._small.l;
		}
		c[i + S] = cs._small.u;
	}
}

__asm void lshift_2s(unsigned int x1){
				PUSH {R4-R12,LR};
				ADD R3,R0,#0x20;
				LDMIA R3,{R4-R11};
				
				LSLS R10,R10,#1;
				ADC R11,#0;
				LSLS R9,R9,#1;
				ADC R10,#0;
				LSLS R8,R8,#1;
				ADC R9,#0;
				LSLS R7,R7,#1;
				ADC R8,#0;
				LSLS R6,R6,#1;
				ADC R7,#0;
				LSLS R5,R5,#1;
				ADC R6,#0;
				LSLS R4,R4,#1;
				ADC R5,#0;
				
				LDR R2,[R0,#0x1c];
				LSLS R2,R2,#1;
				ADC R4,#0;
				STMIA R3,{R4-R11};
				LDMIA R0,{R4-R10};
				
				MOV R11,R2
				LSLS R10,R10,#1;
				ADC R11,#0;
				LSLS R9,R9,#1;
				ADC R10,#0;
				LSLS R8,R8,#1;
				ADC R9,#0;
				LSLS R7,R7,#1;
				ADC R8,#0;
				LSLS R6,R6,#1;
				ADC R7,#0;
				LSLS R5,R5,#1;
				ADC R6,#0;
				LSLS R4,R4,#1;
				ADC R5,#0;
				STMIA R0,{R4-R11};
				
				POP {R4-R12,PC};
}

__asm void add2s(unsigned int x1,unsigned int x2){
				PUSH {R4-R12,LR};
				LDMIA R0,{R4-R11};
				LDR R2,[R1];
				ADDS R4,R4,R2;
				LDR R2,[R1,#0x4];
				ADCS R5,R5,R2;
				LDR R2,[R1,#0x8];
				ADCS R6,R6,R2;
				LDR R2,[R1,#0xc];
				ADCS R7,R7,R2;
				LDR R2,[R1,#0x10];
				ADCS R8,R8,R2;
				LDR R2,[R1,#0x14];
				ADCS R9,R9,R2;
				LDR R2,[R1,#0x18];
				ADCS R10,R10,R2;
				LDR R2,[R1,#0x1c];
				ADCS R11,R11,R2;
				
				STMIA R0,{R4-R11};
				ADD R3,R0,#0x20;
				LDMIA R3,{R4-R11};
				
				LDR R2,[R1,#0x20];
				ADCS R4,R4,R2;
				LDR R2,[R1,#0x24];
				ADCS R5,R5,R2;
				LDR R2,[R1,#0x28];
				ADCS R6,R6,R2;
				LDR R2,[R1,#0x2c];
				ADCS R7,R7,R2;
				LDR R2,[R1,#0x30];
				ADCS R8,R8,R2;
				LDR R2,[R1,#0x34];
				ADCS R9,R9,R2;
				LDR R2,[R1,#0x38];
				ADCS R10,R10,R2;
				LDR R2,[R1,#0x3c];
				ADC R11,R11,R2;
				STMIA R3,{R4-R11};
				
				POP {R4-R12,PC};			
}

void multiply_sq(const small a[], small b[]) {
	union Big cs;
	unsigned i,j;
	small c[2*S]={0};
	for(i=0;i<S;i++){
		cs._big=(big)a[i]*(big)a[i];
		b[2*i]=cs._small.l;
		b[2*i+1]=cs._small.u;
	}
	
	for (i = 0; i<S-1; i++) {
		cs._small.u = 0;
//		unsigned j;
		for (j = i+1; j<S; j++) {
			cs._big = (big)c[i + j] + (big)a[j] * (big)a[i] + (big)cs._small.u;
			c[i + j] = cs._small.l;
		}
		c[i + S] = cs._small.u;
	}
	
	lshift_2s((unsigned int)c);
	add2s((unsigned int)b,(unsigned int)c);
}

void modmul_n(const small x[S], const small y[S], small z[S], const P_field *P_FIELD) {//CIOS
	small t_2S[10] = { 0 };
	small tx[S] = { 0 };
	union Big cs;
	unsigned i,j,m;
	//carry=0;
	for(i=0;i<S;i++){
		cs._small.u=0;
		for(j=0;j<S;j++){
			cs._big = (big)t_2S[j] + (big)x[j] * (big)P_FIELD->_R2_MOD_P[i] + (big)cs._small.u;
			t_2S[j] = cs._small.l;
		}
		cs._big=(big)t_2S[S]+(big)cs._small.u;
		t_2S[S]=cs._small.l;
		t_2S[S+1]=cs._small.u;
		cs._small.u=0;
		m=t_2S[0]*P_FIELD->n0;
		cs._big=(big)t_2S[0]+(big)m*(big)P_FIELD->_P[0];
		for(j=1;j<S;j++){
			cs._big=(big)t_2S[j]+(big)m*(big)P_FIELD->_P[j]+(big)cs._small.u;
			t_2S[j-1]=cs._small.l;
		}
		cs._big=(big)t_2S[S]+(big)cs._small.u;
		t_2S[S-1]=cs._small.l;
		t_2S[S]=t_2S[S+1]+cs._small.u;
	}

	memcpy(tx,t_2S,sizeof(small)*S);
	
	if (t_2S[8] || cmp(tx, S, P_FIELD->_P, S)>0) {
		sub_carry_h(tx, P_FIELD->_P);
	}
	//reduce(t_2S, tx, P_FIELD);
	memset(t_2S, 0, sizeof(small) * 10);
	
	//carry=0;
	for(i=0;i<S;i++){
		cs._small.u=0;
		for(j=0;j<S;j++){
			cs._big = (big)t_2S[j] + (big)tx[j] * (big)y[i] + (big)cs._small.u;
			t_2S[j] = cs._small.l;
		}
		cs._big=(big)t_2S[S]+(big)cs._small.u;
		t_2S[S]=cs._small.l;
		t_2S[S+1]=cs._small.u;
		cs._small.u=0;
		m=t_2S[0]*P_FIELD->n0;
		cs._big=(big)t_2S[0]+(big)m*(big)P_FIELD->_P[0];
		for(j=1;j<S;j++){
			cs._big=(big)t_2S[j]+(big)m*(big)P_FIELD->_P[j]+(big)cs._small.u;
			t_2S[j-1]=cs._small.l;
		}
		cs._big=(big)t_2S[S]+(big)cs._small.u;
		t_2S[S-1]=cs._small.l;
		t_2S[S]=t_2S[S+1]+cs._small.u;
	}

	memcpy(z,t_2S,sizeof(small)*S);
	
	if (t_2S[8] || cmp(z, S, P_FIELD->_P, S)>0) {
		sub_carry_h(z, P_FIELD->_P);
	}
}

#ifdef ml_mont
void reduce(small T[2 * S], small t[S], const P_field *P_FIELD) {
//	int ii;
	small m[2 * S] = { 0 };
	small tt[2 * S] = { 0 };
	small carry = 0;
	unsigned i = 0;

	multiply_h(T, P_FIELD->_P_, m);

	//for (ii = S; ii<2 * S; ii++) {
	//	m[ii] = 0;
	//}
	//memset()

	multiply_h(m, P_FIELD->_P, tt);
	//if(tt[7]+T[7])
	for (; i<2 * S; i++) {
		tt[i] = T[i] + tt[i] + carry;
		if (tt[i]<T[i] || (carry&&tt[i] == T[i])) {
			carry = 1;
		}
		else {
			carry = 0;
		}
	}

	for (i = 0; i<S; i++) {
		t[i] = tt[i + S];
	}

	if (carry || cmp(t, S, P_FIELD->_P, S)>0) {
		sub_carry_h(t, P_FIELD->_P);
	}
}

void modmul(const small x[S], const small y[S], small z[S], const P_field *P_FIELD) {
	small t_2S[2 * S] = { 0 };
	small tx[S] = { 0 };
	//small ty[S] = { 0 };
	multiply_h(x, P_FIELD->_R2_MOD_P, t_2S);
	reduce(t_2S, tx, P_FIELD);
	memset(t_2S, 0, sizeof(small) * 2 * S);
	multiply_h(tx, y, t_2S);
	reduce(t_2S, z, P_FIELD);	
}
#endif

#ifdef mt_mont
void reduce(small T[2 * S], small t[S], const P_field *P_FIELD) {
//	int ii;
	small m[2 * S] = { 0 };
	small tt[2 * S] = { 0 };
	small carry = 0;
	unsigned i = 0;

	multiply_h(T, P_FIELD->_P_, m);

	//for (ii = S; ii<2 * S; ii++) {
	//	m[ii] = 0;
	//}
	//memset()

	multiply_h(m, P_FIELD->_P, tt);
	//if(tt[7]+T[7])
	for (; i<2 * S; i++) {
		tt[i] = T[i] + tt[i] + carry;
		if (tt[i]<T[i] || (carry&&tt[i] == T[i])) {
			carry = 1;
		}
		else {
			carry = 0;
		}
	}

	for (i = 0; i<S; i++) {
		t[i] = tt[i + S];
	}

	if (carry || cmp(t, S, P_FIELD->_P, S)>0) {
		sub_carry_h(t, P_FIELD->_P);
	}
}

void modmul(const small x[S], const small y[S], small z[S], const P_field *P_FIELD) {
	small t_2S[2 * S] = { 0 };
	multiply_h(x, y, t_2S);
	reduce(t_2S, z, P_FIELD);
}

#endif

#ifdef ml_sos
void modmul(const small x[S], const small y[S], small z[S], const P_field *P_FIELD) {//SOS
	small t_2S[2 * S] = { 0 };
	small tx[S] = { 0 };
	union Big cs;
	unsigned i,j,m,carry;
	carry=0;
	for (i = 0; i<S; i++) {
		cs._small.u = 0;
//		unsigned j;
		for (j = 0; j<S; j++) {
			cs._big = (big)t_2S[i + j] + (big)x[j] * (big)P_FIELD->_R2_MOD_P[i] + (big)cs._small.u;
			t_2S[i + j] = cs._small.l;
		}
		t_2S[i + S] = cs._small.u;
	}
	//small ty[S] = { 0 };
	//multiply_h(x, P_FIELD->_R2_MOD_P, t_2S);
	for(i=0;i<S;i++){
		cs._small.u=0;
		m=t_2S[i]*P_FIELD->n0;
		for(j=0;j<S;j++){
			cs._big=(big)t_2S[i+j]+(big)m*(big)P_FIELD->_P[j]+(big)cs._small.u;
			t_2S[i+j]=cs._small.l;
		}
		//ADD
		t_2S[i+S]=t_2S[i+S]+cs._small.u+carry;
		if (t_2S[i+S]<cs._small.u || (carry&&t_2S[i+S] == cs._small.u)) {
			carry = 1;
		}
		else {
			carry = 0;
		}
	}
	for (i = 0; i<S; i++) {
		tx[i] = t_2S[i + S];
	}

	if (carry || cmp(tx, S, P_FIELD->_P, S)>0) {
		sub_carry_h(tx, P_FIELD->_P);
	}
	//reduce(t_2S, tx, P_FIELD);
	memset(t_2S, 0, sizeof(small) * 2 * S);
	
	carry=0;
	for (i = 0; i<S; i++) {
		cs._small.u = 0;
		for (j = 0; j<S; j++) {
			cs._big = (big)t_2S[i + j] + (big)tx[j] * (big)y[i] + (big)cs._small.u;
			t_2S[i + j] = cs._small.l;
		}
		t_2S[i + S] = cs._small.u;
	}
	for(i=0;i<S;i++){
		cs._small.u=0;
		m=t_2S[i]*P_FIELD->n0;
		for(j=0;j<S;j++){
			cs._big=(big)t_2S[i+j]+(big)m*(big)P_FIELD->_P[j]+(big)cs._small.u;
			t_2S[i+j]=cs._small.l;
		}
		//ADD
		t_2S[i+S]=t_2S[i+S]+cs._small.u+carry;
		if (t_2S[i+S]<cs._small.u || (carry&&t_2S[i+S] == cs._small.u)) {
			carry = 1;
		}
		else {
			carry = 0;
		}
	}
	for (i = 0; i<S; i++) {
		z[i] = t_2S[i + S];
	}

	if (carry || cmp(z, S, P_FIELD->_P, S)>0) {
		sub_carry_h(z, P_FIELD->_P);
	}
	//multiply_h(tx, y, t_2S);
	//reduce(t_2S, z, P_FIELD);	
}
#endif

#ifdef ml_cios
void modmul(const small x[S], const small y[S], small z[S], const P_field *P_FIELD) {//CIOS
	small t_2S[10] = { 0 };
	small tx[S] = { 0 };
	union Big cs;
	unsigned i,j,m;
	//carry=0;
	for(i=0;i<S;i++){
		cs._small.u=0;
		for(j=0;j<S;j++){
			cs._big = (big)t_2S[j] + (big)x[j] * (big)P_FIELD->_R2_MOD_P[i] + (big)cs._small.u;
			t_2S[j] = cs._small.l;
		}
		cs._big=(big)t_2S[S]+(big)cs._small.u;
		t_2S[S]=cs._small.l;
		t_2S[S+1]=cs._small.u;
		cs._small.u=0;
		m=t_2S[0]*P_FIELD->n0;
		cs._big=(big)t_2S[0]+(big)m*(big)P_FIELD->_P[0];
		for(j=1;j<S;j++){
			cs._big=(big)t_2S[j]+(big)m*(big)P_FIELD->_P[j]+(big)cs._small.u;
			t_2S[j-1]=cs._small.l;
		}
		cs._big=(big)t_2S[S]+(big)cs._small.u;
		t_2S[S-1]=cs._small.l;
		t_2S[S]=t_2S[S+1]+cs._small.u;
	}

	memcpy(tx,t_2S,sizeof(small)*S);
	
	if (t_2S[8] || cmp(tx, S, P_FIELD->_P, S)>0) {
		sub_carry_h(tx, P_FIELD->_P);
	}
	//reduce(t_2S, tx, P_FIELD);
	memset(t_2S, 0, sizeof(small) * 10);
	
	//carry=0;
	for(i=0;i<S;i++){
		cs._small.u=0;
		for(j=0;j<S;j++){
			cs._big = (big)t_2S[j] + (big)tx[j] * (big)y[i] + (big)cs._small.u;
			t_2S[j] = cs._small.l;
		}
		cs._big=(big)t_2S[S]+(big)cs._small.u;
		t_2S[S]=cs._small.l;
		t_2S[S+1]=cs._small.u;
		cs._small.u=0;
		m=t_2S[0]*P_FIELD->n0;
		cs._big=(big)t_2S[0]+(big)m*(big)P_FIELD->_P[0];
		for(j=1;j<S;j++){
			cs._big=(big)t_2S[j]+(big)m*(big)P_FIELD->_P[j]+(big)cs._small.u;
			t_2S[j-1]=cs._small.l;
		}
		cs._big=(big)t_2S[S]+(big)cs._small.u;
		t_2S[S-1]=cs._small.l;
		t_2S[S]=t_2S[S+1]+cs._small.u;
	}

	memcpy(z,t_2S,sizeof(small)*S);
	
	if (t_2S[8] || cmp(z, S, P_FIELD->_P, S)>0) {
		sub_carry_h(z, P_FIELD->_P);
	}
#if 0
	dump_mem(z,S,"mul res");
#endif
}
#endif

#ifdef mt_cios
#if 0
void modmul(const small x[S], const small y[S], small z[S], const P_field *P_FIELD) {//CIOS
	small t_2S[10] = { 0 };
	small tx[S] = { 0 };
	union Big cs;
	unsigned i,j,m;
	//carry=0;
	for(i=0;i<S;i++){
		cs._small.u=0;
		for(j=0;j<S;j++){
			cs._big = (big)t_2S[j] + (big)x[j] * (big)y[i] + (big)cs._small.u;
			t_2S[j] = cs._small.l;
		}
		cs._big=(big)t_2S[S]+(big)cs._small.u;
		t_2S[S]=cs._small.l;
		t_2S[S+1]=cs._small.u;
		//dump_mem(t_2S,S+2,"t2s1");
		cs._small.u=0;
		m=t_2S[0];//*P_FIELD->n0;
		cs._big=(big)t_2S[0]+(big)m*(big)P_FIELD->_P[0];
		for(j=1;j<S;j++){
			cs._big=(big)t_2S[j]+(big)m*(big)P_FIELD->_P[j]+(big)cs._small.u;
			t_2S[j-1]=cs._small.l;
		}
		cs._big=(big)t_2S[S]+(big)cs._small.u;
		t_2S[S-1]=cs._small.l;
		t_2S[S]=t_2S[S+1]+cs._small.u;
		//dump_mem(t_2S,S+1,"t2s2");
	}

	memcpy(z,t_2S,sizeof(small)*S);
	
	if (t_2S[8] || cmp(z, S, P_FIELD->_P, S)>0) {
		sub_carry_h(z, P_FIELD->_P);
		//t_2S[8]=0;
	}
#if 0
	mttopr(z,P_FIELD);
	dump_mem(z,S,"mul res");
	prtomt(z,P_FIELD);
#endif
}
#endif

#endif

#ifdef ml_fios
void modmul(const small x[S], const small y[S], small z[S], const P_field *P_FIELD) {//FIOS
	small t_2S[10] = { 0 };
	small tx[S] = { 0 };
	union Big cs;
	unsigned i,j,m,carry;
	carry=0;
	for (i = 0; i<S; i++) {
		cs._big = (big)t_2S[0] + (big)x[0] * (big)P_FIELD->_R2_MOD_P[i];
		t_2S[1] = t_2S[1] +cs._small.u;
		if (t_2S[1]<cs._small.u) {
			t_2S[2]++;
			if(!t_2S[2])t_2S[3]++;
		}
		m=cs._small.l*P_FIELD->n0;
		cs._big=(big)cs._small.l+(big)m*(big)P_FIELD->_P[0];
		for (j = 1; j<S; j++) {
			cs._big = (big)t_2S[j] + (big)x[j] * (big)P_FIELD->_R2_MOD_P[i] + (big)cs._small.u;
			//add
			t_2S[j+1]=t_2S[j+1]+cs._small.u+carry;
			if (t_2S[j+1]<cs._small.u || (carry&&t_2S[j+1] == cs._small.u)) {
				carry = 1;
			}
			else {
				carry = 0;
			}
			if(j==S-1&&carry)t_2S[j+2]++;
			cs._big = (big)cs._small.l +(big)m * (big)P_FIELD->_P[j];
			t_2S[j-1]=cs._small.l;
		}
		cs._big=(big)t_2S[S]+cs._small.u;
		t_2S[S-1]=cs._small.l;
		t_2S[S]=t_2S[S+1]+cs._small.u;
		t_2S[S+1]=0;
	}
	memcpy(tx,t_2S,sizeof(small)*S);
	
	if (t_2S[8] || cmp(tx, S, P_FIELD->_P, S)>0) {
		sub_carry_h(tx, P_FIELD->_P);
	}
	//reduce(t_2S, tx, P_FIELD);
	memset(t_2S, 0, sizeof(small) * 10);
	
	carry=0;
	for (i = 0; i<S; i++) {
		cs._big = (big)t_2S[0] + (big)tx[0] * (big)y[i];
		t_2S[1] = t_2S[1] +cs._small.u;
		if (t_2S[1]<cs._small.u) {
			t_2S[2]++;
			if(!t_2S[2])t_2S[3]++;
		}
		m=cs._small.l*P_FIELD->n0;
		cs._big=(big)cs._small.l+(big)m*(big)P_FIELD->_P[0];
		for (j = 1; j<S; j++) {
			cs._big = (big)t_2S[j] + (big)tx[j] * (big)y[i] + (big)cs._small.u;
			//add
			t_2S[j+1]=t_2S[j+1]+cs._small.u+carry;
			if (t_2S[j+1]<cs._small.u || (carry&&t_2S[j+1] == cs._small.u)) {
				carry = 1;
			}
			else {
				carry = 0;
			}
			if(j==S-1&&carry)t_2S[j+2]++;
			cs._big = (big)cs._small.l +(big)m * (big)P_FIELD->_P[j];
			t_2S[j-1]=cs._small.l;
		}
		cs._big=(big)t_2S[S]+cs._small.u;
		t_2S[S-1]=cs._small.l;
		t_2S[S]=t_2S[S+1]+cs._small.u;
		t_2S[S+1]=0;
	}
	memcpy(z,t_2S,sizeof(small)*S);
	
	if (t_2S[8] || cmp(z, S, P_FIELD->_P, S)>0) {
		sub_carry_h(z, P_FIELD->_P);
	}
}
#endif

#ifdef ml_ms
void modmul(const small x[S], const small y[S], small z[S], const P_field *P_FIELD){
		small t[2 * S] = { 0 };
		small s1[S],s2[S],s3[S],s4[S],s5[S],s6[S],s7[S],s8[S],s9[S],s10[S],s11[S],s12[S],s13[S],s14[S];

		multiply_h(x,y,t);

		memcpy(s1,t,sizeof(small)*S);
		s2[0]=t[12];s2[1]=t[13];s2[2]=0;s2[3]=t[8];s2[4]=t[9];s2[5]=t[10];s2[6]=t[11];s2[7]=t[8];
		s3[0]=t[8];s3[1]=t[9];s3[2]=0;s3[3]=t[15];s3[4]=0;s3[5]=0;s3[6]=0;s3[7]=t[9];
		s4[0]=t[9];s4[1]=t[10];s4[2]=0;s4[3]=t[14];s4[4]=t[15];s4[5]=0;s4[6]=0;s4[7]=t[10];
		s5[0]=t[11];s5[1]=t[12];s5[2]=0;s5[3]=t[11];s5[4]=t[12];s5[5]=t[13];s5[6]=t[14];s5[7]=t[15];
		s6[0]=t[10];s6[1]=t[11];s6[2]=0;s6[3]=t[12];s6[4]=t[13];s6[5]=t[14];s6[6]=t[15];s6[7]=t[11];
		memset(s7,0,sizeof(small)*S);s7[7]=t[12];
		memset(s8,0,sizeof(small)*S);s8[0]=t[13];s8[7]=t[13];
		s9[0]=t[14];s9[1]=t[14];s9[2]=0;s9[3]=0;s9[4]=0;s9[5]=0;s9[6]=0;s9[7]=t[14];
		s10[0]=t[15];s10[1]=t[15];s10[2]=0;s10[3]=t[13];s10[4]=t[14];s10[5]=t[15];s10[6]=0;s10[7]=t[15];
		memset(s11,0,sizeof(small)*S);s11[2]=t[8];
		memset(s12,0,sizeof(small)*S);s12[2]=t[9];
		memset(s13,0,sizeof(small)*S);s13[2]=t[13];
		memset(s14,0,sizeof(small)*S);s14[2]=t[14];
		
		modadd(s1,s2,P_FIELD);
		modadd(s1,s3,P_FIELD);
		modadd(s1,s4,P_FIELD);
		modadd(s1,s5,P_FIELD);
		modadd(s1,s6,P_FIELD);
		modadd(s1,s7,P_FIELD);
		modadd(s1,s7,P_FIELD);
		modadd(s1,s8,P_FIELD);
		modadd(s1,s8,P_FIELD);
		modadd(s1,s9,P_FIELD);
		modadd(s1,s9,P_FIELD);
		modadd(s1,s10,P_FIELD);
		modadd(s1,s10,P_FIELD);
		modsub(s1,s11,P_FIELD);
		modsub(s1,s12,P_FIELD);
		modsub(s1,s13,P_FIELD);
		modsub(s1,s14,P_FIELD);
		memcpy(z,s1,sizeof(small)*S);
}
#endif