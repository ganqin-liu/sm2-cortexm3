#ifndef __SM2_H
#define	__SM2_H

#define S 8
#define _complement 0xFFFFFFFF
#define _bits_per_small 32
#define BYTESTRINGMAX 256


#define SPEEDSM2
//const size_t_global_work_size = 10 * BLOCK_SIZE;

#undef small
typedef unsigned int small;
typedef unsigned long long big;




union Big {
	struct {
		small l;
		small u;
	}_small;
	big _big;
};

typedef struct bytestring {
	int length;
	unsigned char s[BYTESTRINGMAX];
}bytestring;



typedef struct point {
	small x[S];
	small y[S];
	int inf;//1
	int coordinate;//0
	small z[S];//={ 0x00000000,0x00000000,0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000 } 

}point;



typedef struct _P_field {
	small _P[S];
	small _P_[S];//P'
	small _R2_MOD_P[S];
	small n0;
}P_field;

typedef struct curve {
	small a[S];
	small b[S];
	point g;
}curve;

int sm2check(small r_[S], small s_[S], 
	unsigned char message[], const bytestring entla, const bytestring ida, 
	const point pa, const point g, 
	const small a[S], const small b[S], const small da[S], 
	const P_field n_field, 
	const P_field P_FIELD);

void sm2sign(small rt[S], small st[S], 
	unsigned char message[], const bytestring entla, const bytestring ida, 
	const point pa, 
	const point g, 
	const small a[S], const small b[S], 
	const P_field n_field,
	const small da[S],
	const P_field P_FIELD);

int sm2dec(unsigned char output[],bytestring input,
	const point pb, const point g,
	const small a[S], const small b[S], const small db[S],
	const P_field P_FIELD,
	const P_field n_field);
	
void sm2enc(unsigned char message[],bytestring *output,
	const point pb, const point g,
	const small a[S], const small b[S], 
	const P_field P_FIELD,
	const P_field n_field);
void get_da_p(small da[S],point *p,P_field *n_field,P_field *P_FIELD,small a[S],small b[S]);
//void modadd(small t[S], const small T[S], const P_field *P_FIELD);
#endif

