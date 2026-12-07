#ifndef __MISC_ASSERT_H
#define __MISC_ASSERT_H

#include "misc_basic.h"
#include "misc_config.h"

#ifdef __cplusplus
extern "C" {
#endif // DEBUG


#define MISC_DEFINE_THIS_FILE MISC_DEFINE_THIS_MODULE(__FILE__)

#if (MISC_ASSERT_FLAG == 1)

/*! Define the user-specified module name for assertions in this file.
* @param[in] name string constant representing the module name
*
* @note 
* This macro should not be terminated by a semicolon.
*/
#define MISC_DEFINE_THIS_MODULE(__name)\
        static char const _MISC_ASSERT_NAME[] = __name;


/*! General purpose assertion with user-specified ID number.
*
* @details
* Makes sure the `test_` parameter is TRUE. Calls the MISC_on_assert()
* callback if the `test_` evaluates to FALSE. This assertion takes the
* user-supplied parameter `id_` to identify the location of this
* assertion within the file. This avoids the volatility of using line
* numbers, which change whenever a line of code is added or removed
* upstream from the assertion.
*
* @param[in] id_   ID number (unique within the module) of the assertion
* @param[in] expr_ Boolean expression to check
*
* @note
* The `test_` expression is **not** evaluated if assertions are
* disabled with the ::Q_NASSERT switch.
*/

//for assert
#define MISC_ASSERT_ID(id_ , expr_) ((expr_) \
        ? ((void)0) \
        : misc_assert_func(&_MISC_ASSERT_NAME[0], (id_)))

#define MISC_ASSERT(expr_) MISC_ASSERT_ID(__LINE__, (expr_))

//for error occur
#define MISC_ERROR_ID(id_) \
        misc_assert_func(&_MISC_ASSERT_NAME[0], (id_))

#define MISC_ERROR() MISC_ERROR_ID(__LINE__)

#endif // !__NASSERT


#if (MISC_ASSERT_FLAG == 0)

/*! inactive version of Q_DEFINE_THIS_MODULE() */
#define MISC_DEFINE_THIS_MODULE(__name)

#define MISC_ASSERT_ID(id_ , expr_) ((void)0)

#define MISC_ASSERT(expr_) MISC_ASSERT_ID(__LINE__, (expr_))

//for error occur
#define MISC_ERROR_ID(id_) ((void)0)

#define MISC_ERROR() MISC_ERROR_ID(__LINE__)
#endif /* def MISC_NASSERT */



misc_weak void misc_assert_func(char const * name , int location);




#ifdef __cplusplus
}
#endif // DEBUG


#endif // !__MISC_ASSERT_H
