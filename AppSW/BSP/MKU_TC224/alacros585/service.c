//------------------------------------------------------------------------------
#include "service.h"
//------------------------------------------------------------------------------
// фары капотов и очистки
void Light(void)
{
  // если скорость есть
  // если режим движения по шоссе
  // если привод НК включен
  // тогда фары отключаются
  // иначе постоянно включены
  if (/*(InputX.Transmission.Velocity > 0)         ||  */
      (1 == InputX->HMI.Body.Bits.IsRoad)/*         ||
      (1 == InputX->PreThreshing.Bits.NKOn)*/)
  {
    OutputX->Service.Bits.ClearLightOn = 0;
  }
  else
  {
    // фары включены сразу с момента начала работы
    OutputX->Service.Bits.ClearLightOn = 1;
  }
}

//------------------------------------------------------------------------------
// индикатор времени для отладки
void TimeLED(uint16_t Duration)
{
  DataX->Srv.TimeLED += 1;
  if ((DataX->Srv.TimeLED % TIMELED) == 0)
  {
    OutputX->Service.Bits.TimeLED = !OutputX->Service.Bits.TimeLED;
    DataX->Srv.TimeLED = 0;
  }
}

//------------------------------------------------------------------------------

