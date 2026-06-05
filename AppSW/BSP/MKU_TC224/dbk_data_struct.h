/*
 * dbk_data_struct.h
 *
 *  Created on: 26 апр. 2022 г.
 *      Author: 038070
 */

#ifndef BSP_DBK12_TC234_DBK_DATA_STRUCT_H_
#define BSP_DBK12_TC234_DBK_DATA_STRUCT_H_

#define AI_NUMBER   37
#define NI_NUMBER   12
#define DI_NUMBER   37
#define PWM_NUMBER  0
#define DO_NUMBER   21
/*---------------------------------------------------------------------------------------------------------------------------------------*/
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
        }ai[AI_NUMBER];
        struct                              /* Counting inputs */
        {
            uint16_t    vadc;
            uint16_t    freq;
            uint16_t    dtc;
            uint8_t     cntr;
            uint8_t     status;
        }ni[NI_NUMBER];
        struct                              /* Discrete inputs */
        {
            uint8_t     val;                /* Value 00-off, 01-on, 10, 11 - not valid  */
            uint8_t     status;
        }di[DI_NUMBER];
    }inputs;
    struct
    {
        struct                              /* PWM outputs */
        {
            uint16_t    setpoint;
            uint8_t     mode;
            uint8_t     status;
        }pwm[PWM_NUMBER];
        struct                              /* Low side driver */
        {
            uint8_t     setpoint;
            uint8_t     mode;
            uint8_t     status;
        }dout[DO_NUMBER];
    }outputs;
}dbk_data_t;
/*---------------------------------------------------------------------------------------------------------------------------------------*/
extern dbk_data_t dbk_data;

#endif /* BSP_DBK12_TC234_DBK_DATA_STRUCT_H_ */
