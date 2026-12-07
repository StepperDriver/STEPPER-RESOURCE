/*
File:        std_dfft.h
Summary:     discete fast fourier transform
Autor:       zhang.dechong
Date:        2025/11/10
Amendment record:
*/

#ifndef __STD_DFFT_H
#define __STD_DFFT_H


#include "misc_basic.h"
#include "misc_config.h"

#ifdef __cplusplus
extern "C"{
#endif


typedef struct signal_complex
{
  
  int32_t Re; //the real part of complex number
  int32_t Im; //the imaginary part of complex number
  
}signal_complex_t;



typedef struct std_fft_param
{

    uint32_t Fs;    //simple frequency
    uint32_t N;     //simple point
    uint32_t M;     //butterfly depth

}std_fft_param_t;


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



typedef struct std_fft 
{

    std_fft_param_t param;

    //var
    signal_complex_t input[STD_FFT_MAX_SAMPLE_NUM]; //input data buffer

    int32_t data_count;
    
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

	uint8_t dfft_step;//dfft_step_t
    uint8_t flag;
    
    struct
    {

        int16_t (*fp_std_fft_init)(struct std_fft* m_fft);
        int16_t (*fp_std_fft_reset)(struct std_fft* m_fft);
        int16_t (*fp_std_fft_set_data)(struct std_fft* m_fft,int32_t input);
        int16_t (*fp_std_fft_set_condition)(struct std_fft* m_fft,uint32_t sample_fre,uint32_t sample_num);
        int16_t (*fp_std_fft_calculate)(struct std_fft* m_fft);
    }func;

}std_fft_t;







int16_t std_fft_init(struct std_fft* m_fft);
int16_t std_fft_reset(struct std_fft* m_fft);
int16_t std_fft_set_data(struct std_fft* m_fft,int32_t input);
int16_t std_fft_set_condition(struct std_fft* m_fft,uint32_t sample_fre,uint32_t sample_num);
int16_t std_fft_calculate(struct std_fft* m_fft);



#ifdef __cplusplus
}
#endif


#endif

