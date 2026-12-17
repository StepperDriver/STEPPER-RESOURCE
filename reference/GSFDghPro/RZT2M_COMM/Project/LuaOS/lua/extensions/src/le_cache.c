#include "common.h"

#if CFG_LUA_USE_ROTABLE && CFG_LUA_USE_ROTABLE_CACHE

#include "le_cache.h"
// #include "lua.h"
#include "lstate.h"
#include "sa_freertos.h"

// #include <stddef.h>
// #include <stdlib.h>
// #include <string.h>


static rotable_cache_t *s_cache = NULL;

// void rotable_cache_dump() 
// {
// 	int i = 0;
// 	rotable_cache_entry_t *entry = s_cache.first;

// 	mtx_lock(&s_cache.mtx);

// 	while (entry) 
//     {
// 		safestd_printf("[%d]: used %d ", i, entry->used);

// 		if (entry->rotable) 
//         {
// 			if (entry->entry->key.len) 
//             {
// 				safestd_printf("%s\r\n", entry->entry->key.id.strkey);
// 			}
// 		} 
//         else 
//         {
// 			safestd_printf("emppty\r\n");
// 		}

// 		entry = entry->next;
// 		i++;
// 	}

// 	safestd_printf("\r\n");

// 	safestd_printf("hit: %d, miss: %d\r\n", s_cache.hit, s_cache.miss);

// 	mtx_unlock(&s_cache.mtx);

// 	safestd_printf("\r\n\r\n");
// }

// int rotable_cache_init() 
// {
// 	int i;
// 	rotable_cache_entry_t *entries;

// 	// Allocate space for cache entries
// 	entries = (rotable_cache_entry_t *)calloc(ROTABLE_CACHE_LENGTH, sizeof(rotable_cache_entry_t));
// 	if (!entries) 
//     {
// 		return 1;
// 	}

// 	s_cache.first = entries;

// 	// Initialize linked list
// 	entries->previous = NULL;
// 	for(i = 0; i < ROTABLE_CACHE_LENGTH; i++) 
//     {
// 		entries->next = (entries + 1);

// 		if (i > 0) 
//         {
// 			entries->previous = (entries - 1);
// 		}
// 		entries++;
// 	}
// 	entries--;
// 	entries->next = NULL;

// 	s_cache.last = entries;

// 	// Init mutex
// 	mtx_init(&s_cache.mtx, NULL, MUTEX_TYPE_BINARY, false);

// 	return 0;
// }

rotable_cache_t *rotable_cache_create()
{
	int i;
    rotable_cache_t *cache;
	rotable_cache_entry_t *entries;

    cache = (rotable_cache_t *)calloc(1, sizeof(rotable_cache_t));
    if (!cache) 
    {
        return NULL;
    }

	// Allocate space for cache entries
	entries = (rotable_cache_entry_t *)calloc(ROTABLE_CACHE_LENGTH, sizeof(rotable_cache_entry_t));
	if (!entries) 
    {
        free(cache);
        return NULL;
	}

    cache->list_mem = entries;
	cache->first = entries;

	// Initialize linked list
	entries->previous = NULL;
	for(i = 0; i < ROTABLE_CACHE_LENGTH; i++) 
    {
		entries->next = (entries + 1);

		if (i > 0) 
        {
			entries->previous = (entries - 1);
		}
		entries++;
	}
	entries--;
	entries->next = NULL;

	cache->last = entries;

	// Init mutex
	mtx_init(&cache->mtx, NULL, MUTEX_TYPE_BINARY, 0);

	return cache;
}

void rotable_cache_destroy(rotable_cache_t *cache) 
{
    if (cache) 
    {
        mtx_destroy(&cache->mtx);
        free(cache->list_mem);
        free(cache);
    }
}


int rotable_cache_init() 
{
    s_cache = rotable_cache_create();
    if (!s_cache) 
    {
        return 1;
    }

    return 0;
}

const MA_IRAM TValue *rotable_cache_get(const luaR_entry *rotable, const char *strkey) 
{
    rotable_cache_t *cache = s_cache;
    lua_State* L = pvGetLuaState();
    if (L != NULL) 
    {
        cache = L->rotable_cache;
    }

	rotable_cache_entry_t *entry = cache->first;

	mtx_lock(&cache->mtx);
	// rotable strkey is cached?
	while (entry) 
    {
		if ((entry->rotable == rotable) && (!strcmp(entry->entry->key.id.strkey, strkey)))
        {
			// hit
			cache->hit++;
			entry->used++;

			// Promote this entry to the head
			if (entry != cache->first) 
            {
				if (entry != cache->last) 
                {
					entry->previous->next = entry->next;
					entry->next->previous = entry->previous;
					cache->first->previous = entry;
					entry->next = cache->first;
					cache->first = entry;
				} 
                else 
                {
					cache->last->previous->next = NULL;
					cache->last = cache->last->previous;
					entry->next = cache->first;
					entry->previous = NULL;
					cache->first->previous = entry;
					cache->first = entry;
				}
			}

			mtx_unlock(&cache->mtx);
			return &entry->entry->value;
//			break;
		}

		entry = entry->next;
	}

	// miss
	cache->miss++;

	mtx_unlock(&cache->mtx);

	return NULL;
}

void MA_IRAM rotable_cache_put(const luaR_entry *rotable, const luaR_entry *entry) 
{
    rotable_cache_t *cache = s_cache;
    lua_State* L = pvGetLuaState();
    if (L != NULL) 
    {
        cache = L->rotable_cache;
    }

	mtx_lock(&cache->mtx);

	rotable_cache_entry_t *first  = cache->last;
	rotable_cache_entry_t *second = cache->first;
	rotable_cache_entry_t *last   = cache->last->previous;

	first->next      = second;
	first->previous  = NULL;
	second->previous = first;
	last->next       = NULL;

	first->rotable = (luaR_entry *)rotable;
	first->entry = (luaR_entry *)entry;

	cache->first = first;
	cache->first->used = 1;
	cache->last = last;

	mtx_unlock(&cache->mtx);
}

/*

bisect, 10000 times

cache = 0, 6.441 secs
cache = 8, 5.055 secs

*/
#endif
