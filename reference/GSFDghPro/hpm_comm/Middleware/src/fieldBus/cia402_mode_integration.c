/**********************************************************************************
 * 文件名: cia402_mode_integration.c
 * 描述: CiA402 模式切换 - 主循环集成示例
 * 作者: Auto AI Assistant
 * 日期: 2026-02-14
 * 
 * 说明: 
 * 本文件展示如何在实际项目中使用 cia402_mode_api 提供的接口
 * 包含典型的主循环集成场景
 **********************************************************************************/
#include "cia402_mode_integration.h"
#include "cia402_mode_api.h"
#include "cia402_adapter.h"
#include "cia402_port.h"
#include "cia402_pds_hsm.h"
#include "ethercat_user.h"
#include "d_shm_struct.h"

/**********************************************************************************
 * 场景1: 基础主循环集成
 * 说明: 在每个周期运行适配器,并根据条件执行模式切换
 **********************************************************************************/

void ecat_cia402_main_loop_basic(uint16_t axis)
{
    /* Scheme-B: single step per cycle.
     * 1) Prepare/consume mode requests (this just sets a one-shot override if needed)
     * 2) Run adapter once: PDS + mode_transition + mode_cycle + output mapping
     */
    Cia402Mode_handle_ecat_request(axis);
    Cia402PdsAdapter_step(axis);
}

/**********************************************************************************
 * 场景2: 回零完成后自动切换到CSP
 * 说明: 检测回零完成标志,自动切换到CSP模式
 **********************************************************************************/

void ecat_cia402_homing_completion_handler(uint16_t axis)
{
    /* 步骤1: 运行适配器 */
    Cia402PdsAdapter_step(axis);
    
    /* 步骤2: 检查是否需要处理回零完成 */
    const Cia402PdsOutputs* out = Cia402PdsAdapter_last_outputs(axis);
    if (out != NULL && out->cia_state == STATE_OPERATION_ENABLED) {
        
        /* 获取当前模式 */
        int8_t current_mode = Cia402Mode_get_current(axis);
        
        /* 如果在回零模式 */
        if (current_mode == CIA402_MOO_HOMING) {
            
            /* 检查回零是否完成(使用项目中的实际标志) */
            /* 示例: uint8_t home_finished = pEcatPara->HomePara[axis].homeFinish; */
            /* 这里使用示例条件,实际项目中替换为真实的回零完成标志 */
            uint8_t home_finished = 0;  /* TODO: 替换为实际判断逻辑 */
            
            if (home_finished) {
                /* 回零完成,切换到CSP模式 */
                Cia402Mode_homing_to_csp(axis);
            }
        }
    }
    
    /* 步骤3: 再次运行适配器应用切换 */
    Cia402PdsAdapter_step(axis);
}

/**********************************************************************************
 * 场景3: 动态模式切换 - 根据操作类型切换模式
 * 说明: 根据运动控制需求动态切换控制模式
 **********************************************************************************/

typedef enum {
    OP_TYPE_POSITION,     /* 位置控制 */
    OP_TYPE_VELOCITY,     /* 速度控制 */
    OP_TYPE_CSP,          /* 周期同步位置 */
    OP_TYPE_CSV,          /* 周期同步速度 */
} OperationType;

/* 示例: 假设项目中有这样的运动控制状态结构 */
typedef struct {
    uint16_t axis;
    OperationType op_type;
    uint8_t enable_switch;
} MotionControlState;

void ecat_cia402_dynamic_mode_switch(uint16_t axis, uint8_t op_type)
{
    /* 步骤1: 运行适配器 */
    Cia402PdsAdapter_step(axis);
    
    /* 步骤2: 根据操作类型切换模式 */
//    if (op_type == OP_TYPE_POSITION) {
//        Cia402Mode_switch_to_profile_position(axis);
//    } else if (op_type == OP_TYPE_VELOCITY) {
//        Cia402Mode_switch_to_profile_velocity(axis);
//    } else if (op_type == OP_TYPE_CSP) {
//        Cia402Mode_switch_to_csp(axis);
//    } else if (op_type == OP_TYPE_CSV) {
//        Cia402Mode_switch_to_csv(axis);
//    }
    
    /* 步骤3: 再次运行适配器应用切换 */
    Cia402PdsAdapter_step(axis);
}

/**********************************************************************************
 * 场景4: 初始化时设置默认模式
 * 说明: 系统启动时为各轴设置默认控制模式
 **********************************************************************************/

void ecat_cia402_initialize_axis_mode(uint16_t axis, uint8_t default_ecat_mode)
{
    /* 步骤1: 运行适配器初始化 */
    Cia402PdsAdapter_step(axis);
    
    /* 步骤2: 设置默认模式 */
    Cia402Mode_set_ecat_mode(axis, default_ecat_mode);
    
    /* 步骤3: 再次运行适配器应用设置 */
    Cia402PdsAdapter_step(axis);
}

/**********************************************************************************
 * 场景5: 多轴同步模式切换
 * 说明: 系统复位或模式切换时,同步所有轴到指定模式
 **********************************************************************************/

void ecat_cia402_sync_all_axes_to_mode(int8_t target_mode)
{
    uint16_t axis;
    
    /* 遍历所有轴 */
    for (axis = 0; axis < CIA402_PDS_MAX_INSTANCES; axis++) {
        /* 步骤1: 运行适配器 */
        Cia402PdsAdapter_step(axis);
        
        /* 步骤2: 切换到目标模式 */
        Cia402Mode_switch_to(axis, target_mode);
        
        /* 步骤3: 再次运行适配器 */
        Cia402PdsAdapter_step(axis);
    }
}

/**********************************************************************************
 * 场景6: 错误恢复后的模式恢复
 * 说明: 故障清除后恢复到故障前的运行模式
 **********************************************************************************/

/* 保存每个轴故障前的模式 */
static int8_t g_saved_mode_before_fault[8]={-1,-1,-1,-1,-1,-1,-1,-1};

void ecat_cia402_fault_mode_save(uint16_t axis)
{
    int8_t current_mode = Cia402Mode_get_current(axis);
    if (current_mode != CIA402_MOO_NONE) {
        g_saved_mode_before_fault[axis] = current_mode;
    }
}

void ecat_cia402_fault_mode_restore(uint16_t axis)
{
    /* 步骤1: 运行适配器 */
    Cia402PdsAdapter_step(axis);
    
    /* 步骤2: 获取当前状态 */
    const Cia402PdsOutputs* out = Cia402PdsAdapter_last_outputs(axis);
    if (out != NULL && out->cia_state == STATE_SWITCH_ON_DISABLED) {
        
        /* 步骤3: 检查伺服状态 */
       tDrvInsStsW drv_sts={0};
       drv_sts.all = sev_port_get_drv_sts(axis);
        
        /* 步骤4: 故障已清除且之前保存了有效模式 */
        if (!drv_sts.bit.FALT && g_saved_mode_before_fault[axis] != CIA402_MOO_NONE) {
            
            /* 恢复到故障前的模式 */
            Cia402Mode_switch_to(axis, g_saved_mode_before_fault[axis]);
        }
    }
    
    /* 步骤5: 再次运行适配器 */
    Cia402PdsAdapter_step(axis);
}

/**********************************************************************************
 * 场景7: 带错误处理的模式切换
 * 说明: 执行模式切换并处理可能的错误情况
 **********************************************************************************/

int8_t ecat_cia402_safe_mode_switch(uint16_t axis, int8_t target_mode)
{
    int8_t result;
    
    /* 步骤1: 运行适配器 */
    Cia402PdsAdapter_step(axis);
    
    /* 步骤2: 检查是否可以切换 */
    if (!Cia402Mode_can_switch(axis)) {
        return -1;  // 不满足切换条件
    }
    
    /* 步骤3: 执行模式切换 */
    result = Cia402Mode_switch_to(axis, target_mode);
    
    if (result == 0) {
        /* 切换成功 */
        Cia402PdsAdapter_step(axis);
    } else {
        /* 切换失败,处理错误 */
        /* TODO: 根据错误码进行相应处理 */
        /* 例如: result == -1: 轴号无效 */
        /*       result == -2: 获取状态失败 */
        /*       result == -3: 不满足切换条件 */
    }
    
    return result;
}

/**********************************************************************************
 * 场景8: 完整的主循环示例
 * 说明: 综合以上场景的完整主循环实现
 **********************************************************************************/

void ecat_cia402_main_loop_full(uint16_t axis)
{
    /* Scheme-B: single adapter step per cycle.
     * Use previous-cycle outputs (cached inside adapter/HSM) to make decisions,
     * then request mode changes (one-shot 0x6060 override) BEFORE running step.
     */

    const Cia402PdsOutputs* out = Cia402PdsAdapter_last_outputs(axis);
    if (out == NULL) {
        Cia402PdsAdapter_step(axis);
        return;
    }

    int8_t current_mode = Cia402Mode_get_current(axis);
    uint16_t cia_state = out->cia_state;

    tDrvInsStsW drv_sts = {0};
    drv_sts.all = sev_port_get_drv_sts(axis);

    /* Fault handling */
    if (drv_sts.bit.FALT) {
        ecat_cia402_fault_mode_save(axis);
    } else {
        /* In OP enabled, handle mode requests / auto switches */
        if (cia_state == STATE_OPERATION_ENABLED) {

            /* Example: homing done -> CSP (replace home_finished with real flag) */
            if (current_mode == CIA402_MOO_HOMING) {
                uint8_t home_finished = 0; /* TODO: replace with actual condition */
                if (home_finished) {
                    Cia402Mode_homing_to_csp(axis);
                }
            }

            /* EtherCAT master request (kept for compatibility; adapter already consumes 0x6060) */
            Cia402Mode_handle_ecat_request(axis);
        }
        /* Fault recovery */
        else if (cia_state == STATE_SWITCH_ON_DISABLED) {
            if (g_saved_mode_before_fault[axis] != CIA402_MOO_NONE) {
                ecat_cia402_fault_mode_restore(axis);
            }
        }
    }

    /* Run exactly once this cycle */
    Cia402PdsAdapter_step(axis);
}

/**********************************************************************************
 * 集成说明
 **********************************************************************************/

/*
集成步骤:
---------

1. 将 cia402_mode_api.c 和 cia402_mode_api.h 添加到项目中

2. 在需要使用模式切换功能的文件中包含头文件:
   #include "cia402_mode_api.h"

3. 在主循环中调用相应的接口:
   
   // 简单场景 - 直接使用
   void main_loop(void) {
       for (axis = 0; axis < AXIS_COUNT; axis++) {
           ecat_cia402_main_loop_basic(axis);
       }
   }
   
   // 复杂场景 - 根据实际需求选择或修改
   void main_loop_custom(uint16_t axis) {
       Cia402PdsAdapter_step(axis);
       
       // 你的自定义逻辑
       if (some_condition) {
           Cia402Mode_switch_to_csp(axis);
       }
       
       Cia402PdsAdapter_step(axis);
   }

4. 错误处理:
   - 所有接口函数都有返回值,建议检查返回值
   - 返回值: 0=成功, 负数=错误码
   - -1: 轴号无效
   - -2: 获取状态失败
   - -3: 不满足切换条件
   - -4: 无效的模式值

5. 注意事项:
   - 每个周期必须调用 Cia402PdsAdapter_step() 至少一次
   - 模式切换后需要再次调用 Cia402PdsAdapter_step() 应用结果
   - 模式切换前确保伺服已使能(SOS=1)且无故障(FALT=0)
   - 可以使用 Cia402Mode_can_switch() 检查切换条件

6. 典型使用流程:
   回零 -> 回零完成 -> 切换到CSP -> 运动控制
   故障 -> 保存模式 -> 清除故障 -> 恢复模式 -> 继续运行
*/
