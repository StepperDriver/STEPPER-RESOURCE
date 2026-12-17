

#ifndef HSM_CORE_H
#define HSM_CORE_H

#include "d_bsp_api.h"

/* ================= Logging ================= */
/* User can override these macros at compile time */
#ifndef HSM_LOG_ENABLE
#define HSM_LOG_ENABLE 0
#endif

#if HSM_LOG_ENABLE
#ifndef HSM_LOG
#define HSM_LOG(...) printf(__VA_ARGS__)
#endif
#else
#define HSM_LOG(...) ((void)0)
#endif

#ifndef HSM_STATE_NAME
#define HSM_STATE_NAME(s_)  1
#endif

/* ================= HSM Types ================= */

typedef uint16_t QSignal;

typedef struct {
    QSignal sig;
} QEvt;

typedef enum {
    Q_RET_HANDLED,//这个状态处理了事件
    Q_RET_IGNORED,//忽略
    Q_RET_SUPER,//我不处理，请交给父状态
    Q_RET_TRAN//做Q_RET_SUPER我不处理，交给父状态,继续冒泡，不切换状态
} QState;

struct QHsm;
typedef QState (*QStateHandler)(struct QHsm *me, QEvt const *e);

typedef struct QHsm {
    QStateHandler state;
    QStateHandler temp;
} QHsm;

/* ================= Signals ================= */

enum {
    Q_EMPTY_SIG = 0,//只是计算LCA用的，不给客户用的
    Q_ENTRY_SIG,//进入事件
    Q_EXIT_SIG,//
    Q_INIT_SIG,//当进入父状态时，自动跳到它的默认子状态
    Q_USER_SIG//用户自定义事件的起始编号;你所有业务信号必须 ≥ Q_USER_SIG
};

/* ================= API ================= */

void QHsm_ctor(QHsm *me, QStateHandler initial);
void QHsm_init(QHsm *me);
void QHsm_dispatch(QHsm *me, QEvt const *e);

/* ================= Macros ================= */

#define Q_STATE_CAST(handler_)  ((QStateHandler)(handler_))

#define Q_TRAN(me_, target_) \
    ((me_)->temp = Q_STATE_CAST(target_), Q_RET_TRAN)

#define Q_SUPER(me_, super_) \
    ((me_)->temp = Q_STATE_CAST(super_), Q_RET_SUPER)


#endif /* HSM_CORE_H */
