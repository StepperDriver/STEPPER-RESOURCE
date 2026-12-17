#include "sa_sys_init.h"
#include "lua.h"
#include <string.h>
#include <stdio.h>

#include "su_syslog.h"
#include "su_console.h"
#include "su_delay.h"
#include "su_status.h"
#include "su_safestd.h"
#include "file_utils.h"

extern void _pthread_init();
extern void _signal_init();
extern void _mtx_init();

// extern const char *__progname;
const char *__progname = "script_prog";

//errno variable entity
int errno = 0;

// Flash unique id
uint8_t flash_unique_id[8];

#ifdef RUN_TESTS
#include <unity.h>

#include "sp_pthread.h"

// 创建基础目录

void *_sys_tests(void *arg) 
{
	safestd_printf("Running tests ...\r\n\r\n");

	// unity_run_all_tests();

	safestd_printf("\r\nTests done!");

	for(;;);

	pthread_exit(NULL);
}

#endif

static void create_base_dir()
{
    fs_create_dir_recursive(CFG_TASK_SCRIPT_DIR);
    fs_create_dir_recursive(CFG_SYSTEM_DIR);
    fs_create_dir_recursive(CFG_LOG_FILES_DIR);
}

FATFS            S_FsObject;
uint8_t          S_FsBuffer[FF_MAX_SS];

void _sys_init() 
{    
	// Init important things for Lua RTOS
    _mtx_init();
    _pthread_init();
    _signal_init();
    safestd_init();
    
    // init the file system
    fatfs_sysinit(CFG_TASK_MAX_NUM);
    create_base_dir();
    
    status_set(STATUS_SYSCALLS_INITED);
    status_set(STATUS_LUA_SHELL);
    status_set(STATUS_LUA_HISTORY);

	safestd_printf("Booting Lua RTOS.\r\n");
	// delay(100);

    // 暂且注释，影响打印
	// console_clear();

    safestd_printf("+-------------------------------------------------+\n");
    safestd_printf("|                                                 |\n");
    safestd_printf("|                 *  GOOGOLTECH  *                |\n");
    safestd_printf("|                                                 |\n");
    safestd_printf("+-------------------------------------------------+\n");

    safestd_printf("SYSTEM VERSION: %d.%d.%d \n", CFG_VERSION_MAJOR, CFG_VERSION_MINOR, CFG_VERSION_PATCH);


#ifdef RUN_TESTS
    // Create and run a pthread for tests
    pthread_attr_t attr;
    pthread_t pth_id;
    int res;

    // Init thread attributes
    pthread_attr_init(&attr);
    pthread_attr_setname(&attr, "TestThread");

    // Create thread
    res = pthread_create(&pth_id, &attr, _sys_tests, NULL);
    if (res)
    {
        panic("Cannot start tests");
    }

    vTaskDelete(NULL);
#endif

    open_log(__progname, LOG_PID | LOG_PERROR | LOG_NDELAY, LOG_USER);
}
