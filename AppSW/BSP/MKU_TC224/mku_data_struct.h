/*
 * mku_data_struct.h
 *
 *  Created on: 26 апр. 2022 г.
 *      Author: 038070
 */

#ifndef APPSW_BSP_MKU_TC224_MKU_DATA_STRUCT_H_
#define APPSW_BSP_MKU_TC224_MKU_DATA_STRUCT_H_

/*---------------------------------------------------------------------------------------------------------------------------------------*/
#define MKU_AI_NUMBER   (AI_TOTAL)
#define MKU_NI_NUMBER   (NI_TOTAL+NI_AUX_TOTAL)
#define MKU_DI_NUMBER   (DI_VADC_TOTAL)
#define MKU_PWM_NUMBER  (PWM_TOTAL)
#define MKU_DO_NUMBER   (DO_TOTAL)
#define MKU_J1939_DTC_BUFFER_SIZE (128)

typedef struct
{
    uint32_t    spn:19;
    uint32_t    fmi:5;
    uint32_t    cm:1;
    uint32_t    oc:7;
}dtc_t;
typedef struct
{
    struct
    {
        struct                              /* Current inputs */
        {
            uint16_t    val;                /* Value  */
            int16_t     offset;             /* Offset  */
            uint16_t    gain;               /* Value = value*gain/1000 */
            uint8_t     status;
        }ai[MKU_AI_NUMBER];
        struct                              /* Counting inputs */
        {
            uint16_t    vadc;
            uint16_t    freq;
            uint16_t    dtc;
            uint8_t     cntr;
            uint8_t     status;
        }ni[MKU_NI_NUMBER];
        struct                              /* Discrete inputs */
        {
            uint8_t     val;                /* Value 00-off, 01-on, 10, 11 - not valid  */
            uint8_t     status;
        }di[MKU_DI_NUMBER];
    }inputs;
    struct
    {
        struct                              /* PWM outputs */
        {
            uint16_t    setpoint;
            uint8_t     mode;
            uint8_t     status;
        }pwm[MKU_PWM_NUMBER];
        struct                              /* Low side driver */
        {
            uint8_t     setpoint;
            uint8_t     mode;
            uint8_t     status;
        }dout[MKU_DO_NUMBER];
    }outputs;
    struct
    {
        bool    connect;
        struct
        {
            uint16_t    rpm;
        }setpoint;
        struct
        {
            uint32_t    fuel_used_total;
            uint32_t    hours_of_oper_total;
            uint16_t    rpm;
            uint16_t    fuel_rate;
            uint8_t     load;
            uint8_t     oil_press;
            uint8_t     cool_temp;
        }feedback;
        struct
        {
            struct
            {
                uint16_t    ls;
                dtc_t       dtc[MKU_J1939_DTC_BUFFER_SIZE];
            }dm1;
            struct
            {
                uint16_t    ls;
                dtc_t       dtc[MKU_J1939_DTC_BUFFER_SIZE];
            }dm2;
            struct
            {
                uint16_t    ls;
                dtc_t       dtc[MKU_J1939_DTC_BUFFER_SIZE];
            }dm6;
        }diagnostic;
        struct
        {
            uint16_t    rpm_min;
            uint16_t    rpm_max;
        }settings;
    }engine;
}mku_data_t;
/*---------------------------------------------------------------------------------------------------------------------------------------*/
extern mku_data_t mku_data;

#endif /* APPSW_BSP_MKU_TC224_MKU_DATA_STRUCT_H_ */
