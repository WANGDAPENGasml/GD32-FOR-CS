#ifndef __BSP_TIMER_GENERAL_H
#define __BSP_TIMER_GENERAL_H

#include "gd32h7xx.h"

/*  通用定时器：TIMER40
 *  用户可根据需求进行更换
 *  有关内容，详见官方用户手册
 */
#define TIMX              TIMER40
#define TIMX_CLK_ENABLE   rcu_periph_clock_enable
#define TIMX_CLK          RCU_TIMER40

/*  此处使用PD11---->AF0:TIMER3_CH_1
 *  用户可根据需求进行更换
 *  有关引脚复用，详见官方Datasheet手册
 */
#define TIMX_CHANNEL_PORT   GPIOD
#define TIMX_CHANNEL_CLK    RCU_GPIOD
#define TIMX_CHANNEL_PIN    GPIO_PIN_11
#define TIMX_CHANNEL        TIMER_CH_1

//#define TIMX_IRQ            TIMER3_IRQn
//#define TIMX_IRQHandler     TIMER3_IRQHandler


#define TIMX_IRQ            TIMER40_IRQn
#define TIMX_IRQHandler     TIMER40_IRQHandler

void Timer_Config(uint16_t psc, uint32_t period, uint32_t pulse);



// 20260206 for encoder, will move to a specified foler.+
typedef enum { ENC_DIR_UP = 0, ENC_DIR_DOWN = 1 } enc_dir_t;
// for encoder0:
// for dev.board, 
#define ENC_TIMER               TIMER3
#define ENC_TIMER_CLK           RCU_TIMER3

#define ENC_A_PORT              GPIOD      // TIMER3_CH0
#define ENC_A_PIN               GPIO_PIN_12
#define ENC_A_GPIO_CLK          RCU_GPIOD

#define ENC_B_PORT              GPIOB
#define ENC_B_PIN               GPIO_PIN_7 // TIMER3_CH1
#define ENC_B_GPIO_CLK          RCU_GPIOB

#define ENC_GPIO_AF             GPIO_AF_2   // according datasheet V2

#define ENC_PERIOD              (4096 - 1)
void encoder_init(void);
#define SAMPLE_MS   10
int32_t encoder_get_count(void);
FlagStatus encoder_is_dir_down(void);
int32_t cnt_diff_wrap(int32_t curr, int32_t prev);
enc_dir_t encoder_get_dir_by_diff(void);

// for encoder2:
#define ENC2_TIMER              TIMER2
#define ENC2_TIMER_CLK          RCU_TIMER2

#define ENC2_A_PORT             GPIOC
#define ENC2_A_PIN              GPIO_PIN_6
#define ENC2_A_GPIO_CLK         RCU_GPIOC

#define ENC2_B_PORT             GPIOC
#define ENC2_B_PIN              GPIO_PIN_7
#define ENC2_B_GPIO_CLK         RCU_GPIOC

#define ENC2_GPIO_AF            GPIO_AF_2   // 
#define ENC2_PERIOD             (4096*8 - 1)
void encoder2_init(void);
int32_t encoder2_get_count(void);
int32_t enc2_cnt_diff_wrap(int32_t curr, int32_t prev);
typedef enum { ENC2_DIR_UP = 0, ENC2_DIR_DOWN = 1 } enc2_dir_t;

// for encoder3:
#define ENC3_TIMER               TIMER1
#define ENC3_TIMER_CLK           RCU_TIMER1

#define ENC3_A_PORT              GPIOA
#define ENC3_A_PIN               GPIO_PIN_15
#define ENC3_A_GPIO_CLK          RCU_GPIOA

#define ENC3_B_PORT              GPIOB
#define ENC3_B_PIN               GPIO_PIN_3
#define ENC3_B_GPIO_CLK          RCU_GPIOB

#define ENC3_GPIO_AF             GPIO_AF_1   // ← 按照 datasheet 进行替换

/* 编码器计数范围，根据 PPR×倍频设置 */
#define ENC3_PERIOD              (4096*8  - 1)
void encoder3_init(void);
int32_t encoder3_get_count(void);
int32_t encoder3_cnt_diff_wrap(int32_t curr, int32_t prev);
typedef enum { ENC3_DIR_UP = 0, ENC3_DIR_DOWN = 1 } enc3_dir_t;
enc3_dir_t encoder3_get_dir_by_diff(int32_t *p_dcnt);

#endif // !__BSP_TIMER_GENERAL_H
