#ifndef __GT_ASSERT_H
#define __GT_ASSERT_H

//Migration from QP

#ifdef __cplusplus
extern "C" {
#endif

#define GT_DEFINE_THIS_FILE GT_DEFINE_THIS_MODULE(__FILE__)

#ifndef GT_NASSERT
/*! Define the user-specified module name for assertions in this file.
* @param[in] name_ string constant representing the module name
*
* @note 
* This macro should **not** be terminated by a semicolon.
*/
#define GT_DEFINE_THIS_MODULE(name_) \
    static char const GT_this_module_[] = name_;
#endif /* ndef GT_NASSERT */

/*${DbC::Q_DEFINE_THIS_MODULE} .............................................*/
#ifdef GT_NASSERT
/*! inactive version of Q_DEFINE_THIS_MODULE() */
#define GT_DEFINE_THIS_MODULE(name_)
#endif /* def GT_NASSERT */

/*${DbC::Q_ASSERT_ID} ......................................................*/
#ifndef GT_NASSERT
/*! General purpose assertion with user-specified ID number.
*
* @details
* Makes sure the `test_` parameter is TRUE. Calls the GT_onAssert()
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
#define GT_ASSERT_ID(id_, expr_) ((expr_) \
    ? ((void)0) : GT_onAssert(&GT_this_module_[0], (id_)))

#define GT_ASSERT(expr_) GT_ASSERT_ID(__LINE__, (expr_))


#define GT_ERROR_ID(id_) GT_onAssert(&GT_this_module_[0], (id_))

#define GT_ERROR() GT_ERROR_ID(__LINE__)

#endif /* ndef GT_NASSERT */

#ifdef GT_NASSERT

/*! inactive version of GT_ASSERT_ID() */
#define GT_ASSERT_ID(id_, expr_) ((void)0)

#define GT_ASSERT(expr_) GT_ASSERT_ID(__LINE__, (expr_))

#endif /* def Q_NASSERT */




__weak void GT_onAssert(char const * module,int location);


#ifdef __cplusplus
}
#endif

#endif
