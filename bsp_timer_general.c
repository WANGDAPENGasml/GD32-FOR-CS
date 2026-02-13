/**
 ******************************************************************************
 * @file    bsp_timer_general.c
 * @author  embedfire
 * @version V1.0
 * @date    2023
 * @brief   通用定时器初始化函数
 ******************************************************************************
 * @attention
 *
 * 实验平台：野火 GDH759IMK6-GD32开发板
 * 论坛      ：http://www.firebbs.cn
 * 官网      ：https://embedfire.com/
 * 淘宝      ：https://yehuosm.tmall.com/
 *
 ******************************************************************************
 */

#include "timer/bsp_timer_general.h"

static void GPIO_Config(void)
{
    /* 配置GPIO */
    /* 使能GPIO时钟 */
    rcu_periph_clock_enable(TIMX_CHANNEL_CLK);

    /* GPIO引脚复用 */
    gpio_af_set(TIMX_CHANNEL_PORT, GPIO_AF_0, TIMX_CHANNEL_PIN);

    gpio_mode_set(TIMX_CHANNEL_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, TIMX_CHANNEL_PIN);
    /* 配置GPIO输出模式和速度 */
    gpio_output_options_set(TIMX_CHANNEL_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_60MHZ, TIMX_CHANNEL_PIN);
}

void Timer_Config(uint16_t psc, uint32_t period, uint32_t pulse)
{

    /* GPIO初始化 */
    GPIO_Config();

    /* 使能TIMX时钟 */
    rcu_periph_clock_enable(TIMX_CLK);

    /* TIMX复位 */
    timer_deinit(TIMX);

    /* =======================配置TIMX时基单元================== */
    timer_parameter_struct timer_initpara;
    /* TIMX结构体初始化 */
    timer_struct_para_init(&timer_initpara);
    timer_initpara.prescaler = psc - 1;
    timer_initpara.alignedmode = TIMER_COUNTER_EDGE;
    timer_initpara.counterdirection = TIMER_COUNTER_UP;
    timer_initpara.period = (uint64_t)(period - 1);
    timer_initpara.clockdivision = TIMER_CKDIV_DIV1;
    timer_initpara.repetitioncounter = 0;
    timer_init(TIMX, &timer_initpara);

    /* =====================配置TIMX输出比较单元================= */
    timer_oc_parameter_struct timer_oc_initstruct;
    /* 通道空闲状态 */
    timer_oc_initstruct.ocidlestate = TIMER_OC_IDLE_STATE_LOW;
    /* 互补通道空闲状态 */
    timer_oc_initstruct.ocnidlestate = TIMER_OCN_IDLE_STATE_HIGH;
    /* 互补通道输出极性 */
    timer_oc_initstruct.ocnpolarity = TIMER_OCN_POLARITY_HIGH;
    /* 通道输出极性 */
    timer_oc_initstruct.ocpolarity = TIMER_OC_POLARITY_HIGH;
    /* 互补通道输出失能 */
    timer_oc_initstruct.outputnstate = TIMER_CCXN_DISABLE;
    /* 通道输出使能 */
    timer_oc_initstruct.outputstate = TIMER_CCX_ENABLE;
    timer_channel_output_config(TIMX, TIMX_CHANNEL, &timer_oc_initstruct);

    /* =====================配置输出模式和比较值================== */
    /* 配置输出比较模式 */
    timer_channel_output_mode_config(TIMX, TIMX_CHANNEL, TIMER_OC_MODE_PWM0);
    /* 配置比较值 */
    timer_channel_output_pulse_value_config(TIMX, TIMX_CHANNEL, pulse);
    /* 使能通道输出比较影子寄存器 */
    timer_channel_output_shadow_config(TIMX, TIMX_CHANNEL, TIMER_OC_SHADOW_ENABLE);

    /* 使能通道输出 */
    timer_primary_output_config(TIMX, ENABLE);
    /* 使能定时器自动重载影子寄存器 */
    timer_auto_reload_shadow_enable(TIMX);
		
	
    //20251129
    //timer_interrupt_enable(TIMX, TIMER_INT_UP);
    /* 可选：使能通道捕获/比较中断 */
    timer_interrupt_enable(TIMX, TIMER_INT_CH1);  // 根据实际通道选择
    nvic_irq_enable(TIMX_IRQ, 2, 0);  // 优先级根据实际需求调整
		
    /* 使能TIMX */
    timer_enable(TIMX);
}
//20260209 for encoder
// ====== GPIO for encoder TIMER3 CH0 CH1 ====== 
static void encoder_gpio_init(void)
{
    rcu_periph_clock_enable(ENC_A_GPIO_CLK);
    rcu_periph_clock_enable(ENC_B_GPIO_CLK);

    /* A ：PD12 -> TIMER3_CH0 (TI1) */
    gpio_af_set(ENC_A_PORT, ENC_GPIO_AF, ENC_A_PIN);
    gpio_mode_set(ENC_A_PORT, GPIO_MODE_AF, GPIO_PUPD_PULLUP, ENC_A_PIN);
    gpio_output_options_set(ENC_A_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_60MHZ, ENC_A_PIN);

    /* B ：PB7 -> TIMER3_CH1 (TI2) */
    gpio_af_set(ENC_B_PORT, ENC_GPIO_AF, ENC_B_PIN);
    gpio_mode_set(ENC_B_PORT, GPIO_MODE_AF, GPIO_PUPD_PULLUP, ENC_B_PIN);
    gpio_output_options_set(ENC_B_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_60MHZ, ENC_B_PIN);
}

/* ====== TIMER3 编码器模式初始化 ====== */
static void encoder_timer_init(void)
{
    rcu_periph_clock_enable(ENC_TIMER_CLK);
    timer_deinit(ENC_TIMER);

    /* 基本计数参数（编码器模式 PSC=0） */
    timer_parameter_struct base;
    timer_struct_para_init(&base);
    base.prescaler         = 0;
    base.alignedmode       = TIMER_COUNTER_EDGE;
    base.counterdirection  = TIMER_COUNTER_UP;
    base.period            = ENC_PERIOD;
    base.clockdivision     = TIMER_CKDIV_DIV1;
    base.repetitioncounter = 0;
    timer_init(ENC_TIMER, &base);

    /* 输入捕获：适度滤波，抑制毛刺（高频时可调小） */
    timer_ic_parameter_struct ic;
    timer_channel_input_struct_para_init(&ic);
    ic.icpolarity  = TIMER_IC_POLARITY_RISING;          // 极性可按需要调
    ic.icselection = TIMER_IC_SELECTION_DIRECTTI;
    ic.icprescaler = TIMER_IC_PSC_DIV1;
    ic.icfilter    = 0x0F;                              // 0x0~0xF，滤波越大，带宽越低
    timer_input_capture_config(ENC_TIMER, TIMER_CH_0, &ic);  // CH0=CH1

    ic.icpolarity  = TIMER_IC_POLARITY_RISING;
    ic.icselection = TIMER_IC_SELECTION_DIRECTTI;
    ic.icprescaler = TIMER_IC_PSC_DIV1;
    ic.icfilter    = 0x0F;
    timer_input_capture_config(ENC_TIMER, TIMER_CH_1, &ic);  // CH1=CH2

    /* 编码器解码模式：TI12（常用四倍频） */
    timer_quadrature_decoder_mode_config(
        ENC_TIMER,
        TIMER_QUAD_DECODER_MODE2,      // MODE0/1/2 可切换以修正方向
        TIMER_IC_POLARITY_RISING,      // TI1 极性
        TIMER_IC_POLARITY_RISING       // TI2 极性
    );

    /* 初值清零并启用 */
    timer_counter_value_config(ENC_TIMER, 0);
    timer_enable(ENC_TIMER);
}
void encoder_init(void)
{
    encoder_gpio_init();
    encoder_timer_init();
}
int32_t encoder_get_count(void)
{
    return (int32_t)timer_counter_read(ENC_TIMER);
}

  FlagStatus encoder_is_dir_down(void)
{
    return (timer_direction_read(ENC_TIMER) == TIMER_COUNTER_DOWN) ? SET : RESET;
}
/* ====== 简单测速（Δ计数 + 回绕校正） ====== */

 int32_t cnt_diff_wrap(int32_t curr, int32_t prev)
{
    int32_t diff = curr - prev;
    if (diff > (ENC_PERIOD/2))  diff -= (ENC_PERIOD + 1);
    if (diff < -(ENC_PERIOD/2)) diff += (ENC_PERIOD + 1);
    return diff;
}
enc_dir_t encoder_get_dir_by_diff(void)
{
  /* int32_t now  = encoder_get_count();
    int32_t dcnt = cnt_diff_wrap(now, cnt_prev);
    cnt_prev     = now;
    return (dcnt >= 0) ? ENC_DIR_UP : ENC_DIR_DOWN;
    */ 
}

// FOR ENCODER2
static void encoder2_gpio_init(void)
{
    rcu_periph_clock_enable(ENC2_A_GPIO_CLK);
    rcu_periph_clock_enable(ENC2_B_GPIO_CLK);

    /* A 相：PC6 -> TIMER2_CH0 (TI1) */
    gpio_af_set(ENC2_A_PORT, ENC2_GPIO_AF, ENC2_A_PIN);
    gpio_mode_set(ENC2_A_PORT, GPIO_MODE_AF, GPIO_PUPD_PULLUP, ENC2_A_PIN);
    gpio_output_options_set(ENC2_A_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_60MHZ, ENC2_A_PIN);

    /* B 相：PC7 -> TIMER2_CH1 (TI2) */
    gpio_af_set(ENC2_B_PORT, ENC2_GPIO_AF, ENC2_B_PIN);
    gpio_mode_set(ENC2_B_PORT, GPIO_MODE_AF, GPIO_PUPD_PULLUP, ENC2_B_PIN);
    gpio_output_options_set(ENC2_B_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_60MHZ, ENC2_B_PIN);
}

/* ====== TIMER2 编码器模式初始化 ====== */
static void encoder2_timer_init(void)
{
    rcu_periph_clock_enable(ENC2_TIMER_CLK);
    timer_deinit(ENC2_TIMER);

    /* 基本计数参数（编码器模式下建议 PSC=0） */
    timer_parameter_struct base;
    timer_struct_para_init(&base);
    base.prescaler         = 0;
    base.alignedmode       = TIMER_COUNTER_EDGE;
    base.counterdirection  = TIMER_COUNTER_UP;
    base.period            = ENC2_PERIOD;
    base.clockdivision     = TIMER_CKDIV_DIV1;
    base.repetitioncounter = 0;
    timer_init(ENC2_TIMER, &base);

    /* 输入捕获：极性/滤波（icfilter 可按噪声与最高频率调整） */
    timer_ic_parameter_struct ic;
    timer_channel_input_struct_para_init(&ic);
    ic.icpolarity  = TIMER_IC_POLARITY_RISING;          // 需要时可改 FALLING
    ic.icselection = TIMER_IC_SELECTION_DIRECTTI;
    ic.icprescaler = TIMER_IC_PSC_DIV1;
    ic.icfilter    = 0x0F;                              // 0x0~0xF，滤波越大带宽越低
    timer_input_capture_config(ENC2_TIMER, TIMER_CH_0, &ic);  // CH0⇔CH1

    ic.icpolarity  = TIMER_IC_POLARITY_RISING;
    ic.icselection = TIMER_IC_SELECTION_DIRECTTI;
    ic.icprescaler = TIMER_IC_PSC_DIV1;
    ic.icfilter    = 0x0F;
    timer_input_capture_config(ENC2_TIMER, TIMER_CH_1, &ic);  // CH1⇔CH2

    /* 编码器解码模式：TI12（四倍频） */
    timer_quadrature_decoder_mode_config(
        ENC2_TIMER,
        TIMER_QUAD_DECODER_MODE2,      // 可在 MODE0/1/2 间切换以修正方向
        TIMER_IC_POLARITY_RISING,      // TI1 极性
        TIMER_IC_POLARITY_RISING       // TI2 极性
    );

    /* 初值清零并启用 */
    timer_counter_value_config(ENC2_TIMER, 0);
    timer_enable(ENC2_TIMER);
}
void encoder2_init(void)
{
    encoder2_gpio_init();
    encoder2_timer_init();
}

/* ====== 读取位置（CNT） ====== */
int32_t encoder2_get_count(void)
{
    return (int32_t)timer_counter_read(ENC2_TIMER);
}

int32_t enc2_cnt_diff_wrap(int32_t curr, int32_t prev)
{
    int32_t diff = curr - prev;
    if (diff >  (ENC2_PERIOD/2))  diff -= (ENC2_PERIOD + 1);
    if (diff < -(ENC2_PERIOD/2))  diff += (ENC2_PERIOD + 1);
    return diff;
}
// encoder 3
static void encoder3_gpio_init(void)
{
    rcu_periph_clock_enable(ENC3_A_GPIO_CLK);
    rcu_periph_clock_enable(ENC3_B_GPIO_CLK);

    /* A 相：PA15 → TIMER1_CH0 */
    gpio_af_set(ENC3_A_PORT, ENC3_GPIO_AF, ENC3_A_PIN);
    gpio_mode_set(ENC3_A_PORT, GPIO_MODE_AF, GPIO_PUPD_PULLUP, ENC3_A_PIN);
    gpio_output_options_set(ENC3_A_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_60MHZ, ENC3_A_PIN);

    /* B 相：PB3 → TIMER1_CH1 */
    gpio_af_set(ENC3_B_PORT, ENC3_GPIO_AF, ENC3_B_PIN);
    gpio_mode_set(ENC3_B_PORT, GPIO_MODE_AF, GPIO_PUPD_PULLUP, ENC3_B_PIN);
    gpio_output_options_set(ENC3_B_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_60MHZ, ENC3_B_PIN);
}

/* ========= TIMER1 编码器接口初始化 ========= */
static void encoder3_timer_init(void)
{
    rcu_periph_clock_enable(ENC3_TIMER_CLK);
    timer_deinit(ENC3_TIMER);

    timer_parameter_struct base;
    timer_struct_para_init(&base);
    base.prescaler         = 0;
    base.alignedmode       = TIMER_COUNTER_EDGE;
    base.counterdirection  = TIMER_COUNTER_UP;
    base.period            = ENC3_PERIOD;
    base.clockdivision     = TIMER_CKDIV_DIV1;
    base.repetitioncounter = 0;
    timer_init(ENC3_TIMER, &base);

    /* 输入捕获配置 */
    timer_ic_parameter_struct ic;
    timer_channel_input_struct_para_init(&ic);
    ic.icpolarity  = TIMER_IC_POLARITY_RISING;
    ic.icselection = TIMER_IC_SELECTION_DIRECTTI;
    ic.icprescaler = TIMER_IC_PSC_DIV1;
    ic.icfilter    = 0x0F;   // 根据噪声可调小

    timer_input_capture_config(ENC3_TIMER, TIMER_CH_0, &ic);
    timer_input_capture_config(ENC3_TIMER, TIMER_CH_1, &ic);

    /* 编码器接口：TI12 模式（四倍频） */
    timer_quadrature_decoder_mode_config(
        ENC3_TIMER,
        TIMER_QUAD_DECODER_MODE2,      // MODE0/1/2 都可用
        TIMER_IC_POLARITY_RISING,
        TIMER_IC_POLARITY_RISING
    );

    timer_counter_value_config(ENC3_TIMER, 0);
    timer_enable(ENC3_TIMER);
}
void encoder3_init(void)
{
    encoder3_gpio_init();
    encoder3_timer_init();
}
/* ========= CNT 读取 ========= */
int32_t encoder3_get_count(void)
{
    return (int32_t)timer_counter_read(ENC3_TIMER);
}

 int32_t encoder3_cnt_diff_wrap(int32_t curr, int32_t prev)
{
    int32_t diff = curr - prev;

    if (diff >  (ENC3_PERIOD/2))  diff -= (ENC3_PERIOD + 1);
    if (diff < -(ENC3_PERIOD/2))  diff += (ENC3_PERIOD + 1);

    return diff;
}

static int32_t enc3_cnt_prev = 0;

enc3_dir_t encoder3_get_dir_by_diff(int32_t *p_dcnt)
{
    int32_t now  = encoder3_get_count();
    int32_t dcnt = encoder3_cnt_diff_wrap(now, enc3_cnt_prev);
    enc3_cnt_prev = now;

    if (p_dcnt) *p_dcnt = dcnt;

    return (dcnt >= 0) ? ENC3_DIR_UP : ENC3_DIR_DOWN;
}
