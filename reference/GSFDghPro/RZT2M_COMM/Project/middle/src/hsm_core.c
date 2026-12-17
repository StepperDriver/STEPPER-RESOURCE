#include "hsm_core.h"

#define MAX_DEPTH 16

static QState call(QHsm *me, QStateHandler s, QSignal sig) {
    QEvt e = { sig };
    return (*s)(me, &e);
}

static int build_path(QHsm *me, QStateHandler s, QStateHandler *path) {
    int n = 0;
    while (s && n < MAX_DEPTH) {
        path[n++] = s;
        if (call(me, s, Q_EMPTY_SIG) != Q_RET_SUPER) {
            break;
        }
        s = me->temp;
    }
    return n;
}

static void do_transition(QHsm *me, QStateHandler src, QStateHandler tgt) {
    QStateHandler src_path[MAX_DEPTH];
    QStateHandler tgt_path[MAX_DEPTH];

    int src_n = build_path(me, src, src_path);
    int tgt_n = build_path(me, tgt, tgt_path);

    int i = src_n - 1;
    int j = tgt_n - 1;

    while (i >= 0 && j >= 0 && src_path[i] == tgt_path[j]) {
        i--; j--;
    }

    QStateHandler lca = src_path[i + 1];

    HSM_LOG("[HSM] TRANSITION %d -> %d\n",
            HSM_STATE_NAME(src),
            HSM_STATE_NAME(tgt));
    HSM_LOG("[HSM]   LCA = %d\n", HSM_STATE_NAME(lca));

    for (int k = 0; k <= i; ++k) {
        HSM_LOG("[HSM]   EXIT  %d\n", HSM_STATE_NAME(src_path[k]));
        call(me, src_path[k], Q_EXIT_SIG);
    }

    for (int k = j; k >= 0; --k) {
        HSM_LOG("[HSM]   ENTRY %d\n", HSM_STATE_NAME(tgt_path[k]));
        call(me, tgt_path[k], Q_ENTRY_SIG);
    }

    me->state = tgt;

    while (call(me, me->state, Q_INIT_SIG) == Q_RET_TRAN) {
        QStateHandler next = me->temp;
        HSM_LOG("[HSM]   INIT-TRAN %d -> %d\n",
                HSM_STATE_NAME(me->state),
                HSM_STATE_NAME(next));
        me->state = next;
        call(me, me->state, Q_ENTRY_SIG);
    }
}

void QHsm_ctor(QHsm *me, QStateHandler initial) {
    me->state = initial;
    me->temp  = initial;
}

void QHsm_init(QHsm *me) {
    HSM_LOG("[HSM] INIT %d\n", HSM_STATE_NAME(me->state));
    call(me, me->state, Q_ENTRY_SIG);

    while (call(me, me->state, Q_INIT_SIG) == Q_RET_TRAN) {
        QStateHandler next = me->temp;
        HSM_LOG("[HSM] INIT-TRAN %d -> %d\n",
                HSM_STATE_NAME(me->state),
                HSM_STATE_NAME(next));
        me->state = next;
        call(me, me->state, Q_ENTRY_SIG);
    }
}

void QHsm_dispatch(QHsm *me, QEvt const *e) {
    QState r;
    QStateHandler s = me->state;

    HSM_LOG("[HSM] DISPATCH sig=%d @ %d\n",
            e->sig, HSM_STATE_NAME(s));

    do {
        r = (*s)(me, e);
        if (r == Q_RET_SUPER) {
            s = me->temp;
        }
    } while (r == Q_RET_SUPER);//当前状态不处理事件”时，自动把事件一路向父状态传递，直到某一层处理掉为止,这里通过事件e找到需要跳转的目标状态

    if (r == Q_RET_TRAN) {
        do_transition(me, me->state, me->temp);
    }
}
