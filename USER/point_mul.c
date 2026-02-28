#include "sm2.h"
#include <stdlib.h>

#define wnaf4_jacobi

#ifdef wnaf4_jacobi
void pmul(point *p1, const small k[S], const P_field *P_FIELD, const small a[S]) {//w=4
	point *temp = (point *)malloc(sizeof(point)*9);
	unsigned char k1[257];
	small c[9];
	int i;
	unsigned int  j, t,t1,t2;
	memset(k1,0,sizeof(char)*257);
	memcpy(c, k, sizeof(small)*S);
	c[8]=0;
	memcpy(temp + 1, p1, sizeof(point));
	memcpy(temp, p1, sizeof(point));
	pdouble_jacobi(temp, P_FIELD, a);
#ifdef SPEEDSM2
	//mttopr(temp->x,P_FIELD);
	//mttopr(temp->y,P_FIELD);
#endif	
	//dump_mem(temp->x,S,"double res->x");
	//dump_mem(temp->y,S,"double res->y");
	//预计算
	for (i=0;i<7;i++) {
		memcpy(temp + i + 2, temp, sizeof(point));
		padd_jacobi(temp + i + 2, temp + i + 1, P_FIELD);
	}
	//编码
	for(i=0;i<257;i++){
		j=i%32;
		t=i/32;
		t1=c[t]>>j;
		if(t1&0x01){
			if (0x10 & t1) {
					t2=t1&0x1F;
					k1[i]=(t2+1)/2;
					t2=t2<<j;
					t2=t2^0xFFFFFFFF;
					c[t]=c[t]&t2;
					t2=0x20<<j;
					c[t]=c[t]+t2;
					while(!c[t]){
						t++;
						c[t]++;
					}
				}
				else if (0x08 & t1) {
					t2=t1&0x0F;
					k1[i]=(t2+1)/2;
					t2=t2<<j;
					t2=t2^0xFFFFFFFF;
					c[t]=c[t]&t2;
				}
				else if (0x04 & t1) {
					t2=t1&0x07;
					k1[i]=(t2+1)/2;
					t2=t2<<j;
					t2=t2^0xFFFFFFFF;
					c[t]=c[t]&t2;
				}
				else if(0x02&t1){
					t2=t1&0x03;
					k1[i]=2;
					t2=t2<<j;
					t2=t2^0xFFFFFFFF;
					c[t]=c[t]&t2;
				}
				else{
					t2=1;
					k1[i]=1;
					t2=t2<<j;
					t2=t2^0xFFFFFFFF;
					c[t]=c[t]&t2;
				}
		}
	}
	//naf
	p1->inf=1;
	for(i=256;i>=0;i--){
		pdouble_jacobi(p1, P_FIELD, a);
		if(k1[i]){
			if(k1[i]<9){
				padd_jacobi(p1, temp + k1[i], P_FIELD);
				//padd(p1,*(temp+k1[i]),P_FIELD,a);
			}
			else{
				t2=17-k1[i];
				memcpy(temp, temp + t2, sizeof(point));
				memcpy(temp->y, P_FIELD->_P, sizeof(small)*S);
				sub_carry_h(temp->y, (temp + t2)->y);
				padd_jacobi(p1, temp, P_FIELD);
				//padd(p1, *temp, P_FIELD, a);
			}
		}
	}
	free(temp);
}
#endif

#ifdef wnaf5_jacobi
void pmul(point *p1, const small k[S], const P_field *P_FIELD, const small a[S]) {//w=5
	point *temp = (point *)malloc(sizeof(point)*17);
	unsigned char k1[257];
	small c[9];
	int i;
	unsigned int  j, t,t1,t2;
	memset(k1,0,sizeof(char)*257);
	memcpy(c, k, sizeof(small)*S);
	c[8]=0;
	memcpy(temp + 1, p1, sizeof(point));
	memcpy(temp, p1, sizeof(point));
	pdouble_jacobi(temp, P_FIELD, a);
	//预计算
	for (i=0;i<15;i++) {
		memcpy(temp + i + 2, temp, sizeof(point));
		padd_jacobi(temp + i + 2, temp + i + 1, P_FIELD);
	}
	//编码
	for(i=0;i<257;i++){
		j=i%32;
		t=i/32;
		t1=c[t]>>j;
		if(t1&0x01){
			if (0x20 & t1) {
					t2=t1&0x3F;
					k1[i]=(t2+1)/2;
					t2=t2<<j;
					t2=t2^0xFFFFFFFF;
					c[t]=c[t]&t2;
					t2=0x40<<j;
					c[t]=c[t]+t2;
					while(!c[t]){
						t++;
						c[t]++;
					}
				}
				else if (0x10& t1) {
					t2=t1&0x1F;
					k1[i]=(t2+1)/2;
					t2=t2<<j;
					t2=t2^0xFFFFFFFF;
					c[t]=c[t]&t2;
				}
				else if (0x08 & t1) {
					t2=t1&0x0F;
					k1[i]=(t2+1)/2;
					t2=t2<<j;
					t2=t2^0xFFFFFFFF;
					c[t]=c[t]&t2;
				}
				else if (0x04 & t1) {
					t2=t1&0x07;
					k1[i]=(t2+1)/2;
					t2=t2<<j;
					t2=t2^0xFFFFFFFF;
					c[t]=c[t]&t2;
				}
				else if(0x02&t1){
					t2=t1&0x03;
					k1[i]=2;
					t2=t2<<j;
					t2=t2^0xFFFFFFFF;
					c[t]=c[t]&t2;
				}
				else{
					t2=1;
					k1[i]=1;
					t2=t2<<j;
					t2=t2^0xFFFFFFFF;
					c[t]=c[t]&t2;
				}
		}
	}
	//naf
	p1->inf=1;
	for(i=256;i>=0;i--){
		pdouble_jacobi(p1, P_FIELD, a);
		if(k1[i]){
			if(k1[i]<17){
				padd_jacobi(p1, temp + k1[i], P_FIELD);
				//padd(p1,*(temp+k1[i]),P_FIELD,a);
			}
			else{
				t2=33-k1[i];
				memcpy(temp, temp + t2, sizeof(point));
				memcpy(temp->y, P_FIELD->_P, sizeof(small)*S);
				sub_carry_h(temp->y, (temp + t2)->y);
				padd_jacobi(p1, temp, P_FIELD);
				//padd(p1, *temp, P_FIELD, a);
			}
		}
	}
	free(temp);
}
#endif

#ifdef slide4_jacobi
void pmul(point *p1, const small k[S], const P_field *P_FIELD, const small a[S]) {//w=4
	point *temp = (point *)malloc(sizeof(point) * 9);
	//memset(temp, 0, sizeof(point) * 17);
	small c[S], c1;
	int i, j, t, t1;
	memcpy(c, k, sizeof(small)*S);
	memcpy(temp + 1, p1, sizeof(point));
	memcpy(temp, p1, sizeof(point));
	//padd(temp, *p1, P_FIELD, a);
	pdouble_jacobi(temp, P_FIELD, a);
	for (i = 0; i<7; i++) {
		memcpy(temp + i + 2, temp, sizeof(point));
		//padd(temp + i + 2, *(temp + i + 1), P_FIELD, a);
		padd_jacobi(temp + i + 2, temp + i + 1, P_FIELD);
	}
	p1->inf = 1;

	for (i = S - 1; i >= 0; i--) {
		for (j = 0; j <_bits_per_small;) {
			if (0x80000000 & c[i]) {
				if (0x10000000 & c[i]) {
					t = 4;
				}
				else if (0x20000000 & c[i]) {
					t = 3;
				}
				else if (0x40000000 & c[i]) {
					t = 2;
				}
				else {
					t = 1;
				}
				c1 = ((c[i] >> (32 - t)) + 1) / 2;
				for (t1 = 0; t1 < t; t1++) {
					//padd(p1, *p1, P_FIELD, a);
					pdouble_jacobi(p1, P_FIELD, a);
				}
				//padd(p1, *(temp + c1), P_FIELD, a);
				padd_jacobi(p1, temp + c1, P_FIELD);
				c[i] = c[i] << t;
				j = j + t;
			}
			else {
				//padd(p1, *p1, P_FIELD, a);
				pdouble_jacobi(p1, P_FIELD, a);
				c[i] = c[i] << 1;
				j++;
			}
		}
	}
	free(temp);
}
#endif

#ifdef slide5_jacobi
void pmul(point *p1, const small k[S], const P_field *P_FIELD, const small a[S]) {//w=5
	point *temp = (point *)malloc(sizeof(point) * 17);
	//memset(temp, 0, sizeof(point) * 17);
	small c[S], c1;
	int i, j, t, t1;
	memcpy(c, k, sizeof(small)*S);
	memcpy(temp + 1, p1, sizeof(point));
	memcpy(temp, p1, sizeof(point));
	//padd(temp, *p1, P_FIELD, a);
	pdouble_jacobi(temp, P_FIELD, a);
	for (i = 0; i<15; i++) {
		memcpy(temp + i + 2, temp, sizeof(point));
		//padd(temp + i + 2, *(temp + i + 1), P_FIELD, a);
		padd_jacobi(temp + i + 2, temp + i + 1, P_FIELD);
	}
	p1->inf = 1;

	for (i = S - 1; i >= 0; i--) {
		for (j = 0; j <_bits_per_small;) {
			if (0x80000000 & c[i]) {
				if (0x08000000 & c[i]) {
					t = 5;
				}
				else if (0x10000000 & c[i]) {
					t = 4;
				}
				else if (0x20000000 & c[i]) {
					t = 3;
				}
				else if (0x40000000 & c[i]) {
					t = 2;
				}
				else {
					t = 1;
				}
				c1 = ((c[i] >> (32 - t)) + 1) / 2;
				for (t1 = 0; t1 < t; t1++) {
					//padd(p1, *p1, P_FIELD, a);
					pdouble_jacobi(p1, P_FIELD, a);
				}
				//padd(p1, *(temp + c1), P_FIELD, a);
				padd_jacobi(p1, temp + c1, P_FIELD);
				c[i] = c[i] << t;
				j = j + t;
			}
			else {
				//padd(p1, *p1, P_FIELD, a);
				pdouble_jacobi(p1, P_FIELD, a);
				c[i] = c[i] << 1;
				j++;
			}
		}
	}
	free(temp);
}
#endif

#ifdef bitop_jacobi
void pmul(point *p1, const small k[S], const P_field *P_FIELD, const small a[S]) {//二进制展开 高到低 
	int i,j;
	small c[S];
	point *temp = (point *)malloc(sizeof(point));
	memset(temp, 0, sizeof(point));
	memcpy(c, k, sizeof(small)*S);
	temp->inf = 1;
	//int l = S*_bits_per_small;

	//int i;
	for (i = S-1; i >=0; i--) {
		//int j;
		for (j = 0; j <_bits_per_small; j++) {
			pdouble_jacobi(temp,P_FIELD,a);
			//padd(temp, *temp, P_FIELD, a);
			if (0x80000000 & c[i]) {
				padd_jacobi(temp, p1, P_FIELD);
			}
			c[i] = c[i] << 1;
		}
	}
	memcpy(p1, temp, sizeof(point));
	free(temp);
}
#endif

#ifdef slide5_affine
void pmul(point *p1, const small k[S], const P_field *P_FIELD, const small a[S]) {
	point *temp = (point *)malloc(sizeof(point)*17);
	//memset(temp, 0, sizeof(point)*17);
	small c[S],c1;
	int i, j, t,t1;
	memcpy(c, k, sizeof(small)*S);

	memcpy(temp + 1, p1, sizeof(point));
	memcpy(temp, p1, sizeof(point));
	padd(temp, *p1, P_FIELD, a);
	for (i=0;i<15;i++) {
		memcpy(temp + i + 2, temp, sizeof(point));
		padd(temp + i + 2, *(temp + i + 1), P_FIELD, a);
	}

	p1->inf = 1;
	for (i = S - 1; i >= 0; i--) {
		for (j = 0; j <_bits_per_small;) {

			if (0x80000000 & c[i]) {
				if (0x08000000 & c[i]) {
					t = 5;
				}
				else if (0x10000000 & c[i]) {
					t = 4;
				}
				else if (0x20000000 & c[i]) {
					t = 3;
				}
				else if (0x40000000 & c[i]) {
					t = 2;
				}
				else {
					t = 1;
				}
				c1 = ((c[i] >> (32 - t))+1)/2;
				for (t1 = 0; t1 < t; t1++) {
					padd(p1, *p1, P_FIELD, a);
				}
				padd(p1, *(temp + c1), P_FIELD, a);
				c[i] = c[i] << t;
				j = j + t;
			}
			else {
				padd(p1, *p1, P_FIELD, a);
				c[i] = c[i] << 1;
				j++;
			}
		}
	}
}
#endif

#ifdef wnaf5_affine
void pmul_wnaf(point *p1, const small k[S], const P_field *P_FIELD, const small a[S]) {
	point *temp = (point *)malloc(sizeof(point)*17);
	unsigned char k1[257];
	small c[9];
	int i;
	unsigned int  j, t,t1,t2;
	memset(k1,0,sizeof(char)*257);
	memcpy(c, k, sizeof(small)*S);

	memcpy(temp + 1, p1, sizeof(point));
	memcpy(temp, p1, sizeof(point));
	padd(temp, *p1, P_FIELD, a);
	//预计算
	for (i=0;i<15;i++) {
		memcpy(temp + i + 2, temp, sizeof(point));
		padd(temp + i + 2, *(temp + i + 1), P_FIELD, a);
	}
	//编码
	for(i=0;i<257;i++){
		j=i%32;
		t=i/32;
		t1=c[t]>>j;
		if(t1&0x01){
			if (0x20 & t1) {
					t2=t1&0x3F;
					k1[i]=(t2+1)/2;
					t2=t2<<j;
					t2=t2^0xFFFFFFFF;
					c[t]=c[t]&t2;
					t2=0x40<<j;
					c[t]=c[t]+t2;
					while(!c[t]){
						t++;
						c[t]++;
					}
				}
				else if (0x10& t1) {
					t2=t1&0x1F;
					k1[i]=(t2+1)/2;
					t2=t2<<j;
					t2=t2^0xFFFFFFFF;
					c[t]=c[t]&t2;
				}
				else if (0x08 & t1) {
					t2=t1&0x0F;
					k1[i]=(t2+1)/2;
					t2=t2<<j;
					t2=t2^0xFFFFFFFF;
					c[t]=c[t]&t2;
				}
				else if (0x04 & t1) {
					t2=t1&0x07;
					k1[i]=(t2+1)/2;
					t2=t2<<j;
					t2=t2^0xFFFFFFFF;
					c[t]=c[t]&t2;
				}
				else if(0x02&t1){
					t2=t1&0x03;
					k1[i]=2;
					t2=t2<<j;
					t2=t2^0xFFFFFFFF;
					c[t]=c[t]&t2;
				}
				else{
					t2=1;
					k1[i]=1;
					t2=t2<<j;
					t2=t2^0xFFFFFFFF;
					c[t]=c[t]&t2;
				}
		}
	}
	//naf
	p1->inf=1;
	for(i=256;i>=0;i--){
		padd(p1,*p1,P_FIELD,a);
		if(k1[i]){
			if(k1[i]<17){
				padd(p1,*(temp+k1[i]),P_FIELD,a);
			}
			else{
				t2=33-k1[i];
				memcpy(temp, temp + t2, sizeof(point));
				memcpy(temp->y, P_FIELD->_P, sizeof(small)*S);
				sub_carry_h(temp->y, (temp + t2)->y);
				padd(p1, *temp, P_FIELD, a);
			}
		}
	}
	free(temp);
}
#endif

#ifdef bitop_affine
void pmul(point *p1, const small k[S], const P_field *P_FIELD, const small a[S]) {//二进制展开 高到低 
	int i,j;
	small c[S];
	point *temp = (point *)malloc(sizeof(point));
	memset(temp, 0, sizeof(point));
	memcpy(c, k, sizeof(small)*S);
	temp->inf = 1;
	//int l = S*_bits_per_small;

	//int i;
	for (i = S-1; i >=0; i--) {
		//int j;
		for (j = 0; j <_bits_per_small; j++) {
			padd(temp, *temp, P_FIELD, a);
			if (0x80000000 & c[i]) {
				padd(temp, *p1, P_FIELD, a);
			}
			c[i] = c[i] << 1;
		}
	}
	memcpy(p1, temp, sizeof(point));
	free(temp);
}
#endif

#if 0

void pmul1(point *p1, const small k[S], const P_field *P_FIELD, const small a[S]) {//二进制展开 低到高 
	int i,j;
	small c[S];
	point *temp=(point *)malloc(sizeof(point));
	memset(temp, 0, sizeof(point));

	memcpy(c, k, sizeof(small)*S);
	temp->inf = 1;
	//int l = S*_bits_per_small;

	//int i;
	for (i =0; i <S; i++) {
		//int j;
		for (j = 0; j <_bits_per_small ; j++) {
			if (0x00000001 & c[i]) {
				padd(temp, *p1, P_FIELD, a);
			}
			padd(p1, *p1, P_FIELD, a);
			c[i]=c[i] >> 1;
		}
	}
	memcpy(p1, temp, sizeof(point));
	free(temp);
}

#endif
