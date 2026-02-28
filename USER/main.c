//#include "sys.h"
#include "usart.h"
//#include "stdio.h"
#include <stdlib.h>
#include "sm2.h"
#include "sm3.h"
#include <string.h>
#include <math.h>
 

void sic() {

	P_field P_FIELD = { { 0x08F1DFC3,0x722EDB8B,0x5C45517D,0x45728391,0xBF6FF7DE,0xE8B92435,0x4C044F18,0x8542D69E },{ 0x50f77715,0xa2a0380c,0x9c2e9d06, 0x3b8465bc, 0x2c08dd0d, 0x7c85e287, 0x117b91a8, 0xace8c019},{ 0xf6de18f2,0x3d579c46,0x3fc9c636,0xeb372da8,0x90d8c66c,0xee4d87da,0x283cd96a,0x0ae55229},0x50f77715 };
	//8542D69E 4C044F18 E8B92435 BF6FF7DE 45728391 5C45517D 722EDB8B 08F1DFC3
	//	P_FIELD._P[S]={0x08F1DFC3,0x722EDB8B,0x5C45517D,0x45728391,0xBF6FF7DE,0xE8B92435,0x4C044F18,0x8542D69E};
	//787968B4 FA32C3FD 2417842E 73BBFEFF 2F3C848B 6831D7E0 EC65228B 3937E498
        //                                                                                                                                                                                                 m2=0ae55229 283cd96a ee4d87da 90d8c66c eb372da8 3fc9c636 3d579c46 f6de18f2

	small a[S] = { 0x3937E498,0xEC65228B,0x6831D7E0,0x2F3C848B,0x73BBFEFF,0x2417842E,0xFA32C3FD,0x787968B4 };
	//63E4C6D3 B23B0C84 9CF84241 484BFE48 F61D59A5 B16BA06E 6E12D1DA 27C5249A
	small b[S] = { 0x27C5249A,0x6E12D1DA,0xB16BA06E,0xF61D59A5,0x484BFE48,0x9CF84241,0xB23B0C84,0x63E4C6D3 };

	point g = { { 0x7FEDD43D,0x4C4E6C14,0xADD50BDC,0x32220B3B,0xC3CC315E,0x746434EB,0x1B62EAB6,0x421DEBD6 },{ 0xE46E09A2,0xA85841B9,0xBFA36EA1,0xE5D7FDFC,0x153B70C4,0xD47349D2,0xCBB42C07,0x0680512B },0,0,{ 0x00000000,0x00000000,0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000 } };
	//421DEBD6 1B62EAB6 746434EB C3CC315E 32220B3B ADD50BDC 4C4E6C14 7FEDD43D
	//	g.x[S]={0x7FEDD43D,0x4C4E6C14,0xADD50BDC,0x32220B3B,0xC3CC315E,0x746434EB,0x1B62EAB6,0x421DEBD6};
	//0680512B CBB42C07 D47349D2 153B70C4 E5D7FDFC BFA36EA1 A85841B9 E46E09A2
	//	g.y[S]={0xE46E09A2,0xA85841B9,0xBFA36EA1,0xE5D7FDFC,0x53B70C4,0xD47349D2,0xCBB42C07,0x0680512B};
	//n  8542D69E 4C044F18 E8B92435 BF6FF7DD 29772063 0485628D 5AE74EE7 C32E79B7
	//n`                                                                                                             20e365ee c8be957d 1c68f789 2719f189 b89e29e8 bd53bf73 0de3063e 62f54bf9
	//n2p                                                                                                                                                                                                    623cd33a f648f57f bcc00bdb e3d0dcc3 d545f52a 3adc0b84 ce212b94 1127d053
	P_field n_field = { {0xC32E79B7,0x5AE74EE7,0x0485628D,0x29772063,0xBF6FF7DD,0xE8B92435,0x4C044F18,0x8542D69E},{0x62f54bf9,0x0de3063e,0xbd53bf73,0xb89e29e8,0x2719f189,0x1c68f789,0xc8be957d,0x20e365ee},{0x1127d053,0xce212b94,0x3adc0b84,0xd545f52a,0xe3d0dcc3,0xbcc00bdb,0xf648f57f,0x623cd33a},0x62f54bf9 };
	//128B2FA8 BD433C6C 068C8D80 3DFF7979 2A519A55 171B1B65 0C23661D 15897263  128B2FA8 BD433C6C 068C8D80 3DFF7979 2A519A55 171B1B65 0C23661D 15897263
	small da[S] = { 0x15897263,0x0C23661D,0x171B1B65,0x2A519A55,0x3DFF7979,0x068C8D80,0xBD433C6C,0x128B2FA8 };

	point pa = { { 0x4DF2548A,0xE97C04FF,0xA5844495,0x02BB79E2,0x825BE462,0x471BEE11,0x8AA0F119,0x0AE4C779 },{ 0xB798E857,0xA9FE0C6B,0xA176D684,0x07353E53,0x17B7F16F,0x6352A73C,0x8F1CD4E1,0x7C0240F8 },0,0,{ 0x00000000,0x00000000,0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000 } };
	//	0AE4C779 8AA0F119 471BEE11 825BE462 02BB79E2 A5844495 E97C04FF 4DF2548A
	//	pa.x[S]={0x4DF2548A,0xE97C04FF,0xA5844495,0x02BB79E2,0x825BE462,0x471BEE11,0x8AA0F119,0x0AE4C779};
	//7C0240F8 8F1CD4E1 6352A73C 17B7F16F 07353E53 A176D684 A9FE0C6B B798E857
	//	pa.y[S]={0xB798E857,0xA9FE0C6B,0xA176D684,0x07353E53,0x17B7F16F,0x6352A73C,0x8F1CD4E1,0x7C0240F8};
	//414C 49434531 32334059 41484F4F 2E434F4D    ALICE123@YAHOO.COM
	bytestring entla = { 2,{ (char)0x00,(char)0x90 } };
	bytestring ida = { 18,"ALICE123@YAHOO.COM" };

	//void sm2sign(small rt[S],small st[S],unsigned char message[],const small entla[S],const small ida[S],const point pa,const point g,const small a[S],const small b[S],const small da[S],const P_field P_FIELD){ 
	small rt[S], st[S];
	unsigned char message[_bits_per_small] = "message digest";
	int i;
	

	sm2sign(rt, st, message, entla, ida, pa, g, a, b, n_field, da, P_FIELD);

	//test
	printf("r=");
	for (i = S - 1; i >= 0; i--) {

		printf("%02x ", rt[i]);
	}
	printf("\n");
	//test point3 r=?
	//test
	printf("s=");
	for (i = S - 1; i >= 0; i--) {

		printf("%02x ", st[i]);
	}
	printf("\n");

	if (sm2check(rt,st,message,entla,ida,pa,g,a,b,da,n_field,P_FIELD)) {
		printf("check success");
	}
}

void enctest() {
	P_field P_FIELD = { { 0x08F1DFC3,0x722EDB8B,0x5C45517D,0x45728391,0xBF6FF7DE,0xE8B92435,0x4C044F18,0x8542D69E },{ 0x50f77715,0xa2a0380c,0x9c2e9d06, 0x3b8465bc, 0x2c08dd0d, 0x7c85e287, 0x117b91a8, 0xace8c019 },{ 0xf6de18f2,0x3d579c46,0x3fc9c636,0xeb372da8,0x90d8c66c,0xee4d87da,0x283cd96a,0x0ae55229 },0x50f77715 };
	//8542D69E 4C044F18 E8B92435 BF6FF7DE 45728391 5C45517D 722EDB8B 08F1DFC3
	//	P_FIELD._P[S]={0x08F1DFC3,0x722EDB8B,0x5C45517D,0x45728391,0xBF6FF7DE,0xE8B92435,0x4C044F18,0x8542D69E};
	//787968B4 FA32C3FD 2417842E 73BBFEFF 2F3C848B 6831D7E0 EC65228B 3937E498
	//m2 = 0ae55229 283cd96a ee4d87da 90d8c66c eb372da8 3fc9c636 3d579c46 f6de18f2

	small a[S] = { 0x3937E498,0xEC65228B,0x6831D7E0,0x2F3C848B,0x73BBFEFF,0x2417842E,0xFA32C3FD,0x787968B4 };
	//63E4C6D3 B23B0C84 9CF84241 484BFE48 F61D59A5 B16BA06E 6E12D1DA 27C5249A
	small b[S] = { 0x27C5249A,0x6E12D1DA,0xB16BA06E,0xF61D59A5,0x484BFE48,0x9CF84241,0xB23B0C84,0x63E4C6D3 };

	point g = { { 0x7FEDD43D,0x4C4E6C14,0xADD50BDC,0x32220B3B,0xC3CC315E,0x746434EB,0x1B62EAB6,0x421DEBD6 },{ 0xE46E09A2,0xA85841B9,0xBFA36EA1,0xE5D7FDFC,0x153B70C4,0xD47349D2,0xCBB42C07,0x0680512B },0,0,{ 0x00000000,0x00000000,0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000 } };
	//421DEBD6 1B62EAB6 746434EB C3CC315E 32220B3B ADD50BDC 4C4E6C14 7FEDD43D
	//	g.x[S]={0x7FEDD43D,0x4C4E6C14,0xADD50BDC,0x32220B3B,0xC3CC315E,0x746434EB,0x1B62EAB6,0x421DEBD6};
	//0680512B CBB42C07 D47349D2 153B70C4 E5D7FDFC BFA36EA1 A85841B9 E46E09A2
	//	g.y[S]={0xE46E09A2,0xA85841B9,0xBFA36EA1,0xE5D7FDFC,0x53B70C4,0xD47349D2,0xCBB42C07,0x0680512B};
	//n  8542D69E 4C044F18 E8B92435 BF6FF7DD 29772063 0485628D 5AE74EE7 C32E79B7
	//n`                                                                                                             20e365ee c8be957d 1c68f789 2719f189 b89e29e8 bd53bf73 0de3063e 62f54bf9
	//n2p                                                                                                                                                                                                    623cd33a f648f57f bcc00bdb e3d0dcc3 d545f52a 3adc0b84 ce212b94 1127d053
	P_field n_field = { { 0xC32E79B7,0x5AE74EE7,0x0485628D,0x29772063,0xBF6FF7DD,0xE8B92435,0x4C044F18,0x8542D69E },{ 0x62f54bf9,0x0de3063e,0xbd53bf73,0xb89e29e8,0x2719f189,0x1c68f789,0xc8be957d,0x20e365ee },{ 0x1127d053,0xce212b94,0x3adc0b84,0xd545f52a,0xe3d0dcc3,0xbcc00bdb,0xf648f57f,0x623cd33a },0x62f54bf9 };
	//1649AB77 A00637BD 5E2EFE28 3FBF3535 34AA7F7C B89463F2 08DDBC29 20BB0DA0
	small db[S] = {0x20BB0DA0 ,0x08DDBC29 ,0xB89463F2 ,0x34AA7F7C ,0x3FBF3535 ,0x5E2EFE28 ,0xA00637BD ,0x1649AB77 };
	//xb=435B39CC A8F3B508 C1488AFC 67BE491A 0F7BA07E 581A0E48 49A5CF70 628A7E0A
	//                                                                                yb=75DDBA78 F15FEECB 4C7895E2 C1CDF5FE 01DEBB2C DBADF453 99CCF77B BA076A42
	point pb = { {0x628A7E0A ,0x49A5CF70 ,0x581A0E48 ,0x0F7BA07E ,0x67BE491A ,0xC1488AFC ,0xA8F3B508 ,0x435B39CC } ,{0xBA076A42 ,0x99CCF77B ,0xDBADF453 ,0x01DEBB2C ,0xC1CDF5FE ,0x4C7895E2 ,0xF15FEECB ,0x75DDBA78 },0,0,{ 0x00000000,0x00000000,0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000 } };
	unsigned char message[] = "encryption standard";
	unsigned char dec1[256];
	int i;
	bytestring *output = (bytestring *)malloc(sizeof(bytestring));
	memset(output, 0, sizeof(unsigned char) * 256);
	sm2enc(message, output, pb, g, a, b, P_FIELD,n_field);

	for (i = 0; i<output->length; i++) {
		printf("%02x", output->s[i]);
		if ((i + 1) % 4 == 0) {
			printf(" ");
		}
	}

	memset(dec1, 0, sizeof(unsigned char) * 256);
	if (sm2dec(dec1,*output,pb,g,a,b,db,P_FIELD,n_field)) {
		printf("\n data:   ");
		for (i = 0; dec1[i] != '\0'; i++) {
			printf("%c", dec1[i]);
		}
	}
}

void enctest_ms() {
	P_field P_FIELD = { { 0xFFFFFFFF,0xFFFFFFFF,0x0,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFE },{ 0x00000001,0x00000000,0x00000001, 0xffffffff, 0x00000000, 0xfffffffe, 0x00000001, 0xfffffffc },{ 0x00000003,0x00000002,0xffffffff,0x00000002,0x00000001,0x00000001,0x00000002,0x00000004 },1 };
	//8542D69E 4C044F18 E8B92435 BF6FF7DE 45728391 5C45517D 722EDB8B 08F1DFC3         fffffffc 00000001 fffffffe 00000000 ffffffff 00000001 00000000 00000001                                                       4 00000002 00000001 00000001 00000002 ffffffff 00000002 00000003
	//	P_FIELD._P[S]={0x08F1DFC3,0x722EDB8B,0x5C45517D,0x45728391,0xBF6FF7DE,0xE8B92435,0x4C044F18,0x8542D69E};
	//787968B4 FA32C3FD 2417842E 73BBFEFF 2F3C848B 6831D7E0 EC65228B 3937E498
	//                                                                                                                                                                                                 m2=0ae55229 283cd96a ee4d87da 90d8c66c eb372da8 3fc9c636 3d579c46 f6de18f2

	small a[S] = { 0xFFFFFFFC,0xFFFFFFFF,0x00000000,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFE };
	//63E4C6D3 B23B0C84 9CF84241 484BFE48 F61D59A5 B16BA06E 6E12D1DA 27C5249A
	small b[S] = { 0x4D940E93,0xDDBCBD41,0x15AB8F92,0xF39789F5,0xCF6509A7,0x4D5A9E4B,0x9D9F5E34,0x28E9FA9E };

	point g = { { 0x334C74C7,0x715A4589,0xF2660BE1,0x8FE30BBF,0x6A39C994,0x5F990446,0x1F198119,0x32C4AE2C },{ 0x2139F0A0,0x02DF32E5,0xC62A4740,0xD0A9877C,0x6B692153,0x59BDCEE3,0xF4F6779C,0xBC3736A2 },0,0,{ 0x00000000,0x00000000,0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000 } };
	//421DEBD6 1B62EAB6 746434EB C3CC315E 32220B3B ADD50BDC 4C4E6C14 7FEDD43D
	//	g.x[S]={0x7FEDD43D,0x4C4E6C14,0xADD50BDC,0x32220B3B,0xC3CC315E,0x746434EB,0x1B62EAB6,0x421DEBD6};BC3736A2 F4F6779C 59BDCEE3 6B692153 D0A9877C C62A4740 02DF32E5 2139F0A0
	//0680512B CBB42C07 D47349D2 153B70C4 E5D7FDFC BFA36EA1 A85841B9 E46E09A2
	//	g.y[S]={0xE46E09A2,0xA85841B9,0xBFA36EA1,0xE5D7FDFC,0x53B70C4,0xD47349D2,0xCBB42C07,0x0680512B};
	//n  8542D69E 4C044F18 E8B92435 BF6FF7DD 29772063 0485628D 5AE74EE7 C32E79B7
	//n`                                                                                                             20e365ee c8be957d 1c68f789 2719f189 b89e29e8 bd53bf73 0de3063e 62f54bf9
	//n2p                                                                                                                                                                                                    623cd33a f648f57f bcc00bdb e3d0dcc3 d545f52a 3adc0b84 ce212b94 1127d053
	P_field n_field = { { 0x39D54123,0x53BBF409,0x21C6052B,0x7203DF6B,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFE },{ 0x72350975,0x327f9e88,0xfc8319a5,0xdf1e8d34,0xb08941d4,0x2b0068d3,0x82e4c7bc,0x6f39132f },{ 0x7c114f20,0x901192af,0xde6fa2fa,0x3464504a,0x3affe0d4,0x620fc84c,0xa22b3d3b,0x1eb5e412 },0x72350975 };
	//                                                                                                                6f39132f 82e4c7bc 2b0068d3 b08941d4 df1e8d34 fc8319a5 327f9e88 72350975   1eb5e412 a22b3d3b 620fc84c 3affe0d4 3464504a de6fa2fa 901192af 7c114f20

	small db[S];
	int i;
	point *pb = (point *)malloc(sizeof(point));
	//small db[S] = {0x20BB0DA0 ,0x08DDBC29 ,0xB89463F2 ,0x34AA7F7C ,0x3FBF3535 ,0x5E2EFE28 ,0xA00637BD ,0x1649AB77 };
	//xb=435B39CC A8F3B508 C1488AFC 67BE491A 0F7BA07E 581A0E48 49A5CF70 628A7E0A
	//                                                                                yb=75DDBA78 F15FEECB 4C7895E2 C1CDF5FE 01DEBB2C DBADF453 99CCF77B BA076A42
	//point pb = { {0x628A7E0A ,0x49A5CF70 ,0x581A0E48 ,0x0F7BA07E ,0x67BE491A ,0xC1488AFC ,0xA8F3B508 ,0x435B39CC } ,{0xBA076A42 ,0x99CCF77B ,0xDBADF453 ,0x01DEBB2C ,0xC1CDF5FE ,0x4C7895E2 ,0xF15FEECB ,0x75DDBA78 },0,0,{ 0x00000000,0x00000000,0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000 } };
	unsigned char message[] = "encryption standard";
	unsigned char dec1[256];
	//int i;
	
	bytestring *output = (bytestring *)malloc(sizeof(bytestring));
	memcpy(pb, &g, sizeof(point));
	//void get_da_p(small da[S],point *p,P_field *n_field,P_field *P_FIELD,small a[S],small b[S])
	get_da_p(db, pb, &n_field, &P_FIELD, a, b);
	memset(output, 0, sizeof(unsigned char) * 256);
	sm2enc(message, output, *pb, g, a, b, P_FIELD,n_field);

	for (i = 0; i<output->length; i++) {
		printf("%02x", output->s[i]);
		if ((i + 1) % 4 == 0) {
			printf(" ");
		}
	}

	memset(dec1, 0, sizeof(unsigned char) * 256);
	if (sm2dec(dec1,*output,*pb,g,a,b,db,P_FIELD,n_field)) {
		printf("\n data:   ");
		for (i = 0; dec1[i] != '\0'; i++) {
			printf("%c", dec1[i]);
		}
	}
}


void sic_ms() {
	P_field P_FIELD = { { 0xFFFFFFFF,0xFFFFFFFF,0x0,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFE },{ 0x00000001,0x00000000,0x00000001, 0xffffffff, 0x00000000, 0xfffffffe, 0x00000001, 0xfffffffc },{ 0x00000003,0x00000002,0xffffffff,0x00000002,0x00000001,0x00000001,0x00000002,0x00000004 },1 };
	//8542D69E 4C044F18 E8B92435 BF6FF7DE 45728391 5C45517D 722EDB8B 08F1DFC3         fffffffc 00000001 fffffffe 00000000 ffffffff 00000001 00000000 00000001                                                       4 00000002 00000001 00000001 00000002 ffffffff 00000002 00000003
	//	P_FIELD._P[S]={0x08F1DFC3,0x722EDB8B,0x5C45517D,0x45728391,0xBF6FF7DE,0xE8B92435,0x4C044F18,0x8542D69E};
	//787968B4 FA32C3FD 2417842E 73BBFEFF 2F3C848B 6831D7E0 EC65228B 3937E498
	//                                                                                                                                                                                                 m2=0ae55229 283cd96a ee4d87da 90d8c66c eb372da8 3fc9c636 3d579c46 f6de18f2

	small a[S] = { 0xFFFFFFFC,0xFFFFFFFF,0x00000000,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFE };
	//63E4C6D3 B23B0C84 9CF84241 484BFE48 F61D59A5 B16BA06E 6E12D1DA 27C5249A
	small b[S] = { 0x4D940E93,0xDDBCBD41,0x15AB8F92,0xF39789F5,0xCF6509A7,0x4D5A9E4B,0x9D9F5E34,0x28E9FA9E };

	point g = { { 0x334C74C7,0x715A4589,0xF2660BE1,0x8FE30BBF,0x6A39C994,0x5F990446,0x1F198119,0x32C4AE2C },{ 0x2139F0A0,0x02DF32E5,0xC62A4740,0xD0A9877C,0x6B692153,0x59BDCEE3,0xF4F6779C,0xBC3736A2 },0,0,{ 0x00000000,0x00000000,0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000 } };
	//421DEBD6 1B62EAB6 746434EB C3CC315E 32220B3B ADD50BDC 4C4E6C14 7FEDD43D
	//	g.x[S]={0x7FEDD43D,0x4C4E6C14,0xADD50BDC,0x32220B3B,0xC3CC315E,0x746434EB,0x1B62EAB6,0x421DEBD6};BC3736A2 F4F6779C 59BDCEE3 6B692153 D0A9877C C62A4740 02DF32E5 2139F0A0
	//0680512B CBB42C07 D47349D2 153B70C4 E5D7FDFC BFA36EA1 A85841B9 E46E09A2
	//	g.y[S]={0xE46E09A2,0xA85841B9,0xBFA36EA1,0xE5D7FDFC,0x53B70C4,0xD47349D2,0xCBB42C07,0x0680512B};
	//n  8542D69E 4C044F18 E8B92435 BF6FF7DD 29772063 0485628D 5AE74EE7 C32E79B7
	//n`                                                                                                             20e365ee c8be957d 1c68f789 2719f189 b89e29e8 bd53bf73 0de3063e 62f54bf9
	//n2p                                                                                                                                                                                                    623cd33a f648f57f bcc00bdb e3d0dcc3 d545f52a 3adc0b84 ce212b94 1127d053
	P_field n_field = { { 0x39D54123,0x53BBF409,0x21C6052B,0x7203DF6B,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFE },{ 0x72350975,0x327f9e88,0xfc8319a5,0xdf1e8d34,0xb08941d4,0x2b0068d3,0x82e4c7bc,0x6f39132f },{ 0x7c114f20,0x901192af,0xde6fa2fa,0x3464504a,0x3affe0d4,0x620fc84c,0xa22b3d3b,0x1eb5e412 },0x72350975 };
	//                                                                                                                6f39132f 82e4c7bc 2b0068d3 b08941d4 df1e8d34 fc8319a5 327f9e88 72350975   1eb5e412 a22b3d3b 620fc84c 3affe0d4 3464504a de6fa2fa 901192af 7c114f20

	small da[S];
	int i,j;
	point *pa = (point *)malloc(sizeof(point));
	
	//	0AE4C779 8AA0F119 471BEE11 825BE462 02BB79E2 A5844495 E97C04FF 4DF2548A
	//	pa.x[S]={0x4DF2548A,0xE97C04FF,0xA5844495,0x02BB79E2,0x825BE462,0x471BEE11,0x8AA0F119,0x0AE4C779};
	//7C0240F8 8F1CD4E1 6352A73C 17B7F16F 07353E53 A176D684 A9FE0C6B B798E857
	//	pa.y[S]={0xB798E857,0xA9FE0C6B,0xA176D684,0x07353E53,0x17B7F16F,0x6352A73C,0x8F1CD4E1,0x7C0240F8};
	//414C 49434531 32334059 41484F4F 2E434F4D    ALICE123@YAHOO.COM
	bytestring entla = { 2,{ (char)0x00,(char)0x90 } };
	bytestring ida = { 18,"ALICE123@YAHOO.COM" };

	//void sm2sign(small rt[S],small st[S],unsigned char message[],const small entla[S],const small ida[S],const point pa,const point g,const small a[S],const small b[S],const small da[S],const P_field P_FIELD){ 
	small rt[S], st[S];
	char message[_bits_per_small] = "message digest";
	memcpy(pa, &g, sizeof(point));

	
	//void get_da_p(small da[S],point *p,P_field *n_field,P_field *P_FIELD,small a[S],small b[S])
	get_da_p(da, pa, &n_field, &P_FIELD, a, b);
	//for(j=0;j<5;j++){
#if 1
	printf("2000sign test start\n");
	for(i=0;i<10;i++){
		sm2sign(rt, st, message, entla, ida, *pa, g, a, b, n_field, da, P_FIELD);
	}
	printf("2000sign test end\n");
#endif	
#if 1	
		sm2sign(rt, st, message, entla, ida, *pa, g, a, b, n_field, da, P_FIELD);
		//test
		printf("r=");
		for (i = S - 1; i >= 0; i--) {
			printf("%02x ", rt[i]);
		}
		printf("\n");
		//test point3 r=?
		//test
		printf("s=");
		for (i = S - 1; i >= 0; i--) {
			printf("%02x ", st[i]);
		}
		printf("\n");

		if (sm2check(rt, st, message, entla, ida, *pa, g, a, b, da, n_field, P_FIELD)) {
			printf("check success\n");
		}
#endif
	//}
}

 int main(void)
 {		
	 uart_init(115200);	 //串口初始化为115200
	 sic_ms();
	 enctest_ms();
	 //test_fp();
	 test_sign();
	 test_enc();
	 test_dec();
	 test_gen();
	 //test_point();
 }

