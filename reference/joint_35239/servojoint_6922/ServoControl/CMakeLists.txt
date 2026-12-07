add_library(ServoControl "")

target_sources(ServoControl
PRIVATE

    ${CMAKE_CURRENT_LIST_DIR}/Application/Source/app_servo_object.c
    ${CMAKE_CURRENT_LIST_DIR}/Application/Source/app_servo_schedule.c
    ${CMAKE_CURRENT_LIST_DIR}/Application/Source/sequence_control.c

    ${CMAKE_CURRENT_LIST_DIR}/Auxiliary/Source/aux_hardware.c
    ${CMAKE_CURRENT_LIST_DIR}/Auxiliary/Source/aux_alarm_management.c
    ${CMAKE_CURRENT_LIST_DIR}/Auxiliary/Source/aux_servo_object_table.c
    ${CMAKE_CURRENT_LIST_DIR}/Auxiliary/Source/aux_servo_param_access.c
    ${CMAKE_CURRENT_LIST_DIR}/Auxiliary/Source/aux_servo_object_list.c
    ${CMAKE_CURRENT_LIST_DIR}/Auxiliary/Source/aux_object_operation_func.c

    ${CMAKE_CURRENT_LIST_DIR}/PosVelAlg/Source/vel_control_kernel.c
    ${CMAKE_CURRENT_LIST_DIR}/PosVelAlg/Source/pos_control_kernel.c
    ${CMAKE_CURRENT_LIST_DIR}/PosVelAlg/Source/ex_control_kernel.c
    ${CMAKE_CURRENT_LIST_DIR}/PosVelAlg/Source/pos_command_maker.c
    ${CMAKE_CURRENT_LIST_DIR}/PosVelAlg/Source/trajectory_planning.c
    
    
    ${CMAKE_CURRENT_LIST_DIR}/CurrentAlg/Source/cur_motor_params.c
    ${CMAKE_CURRENT_LIST_DIR}/CurrentAlg/Source/cur_control_kernel.c
    ${CMAKE_CURRENT_LIST_DIR}/CurrentAlg/Source/cur_model_detect.c
    ${CMAKE_CURRENT_LIST_DIR}/CurrentAlg/Source/cur_flux_phase_adjust.c

    ${CMAKE_CURRENT_LIST_DIR}/StandardAlg/Source/std_math.c
    ${CMAKE_CURRENT_LIST_DIR}/StandardAlg/Source/std_vfloat.c
    ${CMAKE_CURRENT_LIST_DIR}/StandardAlg/Source/std_float.c
    ${CMAKE_CURRENT_LIST_DIR}/StandardAlg/Source/std_filter.c



   


PUBLIC
    
    

    ${CMAKE_CURRENT_LIST_DIR}/Application/Include/app_servo_object.h
    ${CMAKE_CURRENT_LIST_DIR}/Application/Include/app_servo_schedule.h
    ${CMAKE_CURRENT_LIST_DIR}/Application/Include/sequence_control.h

    ${CMAKE_CURRENT_LIST_DIR}/Auxiliary/Include/aux_hardware.h
    ${CMAKE_CURRENT_LIST_DIR}/Auxiliary/Include/aux_alarm_management.h
    ${CMAKE_CURRENT_LIST_DIR}/Auxiliary/Include/aux_servo_object_table.h
    ${CMAKE_CURRENT_LIST_DIR}/Auxiliary/Include/aux_servo_object_store.h
    ${CMAKE_CURRENT_LIST_DIR}/Auxiliary/Include/aux_servo_param_access.h
    ${CMAKE_CURRENT_LIST_DIR}/Auxiliary/Include/aux_object_operation_func.h

    ${CMAKE_CURRENT_LIST_DIR}/PosVelAlg/Include/vel_control_kernel.h
    ${CMAKE_CURRENT_LIST_DIR}/PosVelAlg/Include/pos_control_kernel.h
    ${CMAKE_CURRENT_LIST_DIR}/PosVelAlg/Include/ex_control_kernel.h
    ${CMAKE_CURRENT_LIST_DIR}/PosVelAlg/Include/pos_command_maker.h
    ${CMAKE_CURRENT_LIST_DIR}/PosVelAlg/Include/trajectory_planning.h
    

    ${CMAKE_CURRENT_LIST_DIR}/CurrentAlg/Include/cur_control_kernel.h
    ${CMAKE_CURRENT_LIST_DIR}/CurrentAlg/Include/cur_motor_params.h
    ${CMAKE_CURRENT_LIST_DIR}/CurrentAlg/Include/cur_model_detect.h
    ${CMAKE_CURRENT_LIST_DIR}/CurrentAlg/Include/cur_flux_phase_adjust.h


    ${CMAKE_CURRENT_LIST_DIR}/StandardAlg/Include/std_math.h
    ${CMAKE_CURRENT_LIST_DIR}/StandardAlg/Include/std_filter.h
    ${CMAKE_CURRENT_LIST_DIR}/StandardAlg/Include/std_vfloat.h
    ${CMAKE_CURRENT_LIST_DIR}/StandardAlg/Include/std_float.h
    ${CMAKE_CURRENT_LIST_DIR}/StandardAlg/Include/std_servolib.h

    
    



)



target_include_directories(ServoControl
PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}/Application/Include

    ${CMAKE_CURRENT_LIST_DIR}/Auxiliary/Include

    ${CMAKE_CURRENT_LIST_DIR}/PosVelAlg/Include
    
    ${CMAKE_CURRENT_LIST_DIR}/CurrentAlg/Include

    ${CMAKE_CURRENT_LIST_DIR}/StandardAlg/Include
    
    ${CMAKE_CURRENT_LIST_DIR}/../Misc/Include

)