/*
File:        std_dfft.h
Summary:     discete fast fourier transform
Autor:       zhang.dechong
Date:        2023/7/28
Amendment record:
*/
#ifndef __STD_DFFT_H
#define __STD_DFFT_H


#include "misc_basic.h"

#ifdef __cplusplus
extern "C"{
#endif

#define NN 1024
#define MM 10

typedef struct signal_complex
{
  
  int32_t real; //the real part of complex number
  int32_t imag; //the imaginary part of complex number
  
}signal_complex_t;

typedef enum dfft_step
{
    DFFT_STEP0 = 0,
    DFFT_STEP1 = 1,
    DFFT_STEP2 = 2,
    DFFT_STEP3 = 3,
    DFFT_STEP4 = 4,
    DFFT_STEP5 = 5,
    DFFT_STEP6 = 6,
    DFFT_STEP7 = 7,
  
}dfft_step_t;



typedef struct dfft
{
  
	//parameters
	uint16_t Fs; //simple frequency
	uint16_t N; //simple point
	uint16_t M; //butterfly depth

	signal_complex_t complex_input[1024];
	int32_t j;

	//variable parameters
	uint16_t n;//the number of calculate input
	uint16_t k;//the number of calculate group
	uint16_t index;//rotation factor index n*num_group
	uint16_t layers;//the layers of calculate
	uint16_t num_group; //every layer's group numbers
	uint16_t num_input; //every layer's input numbers
	uint16_t num_step; // every layer's step length (input_num / 2)
	uint16_t num_finish; //calculate done numbers

	uint16_t i;//the variable  for find the max amp

	int64_t	 maxamp;
	uint16_t index_max;
	uint16_t fre_max;
	uint32_t mod;
	uint32_t phase;


	dfft_step_t dfft_step;
	bool flag;

	int16_t (*fp_dfft_init)(struct dfft *me);
	int16_t (*fp_dfft_reset)(struct dfft *me);
	int16_t (*fp_dfft_cal)(struct dfft *me);

}std_dfft_t;

int16_t std_dfft_init(struct dfft *me);
int16_t std_dfft_reset(struct dfft *me);
int16_t std_dfft_cal(struct dfft *me);




#ifdef __cplusplus
}
#endif


#endif