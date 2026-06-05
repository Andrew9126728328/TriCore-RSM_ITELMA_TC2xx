/*
 * pu_data_struct.h
 *
 *  Created on: 26 апр. 2022 г.
 *      Author: 038070
 */

#ifndef APPSW_BSP_PU_TC212_PU_DATA_STRUCT_H_
#define APPSW_BSP_PU_TC212_PU_DATA_STRUCT_H_

#define PU_AI_NUMBER   AI_TOTAL
#define PU_NI_NUMBER   0
#define PU_DI_NUMBER   DI_VADC_TOTAL
#define PU_PWM_NUMBER  PWM_TOTAL
#define PU_DO_NUMBER   DO_TOTAL
typedef struct
{
    struct
    {
        struct                              /* Current inputs */
        {
            uint16_t    val;                /* Value in mA */
            int16_t     offset;             /* Offset in mA */
            uint16_t    gain;               /* Value = value*gain/1000 */
            uint8_t     status;
        }ai[PU_AI_NUMBER];
        struct                              /* Counting inputs */
        {
            uint16_t    vadc;
            uint16_t    freq;
            uint16_t    dtc;
            uint8_t     cntr;
            uint8_t     status;
        }ni[PU_NI_NUMBER];
        struct                              /* Discrete inputs */
        {
            uint8_t     val;                /* Value 00-off, 01-on, 10, 11 - not valid  */
            uint8_t     status;
        }di[PU_DI_NUMBER];
#if DI_MUX_TOTAL <= 16
        uint16_t di_mux;
#elif DI_MUX_TOTAL <= 32
        uint32_t di_mux;
#elif DI_MUX_TOTAL <= 64
        uint64_t di_mux;
#else
#error: Too mutch di mux inputs
#endif
    }inputs;
    struct
    {
        struct                              /* PWM outputs */
        {
            uint16_t    setpoint;
            uint8_t     mode;
            uint8_t     status;
        }pwm[PU_PWM_NUMBER];
        struct                              /* Low side driver */
        {
            uint8_t     setpoint;
            uint8_t     mode;
            uint8_t     status;
        }dout[PU_DO_NUMBER];
    }outputs;
    struct
    {
#if (KBD_COL_TOTAL*KBD_ROW_TOTAL) <= 32
    unsigned int scancode;
#else
#error: KeyBoard Scan Code Too Long
#endif
    }key_board;
}pu_data_t;

extern pu_data_t pu_data;
#endif /* APPSW_BSP_PU_TC212_PU_DATA_STRUCT_H_ */
