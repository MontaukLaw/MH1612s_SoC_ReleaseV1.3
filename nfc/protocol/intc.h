#ifndef __INTC_H__
#include "mhscpu_conf.h"
#include "nfc_hal_config.h"

typedef void (*process_handle)(uint32_t event);

typedef enum
{
    TIMER_EVENT = 0,
    ERR_EVENT,
    LOALERT_EVENT,
    HIALERT_EVENT,
    IDLE_EVENT = 4,
    RX_EVENT,
    TX_EVENT,
    PICC_ACTIVE_EVENT,
    PICC_INACTIVE_EVENT = 8,
    PICC_FIELD_IN_EVENT,
    PICC_FIELD_OUT_EVENT,
    EVENT_NUM,
} intc_event_e;

void intc_irq_register(intc_event_e e, process_handle cb);
void intc_irq_unregister(intc_event_e e);

#endif  //__INTC_H__

