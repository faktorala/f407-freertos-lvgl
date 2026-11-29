#ifndef __KEY_H
#define __KEY_H

#include "main.h"

/* ============================ Configuration ============================ */

/* Number of keys */
#define KEY_NUM                4

/* Call period of Key_Scan_Task(), in ms.
 * It must match the timer interrupt period:
 *   TIM1 = 168MHz / 168 / 1000 = 1kHz -> 1ms
 * See MX_TIM1_Init() in tim.c. Change the timer prescaler and you must
 * change this too. */
#define KEY_SCAN_PERIOD_MS     1

/* Timing parameters: always written in ms and converted to scan ticks
 * by KEY_TICKS() */
#define KEY_DEBOUNCE_MS        10     /* debounce confirmation time */
#define KEY_SHORT_PRESS_MS     100    /* minimum duration for a short press */
#define KEY_LONG_PRESS_MS      1000   /* long press threshold */
#define KEY_DOUBLE_GAP_MS      200    /* double-click window; timeout means single click */
#define KEY_LONG_HOLD_MS       500    /* repeat interval after a long press is confirmed */

/* Event queue depth per key (ring buffer; when full the newest event is dropped) */
#define KEY_EVENT_QUEUE_LEN    4

/* ms -> scan ticks (compile-time constant, no runtime cost) */
#define KEY_TICKS(ms)          ((uint32_t)((ms) / (KEY_SCAN_PERIOD_MS)))

/* ============================ Types ============================ */

/* Key index. NOTE: the index is also the subscript into key_pins[], so it
 * must start at 0 and be contiguous. */
typedef enum {
    KEY_1 = 0,
    KEY_2,
    KEY_3,
    KEY_4
} KeyIndex_TypeDef;

typedef enum {
    KEY_EVENT_NONE = 0,     /* no event (also the "queue empty" return value) */
    KEY_EVENT_SHORT,        /* single click: released, then no second press within KEY_DOUBLE_GAP_MS */
    KEY_EVENT_DOUBLE,       /* double click */
    KEY_EVENT_LONG,         /* long press confirmed (held for KEY_LONG_PRESS_MS) */
    KEY_EVENT_LONG_HOLD,    /* repeat events while the long press is held */
    KEY_EVENT_LONG_RELEASE  /* released after a long press */
} KeyEvent_TypeDef;

/* Pin mapping */
typedef struct {
    GPIO_TypeDef *port;
    uint16_t      pin;
} KeyPin_TypeDef;

/* ============================ API ============================ */

/* Init. Call after MX_GPIO_Init() and before HAL_TIM_Base_Start_IT() */
void Key_Init(void);

/* Scan task. Must be called periodically from the TIM1 update interrupt
 * (HAL_TIM_PeriodElapsedCallback). */
void Key_Scan_Task(void *arg);

/* --- Event reading (user/task context) --- */

/* Pop one event and clear it; returns KEY_EVENT_NONE when empty.
 * This is the one you normally want. */
KeyEvent_TypeDef Key_PopEvent(uint8_t key_index);

/* Look at the head event without removing it */
KeyEvent_TypeDef Key_PeekEvent(uint8_t key_index);

/* Drop all pending events of one key */
void Key_FlushEvents(uint8_t key_index);

/* Drop all pending events of every key */
void Key_FlushAllEvents(void);

/* --- State queries --- */

/* 1 = currently pressed (debounced) */
uint8_t Key_IsPressed(uint8_t key_index);

/* 1 = released, 0 = pressed (raw level, not debounced). Debug use only. */
uint8_t Key_GetRawState(uint8_t key_index);

#endif /* __KEY_H */
