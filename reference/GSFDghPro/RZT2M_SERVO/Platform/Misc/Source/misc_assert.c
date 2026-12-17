#include "misc_assert.h"
#include "misc_log.h"



misc_weak void misc_assert_func(char const * name , int location)
{

    //DONE:output error informations for debugging
    MISC_LOG_ERROR("An assertion error occurred on line %d in the %s module.\r\n",location,name);

    while (1)
    {
        ;
    }
    
}

