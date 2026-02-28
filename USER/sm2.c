#include <stdio.h>
#include "sm2.h"
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include "stm32f10x.h"
#include "sm3.h"

const small number_0[S] = { 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00 };
const small number_1[S] = { 0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00 };
const small number_3[S] = { 0x03,0x00,0x00,0x00,0x00,0x00,0x00,0x00 };



void dump_mem(unsigned int *buffer,int length,char *str){
	int i;
	printf("---------%s start    big endian -------------\n",str);
	for(i=length-1;i>-1;i--){
		printf("%#08x ",buffer[i]);
	}
	printf("\n");
	printf("---------end-------------\n");
}


#define MAX(x,y) ((x)>(y)?(x):(y))
#ifndef GET_ULONG_BE
#define GET_ULONG_BE(n,b,i){(n)=((small)(b)[(i)]<<24)  |  ((small)(b)[(i)+1]<<16)  |  ((small)(b)[(i)+2]<<8)   |  ((small)(b)[(i)+3]) ; }
#endif

#ifndef PUT_ULONG_BE
#define PUT_ULONG_BE(n,b,i){(b)[(i)]=(unsigned char)((n)>>24);   (b)[(i)+1]=(unsigned char)((n)>>16);   (b)[(i)+2]=(unsigned char)((n)>>8);   (b)[(i)+3]=(unsigned char)((n)); }
#endif

#define use_jacobi
	
#ifdef SPEEDSM2	
#define use_mtfield
//fffffffb ffffffff ffffffff ffffffff fffffffc 00000003 ffffffff fffffffc	
small att_[S]={0xfffffffc,0xffffffff,0x03,0xfffffffc,0xffffffff,0xffffffff,0xffffffff,0xfffffffb};
#endif

#ifndef SPEEDSM2 
//7fffffff 7fffffff ffffffff ffffffff ffffffff 80000000 80000000 00000000
small addctr[S]={0x0,0x80000000,0x80000000,0xffffffff,0xffffffff,0xffffffff,0x7fffffff,0x7fffffff};
#endif

#ifdef SPEEDSM2 
//7fffffff 7fffffff ffffffff ffffffff ffffffff 80000000 80000000 00000000
small addctr[S]={0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x80000000};
#endif

#define MS_n0 0x72350975


void point_affine_to_jacobi(point *p1) {
	int i;
	p1->z[0] = 0x00000001;

	for (i = 1; i<S; i++) {
		p1->z[i] = 0x00;
	}
	p1->coordinate = 1;
}


#ifdef SPEEDSM2 
void set_z(point *p1) {
	memset(p1->z,0,sizeof(small)*S);

	p1->z[0] = 0x00000001;
	p1->z[7] = 0x00000001;
	p1->z[2] = 0xFFFFFFFF;
	
}
#endif

int add_h(small t[], const small T[], unsigned s) {
	small carry = 0;
	unsigned i;
	for (i = 0; i<s; i++) {
		t[i] = T[i] + t[i] + carry;
		if (t[i]<T[i] || (carry&&t[i] == T[i])) {
			carry = 1;
		}
		else {
			carry = 0;
		}
	}
	return carry;
}


int cmp(const small a[], const unsigned sa, const small b[], const unsigned sb) {
	int pos = MAX(sa, sb) - 1;//数组标
							  //比哪个长 
	if (sa>sb) {
		while (pos >= (int)sb) {
			if (a[pos]>0) {
				return 1;
			}
			pos--;
		}
	}
	else if (sa<sb) {
		while (pos >= (int)sa) {
			if (b[pos]>0) {
				return -1;
			}
			pos--;
		}
	}
	//一样长从高位开始比 
	while (pos >= 0) {
		if (a[pos]>b[pos]) {
			return 1;
		}
		else if (a[pos]<b[pos]) {
			return -1;
		}
		pos--;
	}
	//比不出则相等 
	return 0;
}

void sub(small a[], const unsigned sa, const small b[], const unsigned sb) {
	small carry = 0;
	unsigned i;
	for (i = 0; i<sb; i++) {
		if ((big)a[i] >= (big)b[i] + (big)carry) {
			a[i] -= carry + b[i];
			carry = 0;
		}
		else {
			a[i] = a[i] - carry + (_complement - b[i] + 1);
			carry = 1;
		}
	}
	if (carry>0) {
		unsigned pos = sb;
		while (a[pos] == 0) {
			a[pos] = _complement;
		}
	}
}

void r_1bit_shift(small X[S]) {
	unsigned fro_bit_temp = 0;
	unsigned pro_bit_temp = 0;
	int i;
	for (i = S - 1; i >= 0; i--) {
		fro_bit_temp = X[i] & 1;
		fro_bit_temp = fro_bit_temp << (_bits_per_small - 1);
		X[i] >>= 1;
		if (i<S - 1)X[i] = X[i] | pro_bit_temp;
		pro_bit_temp = fro_bit_temp;
	}
}


void EBinverse(const small a[S], small inv[S], const P_field *P_FIELD) {
	small k[S], u[S], v[S], s[S], r[S];
	int flag_r = 0;
	int flag_s = 0;
	small temp[S] = { 0 };
	small x[S + 1], zero_s1[S + 2];

	memcpy(v, a, sizeof(small)*S);
	memcpy(u, P_FIELD->_P, sizeof(small)*S);

	memset(r, 0, sizeof(small)*S);
	memset(s, 0, sizeof(small)*S);
	memset(k, 0, sizeof(small)*S);

	s[0] = 1;

	while (cmp(v, S, number_0, S) != 0) {
		if ((u[0] & 1) == 0) {
			r_1bit_shift(u);
			if ((r[0] & 1) == 0) {
				r_1bit_shift(r);
				modadd(k, number_1, P_FIELD);
			}
			else {
				int carry = add_h(r, P_FIELD->_P, S);
				r_1bit_shift(r);
				r[7] |= ((carry << 31));
				modadd(k, number_1, P_FIELD);
			}
		}
		else if ((v[0] & 1) == 0) {
			r_1bit_shift(v);
			if ((s[0] & 1) == 0) {
				r_1bit_shift(s);
				modadd(k, number_1, P_FIELD);
			}
			else {
				int carry2 = add_h(s, P_FIELD->_P, S);
				r_1bit_shift(s);
				s[7] |= ((carry2 << 31));

				modadd(k, number_1, P_FIELD);
			}
		}
		else {
			if (cmp(u, S, v, S)>0) {
				small x[S];
				memset(x, 0, sizeof(small)*S);
				memcpy(x, u, sizeof(small)*S);
				sub_carry_h(x, v);
				memcpy(u, x, sizeof(small)*S);
				if (cmp(r, S, s, S)<0) {
					flag_r = 1;
				}
				else {
					flag_r = 0;
				}

				if (flag_r == 1) {
					small tt[S + 1], zero_s1[S + 2];
					memset(tt, 0, sizeof(small)*(S + 1));
					memset(zero_s1, 0, sizeof(small)*(S + 2));
					memcpy(tt, r, sizeof(small)*S);
					sub(tt, S + 1, s, S);
					sub(zero_s1, S + 2, tt, S + 1);
					memcpy(r, zero_s1, sizeof(small)*S);
					memcpy(temp, P_FIELD->_P, sizeof(small)*S);
					sub_carry_h(temp, r);
					memcpy(r, temp, sizeof(small)*S);
				}
				else {
					sub_carry_h(r, s);
				}
			}
			else {			
				memset(x, 0, sizeof(small)*(S + 1));
				memset(zero_s1, 0, sizeof(small)*(S + 2));
				memcpy(x, u, sizeof(small)*S);
				sub(x, S + 1, v, S);
				sub(zero_s1, S + 2, x, S + 1);
				memcpy(v, zero_s1, sizeof(small)*S);
				if (cmp(s, S, r, S)<0) {
					flag_s = 1;
				}
				else {
					flag_s = 0;
				}
				if (flag_s == 1) {
					small tt[S + 1], zero_s1[S + 2];
					memset(tt, 0, sizeof(small)*(S + 1));
					memset(zero_s1, 0, sizeof(small)*(S + 2));
					memcpy(tt, s, sizeof(small)*S);
					sub(tt, S + 1, r, S);
					sub(zero_s1, S + 2, tt, S + 1);
					memcpy(s, zero_s1, sizeof(small)*S);
					memset(temp,0,sizeof(small)*S);
					memcpy(temp, P_FIELD->_P, sizeof(small)*S);
					sub_carry_h(temp, s);
					memcpy(s, temp, sizeof(small)*S);
				}
				else {
					sub_carry_h(s, r);
				}
			}
		}

	}
	if (cmp(r, S, P_FIELD->_P, S)>0) {
		sub_carry_h(r, P_FIELD->_P);
		memcpy(inv, r, sizeof(small)*S);
		return;
	}
	memcpy(inv, r, sizeof(small)*S);
}

void moddiv(const small x[S], const small y[S], small z[S], const P_field *P_FIELD) {
	small temp[S];
	EBinverse(y, temp, P_FIELD);
	modmul_n(x, temp, z, P_FIELD);
}

void get_x(point *p1,const P_field *P_FIELD,small x[S]) {
	small temp[S];
	modmul_n(p1->z, p1->z, temp, P_FIELD);
	moddiv(p1->x, temp, x, P_FIELD);
}

void get_y(point *p1,const P_field *P_FIELD, small y[S]) {
	small temp[S];
	modmul_n(p1->z, p1->z, temp, P_FIELD);
	modmul_n(temp, p1->z, temp, P_FIELD);
	moddiv(p1->y, temp, y, P_FIELD);
}


#ifdef use_mtfield
void mttopr(small *in,const P_field *P_FIELD){
	//fffffffb 00000005 fffffffc 00000002 fffffffd 00000006 fffffff9 00000004
	//fffffffb00000005fffffffc00000002fffffffd00000006fffffff900000004
	//small r_[S]={0x00000004,0xfffffff9,0x00000006,0xfffffffd,0x00000002,0xfffffffc,0x00000005,0xfffffffb};
	//modmul_n(in,r_,in,P_FIELD);
	modmul(in,number_1,in,P_FIELD);
}

void prtomt(small *in ,const P_field *P_FIELD){
	#if 0
		small t[2*S]={0};
		small s1[S]={0};
		small s2[S],s3[S],s4[S],s5[S],s6[S],s7[S],s8[S],s9[S],s10[S],s11[S],s12[S],s13[S],s14[S];
		memcpy(t+S,in,sizeof(small)*S);
		

		//memcpy(s1,t,sizeof(small)*S);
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
		memcpy(in,s1,sizeof(small)*S);
#endif
	modmul(in,P_FIELD->_R2_MOD_P,in,P_FIELD);
}
#endif


int point_judge_equal(const point p1, const point p2) {
	if (p1.inf&&p2.inf) {
		return 1;
	}
	return ((p1.inf == p2.inf) && (memcmp(p1.x, p2.x, S * sizeof(small)) == 0) && (memcmp(p1.y, p2.y, S * sizeof(small)) == 0));
}

void padd(point *p1, const point p2, const P_field *P_FIELD, const small a[S]) {
	small lambda[S];
	small temp1[S];
	small temp2[S];
	if (p2.inf) {//有一个为无穷远点时，不用算
		return;
	}
	if (p1->inf) {
		memcpy(p1,&p2,sizeof(point));
		return;
	}

	if (point_judge_equal(*p1, p2)) {//p相等 倍点
		modmul(p1->x, p1->x, temp1, P_FIELD);//x1^2
		modmul(temp1, number_3, temp1, P_FIELD);//3*x1^2
		modadd(temp1, a, P_FIELD);//3*x1^2+a
		//memcpy(temp2, p1->y, sizeof(small)*S);
		//modadd(temp2, p1->y, P_FIELD);//2*y1
		moddbl(p1->y,temp2,P_FIELD);
		moddiv(temp1, temp2, lambda, P_FIELD);//计算lambda

		//memcpy(temp1, p1->x, S * sizeof(small));
		//modadd(temp1, p1->x, P_FIELD);//2*x
		moddbl(p1->x,temp1,P_FIELD);
		memcpy(temp2, P_FIELD->_P, S * sizeof(small));
		sub_carry_h(temp2, temp1);//-2*x

		memcpy(temp1, lambda, S * sizeof(small));
		modmul(temp1, lambda, temp1, P_FIELD);//lambda^2
		modadd(temp1, temp2, P_FIELD);//计算输出的x3
		memcpy(p1->x, temp1, S * sizeof(small));//得x3

		memcpy(temp2, P_FIELD->_P, S * sizeof(small));
		sub_carry_h(temp2, temp1);//-x3
		memcpy(temp1, p2.x, S * sizeof(small));
		modadd(temp1, temp2, P_FIELD);//x1-x3
		modmul(temp1, lambda, temp1, P_FIELD);//(x1-x3)*lambda
		memcpy(temp2, P_FIELD->_P, S * sizeof(small));
		sub_carry_h(temp2, p1->y);//-y1
		modadd(temp1, temp2, P_FIELD);//计算 输出的y3
		memcpy(p1->y, temp1, S * sizeof(small));//得y3
	}
	else {
		if (memcmp(p1->x, p2.x, S * sizeof(small)) == 0) {//分母为0
			p1->inf = 1;//置为 无穷远点
		}
		else {
			memcpy(temp2, P_FIELD->_P, S * sizeof(small));
			sub_carry_h(temp2, p1->y);//-y1
			modadd(temp2, p2.y, P_FIELD);//y2-t1
			memcpy(temp1, P_FIELD->_P, S * sizeof(small));
			sub_carry_h(temp1, p1->x);//-x1
			modadd(temp1, p2.x, P_FIELD);//x2-x1

			moddiv(temp2, temp1, lambda, P_FIELD);//计算lambda
			memcpy(temp1, lambda, S * sizeof(small));
			modmul(temp1, lambda, temp1, P_FIELD);//lambda^2
			memcpy(temp2, P_FIELD->_P, S * sizeof(small));
			sub_carry_h(temp2, p1->x);//-x1
			modadd(temp1, temp2, P_FIELD);//lambda^2-x1
			memcpy(temp2, P_FIELD->_P, S * sizeof(small));
			sub_carry_h(temp2, p2.x);//-x2
			modadd(temp1, temp2, P_FIELD);//lambda^2-x1-x2
			

			memcpy(temp2, P_FIELD->_P, S * sizeof(small));
			sub_carry_h(temp2, temp1);//-x3
			modadd(temp2, p1->x, P_FIELD);//x1-x3
			modmul(temp2, lambda, lambda, P_FIELD);//(x1-x3)*lambda
			memcpy(temp2, P_FIELD->_P, S*sizeof(small));
			sub_carry_h(temp2, p1->y);//?  -y1
			modadd(temp2, lambda, P_FIELD);//(x1-x3)*lambda-y1

			memcpy(p1->x, temp1, S * sizeof(small));//得x3
			memcpy(p1->y, temp2, S * sizeof(small));//得y3
		}
	}
}

void padd_jacobi(point *p1, const point *p2, const P_field *P_FIELD) {
	small lambda1[S], lambda2[S], lambda3[S], lambda4[S], lambda5[S], lambda6[S], lambda7[S], lambda8[S], lambda9[S];
	small temp[S];
	//42a16b4f 2602278c 745c921a dfb7fbef 22b941c8 ae22a8be b9176dc5 8478efe2
	//small inverse_2modp[S] = { 0x8478efe2,0xb9176dc5,0xae22a8be,0x22b941c8,0xdfb7fbef,0x745c921a,0x2602278c,0x42a16b4f};
	if (p2->inf) {
		return;
	}
	if (p1->inf) {
		memcpy(p1, p2, sizeof(point));
		return;
	}
	modmul(p2->z, p2->z, lambda1, P_FIELD);
	modmul(lambda1, p1->x, lambda1, P_FIELD);
	modmul(p1->z, p1->z, lambda2, P_FIELD);
	modmul(lambda2, p2->x, lambda2, P_FIELD);
	
	memcpy(lambda3, lambda1, sizeof(small)*S);
	modsub(lambda3,lambda2,P_FIELD);
	//memcpy(lambda3, P_FIELD->_P, sizeof(small)*S);
	//sub_carry_h(lambda3, lambda2);
	//modadd(lambda3, lambda1, P_FIELD);

	modmul(p2->z, p2->z, lambda4, P_FIELD);
	modmul(p2->z, lambda4, lambda4, P_FIELD);
	modmul(p1->y, lambda4, lambda4, P_FIELD);
	modmul(p1->z, p1->z, lambda5, P_FIELD);
	modmul(p1->z, lambda5, lambda5, P_FIELD);
	modmul(p2->y, lambda5, lambda5, P_FIELD);
	
	memcpy(lambda6, lambda4, sizeof(small)*S);
	modsub(lambda6,lambda5,P_FIELD);
	//memcpy(lambda6, P_FIELD->_P, sizeof(small)*S);
	//sub_carry_h(lambda6, lambda5);
	//modadd(lambda6, lambda4, P_FIELD);

	memcpy(lambda7, lambda1, sizeof(small)*S);
	modadd(lambda7, lambda2, P_FIELD);
	memcpy(lambda8, lambda4, sizeof(small)*S);
	modadd(lambda8, lambda5, P_FIELD);

	modmul(lambda3, lambda3, temp, P_FIELD);
	memcpy(lambda1, temp, sizeof(small)*S);
	modmul(lambda7, temp, temp, P_FIELD);
	modmul(lambda6, lambda6, p1->x, P_FIELD);
	
	modsub(p1->x,temp,P_FIELD);
	//memcpy(temp1, P_FIELD->_P, sizeof(small)*S);
	//sub_carry_h(temp1, temp);
	//modadd(p1->x, temp1, P_FIELD);

	memcpy(lambda9, temp, sizeof(small)*S);
	//memcpy(temp,p1->x,sizeof(small)*S);
	//modadd(temp, p1->x, P_FIELD);
	moddbl(p1->x,temp,P_FIELD);
	
	modsub(lambda9,temp,P_FIELD);
	//memcpy(lambda9, P_FIELD->_P, sizeof(small)*S);
	//sub_carry_h(lambda9, temp1);
	//modadd(lambda9, temp, P_FIELD);

	modmul(lambda6, lambda9, p1->y, P_FIELD);
	modmul(lambda1, lambda3, temp, P_FIELD);
	modmul(temp, lambda8, temp, P_FIELD);
	
	//memcpy(p1->y, P_FIELD->_P, sizeof(small)*S);
	//sub_carry_h(p1->y, temp1);
	//modadd(p1->y, temp, P_FIELD);
	modsub(p1->y,temp,P_FIELD);
	//r_1bit_shift(p1->y);
	//moddiv(p1->y, temp2, p1->y, *P_FIELD);
	modmul(p1->y, addctr, p1->y, P_FIELD);
	/*
	memcpy(temp, P_FIELD->_P, sizeof(small)*S);
	r_1bit_shift(temp);
	temp[0]++;
	if(!temp[0])temp[1]++;
	modmul(p1->y, temp, p1->y, P_FIELD);
	*/
	
	modmul(p1->z, p2->z, p1->z, P_FIELD);
	modmul(p1->z, lambda3, p1->z, P_FIELD);
#if 0
#ifdef SPEEDSM2	
	mttopr(p1->x,P_FIELD);
	mttopr(p1->y,P_FIELD);
	mttopr(p1->z,P_FIELD);
#endif
	dump_mem(p1->x,S,"p1x res");
	dump_mem(p1->y,S,"p1y res");
	dump_mem(p1->z,S,"p1z res");
#ifdef SPEEDSM2	
	prtomt(p1->x,P_FIELD);
	prtomt(p1->y,P_FIELD);
	prtomt(p1->z,P_FIELD);
#endif
#endif	
}

void pdouble_jacobi(point *p1, const P_field *P_FIELD, const small a[S]) {
	small lambda1[S], lambda2[S], lambda3[S];
	small temp[S];
	if (p1->inf) {
		return;
	}
	modmul(p1->z, p1->z, temp, P_FIELD);
	modmul(temp, temp, lambda1, P_FIELD);
	modmul(lambda1, a, lambda1, P_FIELD);
	modmul(p1->x, p1->x, temp, P_FIELD);
	//memcpy(lambda2, temp, sizeof(small)*S);
	//modadd(temp, lambda2, P_FIELD);
	moddbl(temp,lambda2,P_FIELD);
	modadd(temp, lambda2, P_FIELD);
	//modmul(temp, number_3, temp, *P_FIELD);
	modadd(lambda1, temp, P_FIELD);

	modmul(p1->x, p1->y, lambda2, P_FIELD);
	modmul(lambda2, p1->y, lambda2, P_FIELD);
	moddbl(lambda2,lambda2,P_FIELD);
	moddbl(lambda2,lambda2,P_FIELD);
	//memcpy(temp, lambda2, sizeof(small)*S);
	//modadd(lambda2, temp, P_FIELD);
	//memcpy(temp, lambda2, sizeof(small)*S);
	//modadd(lambda2, temp, P_FIELD);
/*
	modmul(p1->y, p1->y, lambda3, P_FIELD);
	modmul(lambda3, lambda3, temp, P_FIELD);
	memcpy(lambda3, temp, sizeof(small)*S);
	modadd(lambda3, temp, P_FIELD);
	memcpy(temp, lambda3, sizeof(small)*S);
	modadd(lambda3, temp, P_FIELD);
	memcpy(temp, lambda3, sizeof(small)*S);
	modadd(lambda3, temp, P_FIELD);
*/
	modmul(p1->y, p1->y, lambda3, P_FIELD);
	modmul(lambda3, lambda3, lambda3, P_FIELD);
	moddbl(lambda3,lambda3,P_FIELD);
	moddbl(lambda3,lambda3,P_FIELD);
	moddbl(lambda3,lambda3,P_FIELD);
	//modadd(lambda3, lambda3, P_FIELD);
	//modadd(lambda3, lambda3, P_FIELD);
	//modadd(lambda3, lambda3, P_FIELD);
			
	modmul(p1->y, p1->z, temp, P_FIELD);
	//memcpy(p1->z, temp, sizeof(small)*S);
	//modadd(p1->z, temp, P_FIELD);
	moddbl(temp,p1->z,P_FIELD);

	memcpy(temp, lambda2, sizeof(small)*S);
	modadd(temp, lambda2, P_FIELD);
	moddbl(lambda2,temp,P_FIELD);
	modmul(lambda1,lambda1,p1->x,P_FIELD);
	modsub(p1->x,temp,P_FIELD);
	//memcpy(p1->x, P_FIELD->_P, sizeof(small)*S);
	//sub_carry_h(p1->x, temp);
	//modmul(lambda1, lambda1, temp, P_FIELD);
	//modadd(p1->x, temp, P_FIELD);

	modsub(lambda2,p1->x,P_FIELD);
	//memcpy(p1->y, P_FIELD->_P, sizeof(small)*S);
	//sub_carry_h(p1->y, p1->x);
	//modadd(p1->y, lambda2, P_FIELD);
	modmul(lambda2, lambda1, p1->y, P_FIELD);
	modsub(p1->y,lambda3,P_FIELD);
	//memcpy(temp, P_FIELD->_P, sizeof(small)*S);
	//sub_carry_h(temp, lambda3);
	//modadd(p1->y, temp, P_FIELD);
#if 0
#ifdef SPEEDSM2
		mttopr(lambda1,P_FIELD);		
		mttopr(lambda2,P_FIELD);		
		mttopr(lambda3,P_FIELD);
		
#endif
		dump_mem(lambda1,S,"lambda1");
		dump_mem(lambda2,S,"lambda2");
		dump_mem(lambda3,S,"lambda3");
#endif
}


void bstrcpys(unsigned char *des, unsigned char *sor, int length) {

	int i;
	for (i = 0; i < length; i++) {
		*des = *sor;
		des++;
		sor++;
	}
}

void int_to_bytestring(bytestring *s1, const small k[S]) {
	int i, j, t;
	unsigned char temp[_bits_per_small];
	unsigned char *p1 = temp;
	
	memset(s1->s, 0, sizeof(char)*BYTESTRINGMAX);
	j = s1->length / 4;
	t = s1->length % 4;
	if (!t) {
		j--;
	}
	memset(temp, 0, sizeof(char)*_bits_per_small);
	//PUT_ULONG_BE()    34567890 00000012
	for (i = 0; j >= 0; j--) {
		PUT_ULONG_BE(k[j], temp, i)
			i += 4;
	}
	//前面4-t个0
	p1 += (4 - t)%4;
	//memcpy(s1.s, p1, (sizeof(char)*s1.length+1));
	bstrcpys(s1->s, p1, s1->length);
	//memcpy(str, &(temp[(4 - t) % 4]), sizeof(char)*r);
}

void bytestringtoint(bytestring s1, small k[S]) {
	int j, t, i;
	unsigned char p3[_bits_per_small];
	
	memset(k, 0, sizeof(small)*S);
	
	j = s1.length / 4;
	t = s1.length % 4;
	if (!t) {
		j--;
	}
	//	char *p1=str;
	memset(p3, 0, sizeof(char)*_bits_per_small);
	for (i = (4 - t) % 4; i < _bits_per_small; i++) {
		p3[i] = s1.s[i - (4 - t) % 4];
	}

	//p3[4 - t] = '\0';
	//strcats(p3, str);//补0使字符串长度为4倍数 
	for (i = 0; j >= 0; j--) {
		GET_ULONG_BE(k[j], p3, i)
			i += 4;
	}
}

int sje(const small k1[S], const small k2[S]) {
	int i;
	for (i = 0; i<S; i++) {
		if (k1[i] != k2[i]) {
			return 0;
		}
	}
	return 1;
}

void bytestring_cat(bytestring *s1, bytestring s2) {
	
	bstrcpys(&(s1->s[s1->length]), s2.s, s2.length);
	s1->length += s2.length;
}

void get_e(unsigned char message[], const bytestring entla, const bytestring ida,
	       const point pa,
	       const point g,
	       const small a[S], const small b[S],
		   small e[S]) {

	bytestring *st1 = (bytestring *)malloc(sizeof(bytestring));
	bytestring *st2 = (bytestring *)malloc(sizeof(bytestring));
//	small temp[S];
//	int i;
	unsigned char *po1 = st2->s;
	memset(st1->s, 0, sizeof(char)*BYTESTRINGMAX);
	st1->length = 0;
	bytestring_cat(st1, entla);
	bytestring_cat(st1, ida);
	memset(st2->s, 0, sizeof(char)*BYTESTRINGMAX);
	st2->length = _bits_per_small;
	int_to_bytestring(st2, a);
	bytestring_cat(st1, *st2);
	memset(st2->s, 0, sizeof(char)*BYTESTRINGMAX);
	int_to_bytestring(st2, b);
	bytestring_cat(st1, *st2);
	memset(st2->s, 0, sizeof(char)*BYTESTRINGMAX);
	int_to_bytestring(st2, g.x);
	bytestring_cat(st1, *st2);
	memset(st2->s, 0, sizeof(char)*BYTESTRINGMAX);
	int_to_bytestring(st2, g.y);
	bytestring_cat(st1, *st2);
	memset(st2->s, 0, sizeof(char)*BYTESTRINGMAX);
	int_to_bytestring(st2, pa.x);
	bytestring_cat(st1, *st2);
	memset(st2->s, 0, sizeof(char)*BYTESTRINGMAX);
	int_to_bytestring(st2, pa.y);
	bytestring_cat(st1, *st2);

	memset(st2->s, 0, sizeof(char)*BYTESTRINGMAX);

	SM3Calc(st1->s, st1->length, st2->s);
	st2->length = SM3_HASH_SIZE;

	po1 += SM3_HASH_SIZE;
	bstrcpys(po1, message, strlen(message));
	st2->length += strlen(message);

	memset(st1->s, 0, sizeof(char)*BYTESTRINGMAX);
	SM3Calc(st2->s, st2->length, st1->s);
	free(st2);
	st1->length = SM3_HASH_SIZE;

	bytestringtoint(*st1, e);
	free(st1);
}
// r、s签名结果 message待签名的消息 entla、ida用户标识 g公钥da私钥 
void sm2sign(small rt[S], small st[S], 
	unsigned char message[], const bytestring entla, const bytestring ida, 
	const point pa, 
	const point g, 
	const small a[S], const small b[S], 
	const P_field n_field,
	const small da[S],
	const P_field P_FIELD) {
	//sm3转
	small temp[S];
	small temp2[S], temp3[S];
	small k[S];
	int i;
//	small kt[S] = { 0x1FB2F96F,0x260DBAAE,0xDD72B727,0xC176D925,0x4817663F,0x94F94E93,0x385C175C,0x6CB28D99 };
	point *temp1=NULL;
	
	get_e(message, entla, ida, pa, g, a, b, temp);
	//e=h256m
	do {
		do {
			do {
					for (i = 0; i < S; i++) {
						k[i] = (small)rand();//?a3
					}
				} while (cmp(n_field._P, S, k, S) != 1||sje(k,number_0));

			//test  k=6CB28D99 385C175C 94F94E93 4817663F C176D925 DD72B727 260DBAAE 1FB2F96F
		//	memcpy(k, kt, sizeof(small)*S);
			//test

			temp1=(point *)malloc(sizeof(point));
			memcpy(temp1, &g, sizeof(point));//g复制到temp1
#ifdef use_jacobi
				
	#ifndef use_mtfield
			point_affine_to_jacobi(temp1);
			pmul(temp1, k, &P_FIELD, a);//?? k*g
	#endif

	#ifdef use_mtfield
			prtomt(temp1->x,&P_FIELD);
			prtomt(temp1->y,&P_FIELD);
			set_z(temp1);
			//prtomt(temp1->z,&P_FIELD);			
			pmul(temp1, k, &P_FIELD, att_);//?? k*g
			mttopr(temp1->x,&P_FIELD);
			mttopr(temp1->z,&P_FIELD);
	#endif				
	get_x(temp1, &P_FIELD, temp3);
	modadd(temp, temp3, &n_field);//(e+x1)modn

#endif

#ifndef use_jacobi
			pmul(temp1, k, &P_FIELD, a);//?? k*g
			modadd(temp, temp1->x, &n_field);
#endif			
			free(temp1);
			memcpy(rt, temp, sizeof(small)*S);//r=(e+x1)modn

			modadd(temp, k, &n_field);
		} while (sje(rt, number_0) || sje(temp, n_field._P));//a5

		memcpy(temp2, da, sizeof(small)*S);
		modadd(temp2, number_1, &n_field);//(1+da)
		EBinverse(temp2, temp,&n_field);//(1+da)-1
		modmul_n(rt, da, temp2, &n_field);
		//005277EB 3FB61C24 88D3B3D0 49E3B639 6F130163 C9D0219D 1B887287 94E6371E
		modsub(k, temp2, &n_field);//(k-r*da)
		modmul_n(k, temp, temp2, &n_field);//算s
		memcpy(st, temp2, sizeof(small)*S);
	} while (sje(st, number_0));
	//a6
}

int sm2check(small r_[S], small s_[S], 
	unsigned char message[], const bytestring entla, const bytestring ida, 
	const point pa, const point g, 
	const small a[S], const small b[S], const small da[S], 
	const P_field n_field, 
	const P_field P_FIELD) {
	small e[S];
	small temp[S];
	point *temp1=NULL;
	point *temp2=NULL;	
	if (sje(r_, number_0) || sje(r_, n_field._P)) {
		return 0;
	}
	if (sje(s_, number_0) || sje(s_, n_field._P)) {
		return 0;
	}
	//算e

	get_e(message, entla, ida, pa, g, a, b, e);
	//	
	memcpy(temp, r_, sizeof(small)*S);
	modadd(temp, s_, &n_field);//t=(r+s)modn
	if (sje(temp, number_0)) {
		return 0;
	}
	temp1 = (point *)malloc(sizeof(point));
	temp2 = (point *)malloc(sizeof(point));
	memcpy(temp1, &g, sizeof(point));
	memcpy(temp2, &pa, sizeof(point));
#ifdef use_jacobi

	#ifndef use_mtfield
		point_affine_to_jacobi(temp1);
		point_affine_to_jacobi(temp2);
		pmul(temp1, s_, &P_FIELD, a);//s*g
		pmul(temp2, temp, &P_FIELD, a);//t*pa
		padd_jacobi(temp1, temp2, &P_FIELD);//s*g+r*pa
	#endif
	
	#ifdef use_mtfield
		set_z(temp1);
		set_z(temp2);
		prtomt(temp1->x,&P_FIELD);
		prtomt(temp1->y,&P_FIELD);
		//prtomt(temp1->z,&P_FIELD);
		prtomt(temp2->x,&P_FIELD);
		prtomt(temp2->y,&P_FIELD);
		//prtomt(temp2->z,&P_FIELD);
		pmul(temp1, s_, &P_FIELD, att_);//s*g
		pmul(temp2, temp, &P_FIELD, att_);//t*pa
		padd_jacobi(temp1, temp2, &P_FIELD);//s*g+r*pa
		mttopr(temp1->x,&P_FIELD);
		mttopr(temp1->z,&P_FIELD);
	#endif
	get_x(temp1,&P_FIELD, temp);
	modadd(e, temp, &n_field);//(e+x1)modn
#endif

#ifndef use_jacobi
	pmul(temp1, s_, &P_FIELD, a);//s*g
	pmul(temp2, temp, &P_FIELD, a);//t*pa
	padd(temp1, *temp2, &P_FIELD, a);
	modadd(e, temp1->x, &n_field);
#endif

	free(temp1);
	free(temp2);
	if (sje(e, r_)) {
		return 1;
	}
}

void point_to_bytestring(bytestring *s1,const point p) {
	bytestring *x1 = (bytestring *)malloc(sizeof(bytestring));
	bytestring *y1 = (bytestring *)malloc(sizeof(bytestring));
	//bytestring *pc = (bytestring *)malloc(sizeof(bytestring));
	s1->length = 1;
	s1->s[0] = 0x04;
	x1->length = SM3_HASH_SIZE;
	y1->length = SM3_HASH_SIZE;
	int_to_bytestring(x1, p.x);
	int_to_bytestring(y1, p.y);
	bytestring_cat(s1, *x1);
	bytestring_cat(s1, *y1);
	free(x1);
	free(y1);
}

void bytestring_to_point(bytestring s1,point *p) {
	unsigned char *p1 = s1.s;
	bytestring *temp;
	int i;
	
	memset(p, 0, sizeof(point));
	if (s1.s[0] != 0x04) {
		printf("error");
	}
	p1++;
	temp = (bytestring *)malloc(sizeof(bytestring));
	temp->length = SM3_HASH_SIZE;
	//int i;
	for (i=0; i < SM3_HASH_SIZE; i++) {
		temp->s[i] = *p1;
		p1++;
	}
	bytestringtoint(*temp,p->x);
	for (i=0; i < SM3_HASH_SIZE; i++) {
		temp->s[i] = *p1;
		p1++;
	}
	bytestringtoint(*temp, p->y);
	free(temp);

}

int checkpoint(point p,const small a[S],const small b[S],const P_field *P_FIELD) {
	small temp1[S];
	small temp2[S];
	int i;
	
	modmul_n(p.x, p.x, temp1, P_FIELD);//x^2
	modmul_n(p.x, temp1, temp2, P_FIELD);//x^3
	modmul_n(p.x, a, temp1, P_FIELD);//a*x
	modadd(temp1, temp2, P_FIELD);//x^3+a*x
	modadd(temp1, b, P_FIELD);//x^3+a*x+b
	modmul_n(p.y, p.y, temp2, P_FIELD);
	//int i;
	for (i = 0; i < S; i++) {
		if (temp1[i] != temp2[i]) {
			return 0;
		}
	}
	return 1;
}

void kdf(bytestring input,bytestring *output) {
	int klen = output->length;
	unsigned int ct = 0x00000001;
	int klenv = klen/SM3_HASH_SIZE;
	bytestring *h,*h1;
	int i;
	
	memset(output, 0, sizeof(bytestring));

	if ((klen%SM3_HASH_SIZE) > 0) {
		klenv++;
	}
	for (i = 0; i < klenv; i++) {
		h = (bytestring *)malloc(sizeof(bytestring));
		h->length = 4;
		PUT_ULONG_BE(ct, h->s, 0);//构造ct字串

		h1 = (bytestring *)malloc(sizeof(bytestring));
		memcpy(h1, &input, sizeof(bytestring));
		bytestring_cat(h1, *h);//连接z、ct
		h->length = SM3_HASH_SIZE;
		SM3Calc(h1->s, h1->length, h->s);
		free(h1);
		bytestring_cat(output, *h);
		free(h);
		ct++;
	}
	output->length = klen;
}

void sm2enc(unsigned char message[],bytestring *output,
	const point pb, const point g,
	const small a[S], const small b[S], 
	const P_field P_FIELD,
	const P_field n_field) {//pb 公钥
	small k[S];
	//test  k  4C62EEFD 6ECFC2B9 5B92FD6C 3D957514 8AFA1742 5546D490 18E5388D 49DD7B4F
	//small kt[S] = { 0x49DD7B4F,0x18E5388D,0x5546D490,0x8AFA1742,0x3D957514,0x5B92FD6C,0x6ECFC2B9,0x4C62EEFD };
	point *c1_,*c2_;
	bytestring *x2,*y2,*x2_y2,*t,*c3,*m;
	int klen = strlen(message);
	int flag = 1;
	int i;
a1:;
	do {
		for (i = 0; i < S; i++) {
			k[i] = (small)rand();//?a3
		}
	} while (cmp(n_field._P, S, k, S) != 1||sje(k,number_0));
	//memcpy(k, kt, sizeof(small)*S);
	c1_ = (point *)malloc(sizeof(point));
	memcpy(c1_, &g, sizeof(point));
	c2_ = (point *)malloc(sizeof(point));
	memcpy(c2_, &pb, sizeof(point));
	
#ifdef use_jacobi

	
	#ifndef use_mtfield
		point_affine_to_jacobi(c1_);
		point_affine_to_jacobi(c2_);
		pmul(c1_, k, &P_FIELD, a);//s*g
		pmul(c2_, k, &P_FIELD, a);//t*pa
	#endif
	#ifdef use_mtfield
		set_z(c1_);
		set_z(c2_);
		prtomt(c1_->x,&P_FIELD);
		prtomt(c1_->y,&P_FIELD);
		//prtomt(c1_->z,&P_FIELD);
		prtomt(c2_->x,&P_FIELD);
		prtomt(c2_->y,&P_FIELD);
		//prtomt(c2_->z,&P_FIELD);
		pmul(c1_, k, &P_FIELD, att_);//s*g
		pmul(c2_, k, &P_FIELD, att_);//t*pa
		mttopr(c1_->x,&P_FIELD);
		mttopr(c1_->z,&P_FIELD);
		mttopr(c1_->y,&P_FIELD);
		mttopr(c2_->z,&P_FIELD);
		mttopr(c2_->x,&P_FIELD);
		mttopr(c2_->y,&P_FIELD);
	#endif
	get_x(c1_, &P_FIELD, c1_->x);
	get_y(c1_, &P_FIELD, c1_->y);
	get_x(c2_, &P_FIELD, c2_->x);
	get_y(c2_, &P_FIELD, c2_->y);
#endif	

#ifndef use_jacobi
	pmul(c1_, k, &P_FIELD, a);
	pmul(c2_, k, &P_FIELD, a);
#endif	

	//c1=k*g
	//bytestring *c1 = (bytestring *)malloc(sizeof(bytestring));
	point_to_bytestring(output, *c1_);
	free(c1_);
	//point *s = (point *)malloc(sizeof(point));
	//memcpy(s, &pb, sizeof(point));
	//pmul(s, h, P_FIELD, a);
	//if (s->inf) {
		//printf("error");
		//exit(0);
	//}
	//free(s);
//k*pb
	x2 = (bytestring *)malloc(sizeof(bytestring));
	y2 = (bytestring *)malloc(sizeof(bytestring));
	x2_y2 = (bytestring *)malloc(sizeof(bytestring));

	memset(x2_y2, 0, sizeof(bytestring));
	//void int_to_bytestring(bytestring *s1, const small k[S])
	x2->length = SM3_HASH_SIZE;
	y2->length = SM3_HASH_SIZE;
	int_to_bytestring(x2, c2_->x);
	int_to_bytestring(y2, c2_->y);
	bytestring_cat(x2_y2, *x2);
	bytestring_cat(x2_y2, *y2);

	t = (bytestring *)malloc(sizeof(bytestring));
	t->length = klen;
	kdf(*x2_y2, t);
	free(x2_y2);

	for (i = 0; i < klen; i++) {
		if (t->s[i]) {
			flag = 0;
			break;
		}
	}
	if (flag) {
		goto a1;
	}
	//判断全0bitstring a5finish
	for (i = 0; i < klen; i++) {
		t->s[i] = t->s[i] ^ message[i];
	}

	bytestring_cat(output, *t);
	free(t);
	//a7
	c3 = (bytestring *)malloc(sizeof(bytestring));
	m = (bytestring *)malloc(sizeof(bytestring));
	memset(c3, 0, sizeof(bytestring));
	memset(m, 0, sizeof(bytestring));
	memcpy(m->s, message, sizeof(unsigned char)*klen);
	m->length = klen;
	bytestring_cat(c3, *x2);
	bytestring_cat(c3, *m);
	bytestring_cat(c3, *y2);
	free(x2);
	free(y2);
	m->length = SM3_HASH_SIZE;
	SM3Calc(c3->s, c3->length, m->s);
	bytestring_cat(output, *m);
	free(m);
	free(c3);
}

int sm2dec(unsigned char output[],bytestring input,
	const point pb, const point g,
	const small a[S], const small b[S], const small db[S],
	const P_field P_FIELD,
	const P_field n_field) {//pb 公钥

	point *p1 = (point *)malloc(sizeof(point));
	bytestring *x2 = (bytestring *)malloc(sizeof(bytestring));
	bytestring *y2 = (bytestring *)malloc(sizeof(bytestring));
	bytestring *x2_y2 = (bytestring *)malloc(sizeof(bytestring));
	bytestring *temp = (bytestring *)malloc(sizeof(bytestring));
	int i;
	int flag = 1;
	unsigned char *pointer = input.s;
	unsigned char u[SM3_HASH_SIZE];
	
	bytestring_to_point(input, p1);
	if (!checkpoint(*p1, a, b, &P_FIELD)) {
		printf("string c1 not satisfied curve equation");
		return 0;
	}
	//b2?
#ifdef use_jacobi
	point_affine_to_jacobi(p1);
	#ifndef use_mtfield	
	pmul(p1, db, &P_FIELD, a);//s*g	
	#endif
	#ifdef use_mtfield
		prtomt(p1->x,&P_FIELD);
		prtomt(p1->y,&P_FIELD);
		prtomt(p1->z,&P_FIELD);
		pmul(p1, db, &P_FIELD, att_);//s*g	
		mttopr(p1->x,&P_FIELD);
		mttopr(p1->z,&P_FIELD);
		mttopr(p1->y,&P_FIELD);

	#endif
	get_x(p1, &P_FIELD, p1->x);
	get_y(p1, &P_FIELD, p1->y);
#endif
	
#ifndef use_jacobi
	pmul(p1, db, &P_FIELD, a);
#endif


	memset(x2_y2, 0, sizeof(bytestring));
	//void int_to_bytestring(bytestring *s1, const small k[S])
	x2->length = SM3_HASH_SIZE;
	y2->length = SM3_HASH_SIZE;
	int_to_bytestring(x2, p1->x);
	int_to_bytestring(y2, p1->y);
	free(p1);
	bytestring_cat(x2_y2, *x2);
	bytestring_cat(x2_y2, *y2);

	//int klen = input.length - 3 * SM3_HASH_SIZE - 1;
	
	memset(temp, 0, sizeof(bytestring));
	temp->length = input.length - 3 * SM3_HASH_SIZE - 1;
	kdf(*x2_y2, temp);
	free(x2_y2);

	for (i = 0; i <temp->length; i++) {
		if (temp->s[i]) {
			flag = 0;
			break;
		}
	}
	if (flag) {
		printf("all 0 string");
		return 0;
	}

	pointer += 1 + 2 * SM3_HASH_SIZE;
	for (i = 0; i < temp->length; i++) {
		temp->s[i] = temp->s[i] ^ (*pointer);
		pointer++;
	}
	memset(u, 0, sizeof(unsigned char)*SM3_HASH_SIZE);
	bytestring_cat(x2, *temp);
	bytestring_cat(x2, *y2);
	SM3Calc(x2->s, x2->length, u);
	free(x2);
	free(y2);

	for (i = 0; i < SM3_HASH_SIZE; i++) {
		if (u[i] != *pointer) {
			printf("u not equal c3");
			free(temp);
			return 0;
		}
		pointer++;
	}
	memcpy(output, temp->s, temp->length);
	free(temp);
	return 1;
}

void get_da_p(small da[S],point *p,P_field *n_field,P_field *P_FIELD,small a[S],small b[S]) {
	int i;
	//do {
		do {
			for (i = 0; i < S; i++) {
				da[i] = (small)rand();//?a3
			}
		} while (cmp(n_field->_P, S, da, S) != 1 || sje(da, number_0));
		//dump_mem(da,S,"rand");
#ifndef use_mtfield
		point_affine_to_jacobi(p);
		pmul(p, da, P_FIELD, a);
#endif

#ifdef use_mtfield
		prtomt(p->x,P_FIELD);
		prtomt(p->y,P_FIELD);
		set_z(p);
		//prtomt(p->z,P_FIELD);
		//dump_mem(p->z,S,"z");
		pmul(p, da, P_FIELD, att_);
		mttopr(p->x,P_FIELD);
		mttopr(p->y,P_FIELD);
		mttopr(p->z,P_FIELD);
#endif
		
		get_x(p, P_FIELD, p->x);
		get_y(p, P_FIELD, p->y);
		//dump_mem(p->x,S,"pubkey->x");
		//dump_mem(p->y,S,"pubkey->y");
		//pmul_slide_affine(p, da, P_FIELD, a);
	//} while (!checkpoint(*p, a, b, P_FIELD));
}




