#include "usart.h"
//#include "stdio.h"
#include <stdlib.h>
#include "sm2.h"
#include "stm32f10x.h"


volatile uint32_t ticks = 0;

void SysTick_Handler(void) {
    ticks++;
}

void delay_ms(uint32_t ms) {
    uint32_t start = ticks;
    while (ticks - start < ms);
}

void test_fp(){
	uint32_t start_time,end_time,elapsed_time;
	small a[8]={0x12345678,0x12345678,0x12345678,0x12345678,0x12345678,0x12345678,0x12345678,0x12345678};
	small b[8]={0x45678901,0x45678901,0x45678901,0x45678901,0x45678901,0x45678901,0x45678901,0x45678901};
	P_field P_FIELD = { { 0xFFFFFFFF,0xFFFFFFFF,0x0,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFE },
											{ 0x00000001,0x00000000,0x00000001, 0xffffffff, 0x00000000, 0xfffffffe, 0x00000001, 0xfffffffc },
											{ 0x00000003,0x00000002,0xffffffff,0x00000002,0x00000001,0x00000001,0x00000002,0x00000004 },1 };
	int i;
	SysTick_Config(SystemCoreClock / 1000);
	start_time = ticks;
	for(i=0;i<500000;i++){
		modadd(a,b,&P_FIELD);
		modadd(b,a,&P_FIELD);
	}
	end_time = ticks;
	elapsed_time = end_time - start_time;
	printf("1000000 fpadd time use:%d ms\n",elapsed_time);
	
	start_time = ticks;
	for(i=0;i<500000;i++){
		sub_carry_h(b,a);
		sub_carry_h(a,b);
	}
	end_time = ticks;
	elapsed_time = end_time - start_time;
	printf("1000000 sub time use:%d ms\n",elapsed_time);
		
	start_time = ticks;
	for(i=0;i<500000;i++){
		modsub(a,b,&P_FIELD);
		modsub(b,a,&P_FIELD);
	}
	end_time = ticks;
	elapsed_time = end_time - start_time;
	printf("1000000 fpsub time use:%d ms\n",elapsed_time);
			
	start_time = ticks;
	for(i=0;i<50000;i++){
		modmul(a,b,a,&P_FIELD);
		modmul(b,a,b,&P_FIELD);
	}
	end_time = ticks;
	elapsed_time = end_time - start_time;
	printf("100000 fpmul time use:%d ms\n",elapsed_time);
	
	start_time = ticks;
	for(i=0;i<1000;i++){
		EBinverse(a,a,&P_FIELD);
	}
	end_time = ticks;
	elapsed_time = end_time - start_time;
	printf("1000 fpinv time use:%d ms\n",elapsed_time);
}
void test_point(){
	point p= { { 0x12345678,0x12345678,0x12345678,0x12345678,0x12345678,0x12345678,0x12345678,0x12345678 },
								{ 0x45678901,0x45678901,0x45678901,0x45678901,0x45678901,0x45678901,0x45678901,0x45678901},0,1,
								{ 0x00000001,0x00000000,0xffffffff, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000001 } };
	point q= { { 0x12345678,0x12345678,0x12345678,0x12345678,0x12345678,0x12345678,0x12345678,0x12345678 },
								{ 0x45678901,0x45678901,0x45678901,0x45678901,0x45678901,0x45678901,0x45678901,0x45678901},0,1,
								{ 0x00000001,0x00000000,0xffffffff, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000001 } };
	small x[8];
	P_field P_FIELD = { { 0xFFFFFFFF,0xFFFFFFFF,0x0,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFE },
												{ 0x00000001,0x00000000,0x00000001, 0xffffffff, 0x00000000, 0xfffffffe, 0x00000001, 0xfffffffc },
												{ 0x00000003,0x00000002,0xffffffff,0x00000002,0x00000001,0x00000001,0x00000002,0x00000004 },1 };
	small a[S] = {0xfffffffc,0xffffffff,0x03,0xfffffffc,0xffffffff,0xffffffff,0xffffffff,0xfffffffb};
	int i;
	uint32_t start_time,end_time,elapsed_time;
	SysTick_Config(SystemCoreClock / 1000);

#if 1	
	start_time = ticks;
	for(i=0;i<1000;i++){
		pdouble_jacobi(&p,&P_FIELD,a);		
	}
	end_time = ticks;
	elapsed_time = end_time - start_time;
	printf("1000 pdbl time use:%d ms\n",elapsed_time);
#endif
#if 1	
	start_time = ticks;
	for(i=0;i<500;i++){
		padd_jacobi(&p,&q,&P_FIELD);
		padd_jacobi(&q,&p,&P_FIELD);		
	}
	end_time = ticks;
	elapsed_time = end_time - start_time;
	printf("1000 padd time use:%d ms\n",elapsed_time);
#endif	
	start_time = ticks;
	for(i=0;i<100;i++){
		memcpy(x,p.x,32);
		pmul(&p,x,&P_FIELD,a);		
	}
	end_time = ticks;
	elapsed_time = end_time - start_time;
	printf("100 pmul time use:%d ms\n",elapsed_time);
}
void test_sign(){
		uint32_t start_time,end_time,elapsed_time;
		P_field P_FIELD = { { 0xFFFFFFFF,0xFFFFFFFF,0x0,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFE },
												{ 0x00000001,0x00000000,0x00000001, 0xffffffff, 0x00000000, 0xfffffffe, 0x00000001, 0xfffffffc },
												{ 0x00000003,0x00000002,0xffffffff,0x00000002,0x00000001,0x00000001,0x00000002,0x00000004 },1 };
		point g = { { 0x334C74C7,0x715A4589,0xF2660BE1,0x8FE30BBF,0x6A39C994,0x5F990446,0x1F198119,0x32C4AE2C },
								{ 0x2139F0A0,0x02DF32E5,0xC62A4740,0xD0A9877C,0x6B692153,0x59BDCEE3,0xF4F6779C,0xBC3736A2 },0,0,
								{ 0x00000000,0x00000000,0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000 } };
		small a[S] = { 0xFFFFFFFC,0xFFFFFFFF,0x00000000,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFE };
		small b[S] = { 0x4D940E93,0xDDBCBD41,0x15AB8F92,0xF39789F5,0xCF6509A7,0x4D5A9E4B,0x9D9F5E34,0x28E9FA9E };
		P_field n_field = { { 0x39D54123,0x53BBF409,0x21C6052B,0x7203DF6B,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFE },
												{ 0x72350975,0x327f9e88,0xfc8319a5,0xdf1e8d34,0xb08941d4,0x2b0068d3,0x82e4c7bc,0x6f39132f },
												{ 0x7c114f20,0x901192af,0xde6fa2fa,0x3464504a,0x3affe0d4,0x620fc84c,0xa22b3d3b,0x1eb5e412 },0x72350975 };
		small da[S];
		int i,j;
		bytestring entla = { 2,{ (char)0x00,(char)0x90 } };
		bytestring ida = { 18,"ALICE123@YAHOO.COM" };
		point *pa = (point *)malloc(sizeof(point));
		small rt[S], st[S];
		char message[_bits_per_small] = "message digest";
		memcpy(pa, &g, sizeof(point));
		get_da_p(da, pa, &n_field, &P_FIELD, a, b);
		SysTick_Config(SystemCoreClock / 1000);

				start_time = ticks;
				for(i=0;i<100;i++)
        sm2sign(rt, st, message, entla, ida, *pa, g, a, b, n_field, da, P_FIELD);
			   
				end_time = ticks;
				elapsed_time = end_time - start_time;
				printf("100 sign time use:%d ms\n",elapsed_time);
				//dump_mem(rt,8,"r=");
				//dump_mem(st,8,"s=");
				
				start_time = ticks;
				for(i=0;i<100;i++)
				sm2check(rt, st, message, entla, ida, *pa, g, a, b, da, n_field, P_FIELD);
				end_time = ticks;
				elapsed_time = end_time - start_time;
				printf("100 ver time use:%d ms\n",elapsed_time);
				free(pa);
				//get_da_p(da, pa, &n_field, &P_FIELD, a, b);
    
}
void test_enc(){
		uint32_t start_time,end_time,elapsed_time;
		P_field P_FIELD = { { 0xFFFFFFFF,0xFFFFFFFF,0x0,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFE },
												{ 0x00000001,0x00000000,0x00000001, 0xffffffff, 0x00000000, 0xfffffffe, 0x00000001, 0xfffffffc },
												{ 0x00000003,0x00000002,0xffffffff,0x00000002,0x00000001,0x00000001,0x00000002,0x00000004 },1 };
		point g = { { 0x334C74C7,0x715A4589,0xF2660BE1,0x8FE30BBF,0x6A39C994,0x5F990446,0x1F198119,0x32C4AE2C },
								{ 0x2139F0A0,0x02DF32E5,0xC62A4740,0xD0A9877C,0x6B692153,0x59BDCEE3,0xF4F6779C,0xBC3736A2 },0,0,
								{ 0x00000000,0x00000000,0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000 } };
		small a[S] = { 0xFFFFFFFC,0xFFFFFFFF,0x00000000,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFE };
		small b[S] = { 0x4D940E93,0xDDBCBD41,0x15AB8F92,0xF39789F5,0xCF6509A7,0x4D5A9E4B,0x9D9F5E34,0x28E9FA9E };
		P_field n_field = { { 0x39D54123,0x53BBF409,0x21C6052B,0x7203DF6B,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFE },
												{ 0x72350975,0x327f9e88,0xfc8319a5,0xdf1e8d34,0xb08941d4,0x2b0068d3,0x82e4c7bc,0x6f39132f },
												{ 0x7c114f20,0x901192af,0xde6fa2fa,0x3464504a,0x3affe0d4,0x620fc84c,0xa22b3d3b,0x1eb5e412 },0x72350975 };
		small db[S];
		int i;
		point *pb = (point *)malloc(sizeof(point));
		unsigned char message[] = "encryption standard";
		unsigned char dec1[256];	
		bytestring *output = (bytestring *)malloc(sizeof(bytestring));
		memcpy(pb, &g, sizeof(point));	
		get_da_p(db, pb, &n_field, &P_FIELD, a, b);
		memset(output, 0, sizeof(unsigned char) * 256);
		
		SysTick_Config(SystemCoreClock / 1000);
	
				start_time = ticks;
				for(i=0;i<100;i++)
        sm2enc(message, output, *pb, g, a, b, P_FIELD,n_field);
			   
				end_time = ticks;
				elapsed_time = end_time - start_time;
				printf("100 enc time use:%d ms\n",elapsed_time);
				free(output);
				free(pb);								
				//get_da_p(db, pb, &n_field, &P_FIELD, a, b);
    
}
void test_dec(){
		uint32_t start_time,end_time,elapsed_time;
		P_field P_FIELD = { { 0xFFFFFFFF,0xFFFFFFFF,0x0,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFE },
												{ 0x00000001,0x00000000,0x00000001, 0xffffffff, 0x00000000, 0xfffffffe, 0x00000001, 0xfffffffc },
												{ 0x00000003,0x00000002,0xffffffff,0x00000002,0x00000001,0x00000001,0x00000002,0x00000004 },1 };
		point g = { { 0x334C74C7,0x715A4589,0xF2660BE1,0x8FE30BBF,0x6A39C994,0x5F990446,0x1F198119,0x32C4AE2C },
								{ 0x2139F0A0,0x02DF32E5,0xC62A4740,0xD0A9877C,0x6B692153,0x59BDCEE3,0xF4F6779C,0xBC3736A2 },0,0,
								{ 0x00000000,0x00000000,0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000 } };
		small a[S] = { 0xFFFFFFFC,0xFFFFFFFF,0x00000000,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFE };
		small b[S] = { 0x4D940E93,0xDDBCBD41,0x15AB8F92,0xF39789F5,0xCF6509A7,0x4D5A9E4B,0x9D9F5E34,0x28E9FA9E };
		P_field n_field = { { 0x39D54123,0x53BBF409,0x21C6052B,0x7203DF6B,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFE },
												{ 0x72350975,0x327f9e88,0xfc8319a5,0xdf1e8d34,0xb08941d4,0x2b0068d3,0x82e4c7bc,0x6f39132f },
												{ 0x7c114f20,0x901192af,0xde6fa2fa,0x3464504a,0x3affe0d4,0x620fc84c,0xa22b3d3b,0x1eb5e412 },0x72350975 };
		small db[S];
		int i;
		point *pb = (point *)malloc(sizeof(point));
		unsigned char message[] = "encryption standard";
		unsigned char dec1[256];	
		bytestring *output = (bytestring *)malloc(sizeof(bytestring));
		memcpy(pb, &g, sizeof(point));	
		get_da_p(db, pb, &n_field, &P_FIELD, a, b);
		memset(output, 0, sizeof(unsigned char) * 256);
		
		SysTick_Config(SystemCoreClock / 1000);

        sm2enc(message, output, *pb, g, a, b, P_FIELD,n_field);
				memset(dec1, 0, sizeof(unsigned char) * 256);
				start_time = ticks;
				for(i=0;i<100;i++)
				sm2dec(dec1,*output,*pb,g,a,b,db,P_FIELD,n_field);
				end_time = ticks;
				elapsed_time = end_time - start_time;
				printf("100 dec time use:%d ms\n",elapsed_time);
				
				//get_da_p(db, pb, &n_field, &P_FIELD, a, b);
    
}
void test_gen(){
		uint32_t start_time,end_time,elapsed_time;
		P_field P_FIELD = { { 0xFFFFFFFF,0xFFFFFFFF,0x0,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFE },
												{ 0x00000001,0x00000000,0x00000001, 0xffffffff, 0x00000000, 0xfffffffe, 0x00000001, 0xfffffffc },
												{ 0x00000003,0x00000002,0xffffffff,0x00000002,0x00000001,0x00000001,0x00000002,0x00000004 },1 };
		point g = { { 0x334C74C7,0x715A4589,0xF2660BE1,0x8FE30BBF,0x6A39C994,0x5F990446,0x1F198119,0x32C4AE2C },
								{ 0x2139F0A0,0x02DF32E5,0xC62A4740,0xD0A9877C,0x6B692153,0x59BDCEE3,0xF4F6779C,0xBC3736A2 },0,0,
								{ 0x00000000,0x00000000,0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000 } };
		small a[S] = { 0xFFFFFFFC,0xFFFFFFFF,0x00000000,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFE };
		small b[S] = { 0x4D940E93,0xDDBCBD41,0x15AB8F92,0xF39789F5,0xCF6509A7,0x4D5A9E4B,0x9D9F5E34,0x28E9FA9E };
		P_field n_field = { { 0x39D54123,0x53BBF409,0x21C6052B,0x7203DF6B,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFF,0xFFFFFFFE },
												{ 0x72350975,0x327f9e88,0xfc8319a5,0xdf1e8d34,0xb08941d4,0x2b0068d3,0x82e4c7bc,0x6f39132f },
												{ 0x7c114f20,0x901192af,0xde6fa2fa,0x3464504a,0x3affe0d4,0x620fc84c,0xa22b3d3b,0x1eb5e412 },0x72350975 };
		small db[S];
		int i;
		point *pb = (point *)malloc(sizeof(point));
		SysTick_Config(SystemCoreClock / 1000);
		memcpy(pb, &g, sizeof(point));	
		start_time = ticks;
		for(i=0;i<100;i++)
		get_da_p(db, pb, &n_field, &P_FIELD, a, b);
		end_time = ticks;
		elapsed_time = end_time - start_time;
		printf("100 gen time use:%d ms\n",elapsed_time);									
											
		free(pb);
}