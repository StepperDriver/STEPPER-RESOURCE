#include "su_panic.h"
#include <stdio.h>
#include "su_syslog.h"

void panic(char *str) 
{
	// safestd_printf("%s\n", str);
    syslog(LOG_ALERT, "%s\n", str);
	for(;;) 
    {
	}
}
