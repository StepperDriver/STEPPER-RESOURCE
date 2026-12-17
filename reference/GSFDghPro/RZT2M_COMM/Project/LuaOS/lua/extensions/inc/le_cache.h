//#include "sdkconfig.h"
#include "common.h"

#if CFG_LUA_USE_ROTABLE && CFG_LUA_USE_ROTABLE_CACHE

#ifndef __LE_CACHE_H__
#define __LE_CACHE_H__

#include "le_rotable.h"

#include "su_mutex.h"

#define ROTABLE_CACHE_LENGTH 8


typedef struct rotable_cache_entry 
{
	struct rotable_cache_entry *previous; // Previous entry
	struct rotable_cache_entry *next;     // Next entry

	luaR_entry *rotable; // cached rotable
	luaR_entry *entry;   // cached entry
	uint32_t used;
 } rotable_cache_entry_t;

typedef struct 
{
	uint32_t miss;  // Number of cache misses
	uint32_t hit;   // Number of cache hits
	struct mtx mtx; // Mutex for protect cache entries

    rotable_cache_entry_t *list_mem; // Memory for cache entries
	rotable_cache_entry_t *first; // First entry
	rotable_cache_entry_t *last;  // Last entry
} rotable_cache_t;

// void rotable_cache_dump();
rotable_cache_t *rotable_cache_create();
void rotable_cache_destroy(rotable_cache_t *cache);
int rotable_cache_init();
const TValue *rotable_cache_get(const luaR_entry *rotable, const char *strkey);
void rotable_cache_put(const luaR_entry *rotable, const luaR_entry *entry);

#endif

#endif
