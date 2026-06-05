//------------------------------------------------------------------------------
// Harvester ACROS-585
// Functions of link between application and low layers
//------------------------------------------------------------------------------
#ifndef MIDDLEWARE_H
#define MIDDLEWARE_H
//------------------------------------------------------------------------------
#include <stdint.h>
//------------------------------------------------------------------------------
#include "iostruct.h"
#include "globalvars.h"
#include "construct.h"
//------------------------------------------------------------------------------
#include "bsp.h"
//------------------------------------------------------------------------------
// позже сделаем отдельную функцию в прикладном - обработка КО!!!
// перечисление для кнопок пульта в CAN
typedef enum
{
  // вправо на крестике
  pcRight = 0,
  // вверх на крестике
  pcUp,
  // ввод на крестике
  pcEnter,
  // влево на крестике
  pcLeft,
  // низ на крестике
  pcDown,
  // клавиша отмена
  pcEsc,
  // двигатель средне
  pcMid,
  // клавиша 7 - зазор деки плюс
  pcDekaPlus,
  // клавиша 6 - вентилятор плюс
  pcFanPlus,
  // двигатель быстро
  pcFast,
  // клавиша 8 - молотильный плюс
  pcDrumPlus,
  // двигатель медленно
  pcSlow,
  // клавиша 13 - вентилятор минус
  pcFanMinus,
  // клавиша 14 - зазор деки минус
  pcDekaMinus,
  // клавиша 11 - молотильный минус
  pcDrumMinus,
  // клавиша 9 - мотовило плюс
  pcMotoPlus,
  // клавиша 12 - мотовило минус
  pcMotoMinus,
  // реверс наклонки
  pcReverse,
  // клавиша 17 - удлинитель минус
  pcLongMinus,
  // клавиша 16 - нижнее решето плюс
  pcSieveDownPlus,
  // клавиша 20 - верхнее решето минус
  pcSieveUpMinus,
  // клавиша 18 - нижнее решето минус
  pcSieveDownMinus,
  // клавиша 19 - верхнее решето плюс
  pcSieveUpPlus,
  // клавиша 15 - удлинитель плюс
  pcLongPlus,
  // отсутствующая клавиша
  pcNone,
  // клавиша 24 - крыша закрыть
  pcRoofClose,
  // клавиша 22 - стояночный
  pcParking,
  // клавиша 25 - задний привод
  pcRear,
  // клавиша 21 - вибродно
  pcVibro,
  // клавиша 23 - крыша открыть
  pcRoofOpen,
  // общее количество клавиш
  pcCount
}
tPanelInCAN;

// получение значения бита по маске однобитовой
// !!! написать шаблонную под плюсы !!!
// вход: значение переменной
// вход: номер бита проверяемого
uint8_t GetBit(uint32_t Value, tPanelInCAN NumberOfBit);
//------------------------------------------------------------------------------
// InData function - prepare data for next STEP in application layer
void InData(void);
// OutDebugData function - prepare data after STEP for DEBUG information
void OutDebugData(void);
// OutData function - prepare data after STEP in application layer
void OutData(void);
// send can mess
int MiddleWareCANSend(const can_message_t *can_message);
//------------------------------------------------------------------------------
#else
//------------------------------------------------------------------------------
extern void MiddleWareInital(void);
extern void InData(void);
extern void OutDebugData(void);
extern void OutData(void);
extern int MiddleWareCANSend(const can_message_t *can_message);
//------------------------------------------------------------------------------
#endif
//------------------------------------------------------------------------------
