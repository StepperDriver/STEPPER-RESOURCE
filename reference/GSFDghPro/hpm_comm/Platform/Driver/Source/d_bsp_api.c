#include "d_bsp_api.h"

void dec_to_hex(int32_t num,int16_t range,uint32_t *hex)
{
  int16_t i=0;
  while (num)
  {
      //hex[i++] = LedEncoder_str[num % 16];   //对十进制数求余并最终与hextable数组中的字符匹配 转换为ascii的
      hex[i++] =num % 16;//转换为16进制单数的。
      num = num / 16;
  }
  
  for(i;i<range;i++)
  {
    hex[i]=0;
  }
}
