/*********************
 *      INCLUDES
 *********************/
#include "panel_led.h"
#include "ph_res.h"
#include "lm_thread.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC VARIABLES
 **********************/

/**********************
 *  GLOBAL VARIABLES
 **********************/

/**********************
 *  STATIC FUNCTIONS
 **********************/

static void *panel_led_handler(void *arg)
{
    /* TODO: add your own code here */
    
    
    dr_init();
    
    min_hmi_ctl_t *hmi_ctl=((hmi_instance_t *)arg)->m_hmi_ctl;
    
    /* Holds level to set for pins */
    bsp_io_level_t pin_level = BSP_IO_LEVEL_LOW;
    
    
    
    uint16_t time_dispatch_val[2]={(2/hmi_ctl->p_min_hmi_cfg->time_clk_cnt),100/hmi_ctl->p_min_hmi_cfg->time_clk_cnt};//2ms 100ms
    
//    data = 240;
//    inter_master_write_two_bytes_fram(&ginter_master, 0x4f00,0x01, data,0);
//    data = 0;
    
    while(1)
    {
        hmi_ctl->time_cnt[0]+=1;
        hmi_ctl->time_cnt[1]+=1;
        
        if(hmi_ctl->time_cnt[0]>=time_dispatch_val[0])
        {
           hmi_ctl->btn_ctl.timer_flag|=0x0001;
           hmi_ctl->time_cnt[0]=0;
        }
        else
        {
          hmi_ctl->btn_ctl.timer_flag&=(~0x0001);
        }
        
        if(hmi_ctl->time_cnt[1]>=time_dispatch_val[1])
        {
           hmi_ctl->btn_ctl.timer_flag|=0x0002;
           hmi_ctl->time_cnt[1]=0;
        }
        else
        {
          hmi_ctl->btn_ctl.timer_flag&=(~0x0002);
        }
        
        if((hmi_ctl->btn_ctl.timer_flag&0x0001)!=0)//2ms
        {
          hmi_ctl->btn_ctl.btn_api.pbtnCheckOut(&hmi_ctl->btn_ctl);
          //btnEventConsumer(hmi_ctl);
        }
        
        if((hmi_ctl->btn_ctl.timer_flag&0x0002)!=0)//100ms
        {
          
          /* Toggle level for next write */
          if (BSP_IO_LEVEL_LOW == pin_level)
              pin_level = BSP_IO_LEVEL_HIGH;
          else
              pin_level = BSP_IO_LEVEL_LOW;
          
          R_BSP_PinWrite(BSP_IO_PORT_14_PIN_5 ,pin_level);
          
          btnEventProvide(hmi_ctl);
          btnEventConsumer(hmi_ctl);
          panelLedDisplay(hmi_ctl);
          
          hmi_ctl->p_min_hmi_api->hmi_display(hmi_ctl->ledSegment8);
        }
        
        
        //inter_master_read_bytes_fram(&ginter_master, 0x4f00,0x01, (uint32_t *)&data,0);
        
        //2ms
        // vTaskDelay(2/portTICK_PERIOD_MS);
        _pthread_sleepms(2);
        
    }
    
//    vTaskDelete(NULL);
}

/**********************
 *  GLOBAL FUNCTIONS
 **********************/
int16_t panel_led_thread_init()
{
//    int16_t        rtn;
    pthread_t      pth_id;
    pthread_attr_t attr;

    // Init thread attributes
    pthread_attr_init(&attr);
    pthread_attr_setname(&attr, "PanelLEDThread");

    // Create thread
    return pthread_create(&pth_id, &attr, panel_led_handler, &g_devices.hmi_instance);
}
