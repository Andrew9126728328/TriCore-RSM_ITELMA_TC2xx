//------------------------------------------------------------------------------
#include "safety.h"
//------------------------------------------------------------------------------
// ‘ункци€ сигнала
void HornWork(void)
{
  // даем сигнал если есть задание на сигнал
  // и врем€ звучани€ сигнала меньше (еще не вышло)
  // !!! далее усложить дл€ задержки сигнала и переименовать ее
  if (GetHorn())
  {
    // подаем сигнал
    OutputX->Safety.Bits.Horn = 1;
  }
  else
  {
    OutputX->Safety.Bits.Horn = 0;
  }
  // врем€ увеличиваем
  DataX->Safety.Horn.DurationFact += 1;
  // временно дл€ отладки
  // включаем сигнал пока есть нажатие клавиши заднего привода
  if (0 == GetHorn())
    OutputX->Safety.Bits.Horn = InputX->HMI.Panel.Bits.Rear ||
      InputX->HMI.Joystick.Bits.Signal;
}
//------------------------------------------------------------------------------
// ‘ункци€ задани€ сигнала
// длительность сигнала (циклов)
void SetHorn(uint16_t Duration)
{
  // задаем врем€ сигнала
  DataX->Safety.Horn.DurationTask = Duration;
  // начинаем отсчет времени сигнала заново
  DataX->Safety.Horn.DurationFact = 0;
}
//------------------------------------------------------------------------------
// ‘ункци€ диагностики сигнала
// возвращает работает ли сигнал в этот момент
uint8_t GetHorn(void)
{
  if (DataX->Safety.Horn.DurationTask > DataX->Safety.Horn.DurationFact)
    return 1;
  else
    return 0;
}

//------------------------------------------------------------------------------
// функци€ обработки кресла
void Chair(uint16_t Duration)
{
  // фактический сигнал
  DataX->Safety.Chair.Signs.Bits.ChairInput = InputX->HMI.Body.Bits.Chair;
  // работает только если скорость менее установленной
  if (DataX->Transmission.VelocityKMH10 < MINVELOCITYKMH10)
  {
    // сейчас нет датчика кресла
    if (0 == DataX->Safety.Chair.Signs.Bits.ChairInput)
    {
      // но он был на прошлом шаге
      if (0 == DataX->Safety.Chair.Signs.Bits.ChairInputOld)
      {
        // запускам таймер
        DataX->Safety.Chair.ChairTime++;
        // если врем€ вышло, то сбрасываем
        if (CHAIRTIME <= DataX->Safety.Chair.ChairTime)
        {
          DataX->Safety.Chair.ChairTime         = CHAIRTIME;
          DataX->Safety.Chair.Signs.Bits.ChairOutput = 0;
        }
        // отдельно формируем предупреждение
        if (CHAIRTIMEWARN <= DataX->Safety.Chair.ChairTime)
        {
          DataX->Safety.Chair.Signs.Bits.ChairWarning = 1;
        }
      }
      else
      {
        // таймер сбрасываем
        DataX->Safety.Chair.ChairTime = 0;
        // предупрежедние снимаем
        DataX->Safety.Chair.Signs.Bits.ChairWarning = 0;
      }
    }
    else
    {
      // если не было датчика кресла, но он по€вилс€, то ставим его
      if (1 == InputX->HMI.Body.Bits.Chair)
      {
        DataX->Safety.Chair.Signs.Bits.ChairOutput  = 1;
        DataX->Safety.Chair.ChairTime               = 0;
        DataX->Safety.Chair.Signs.Bits.ChairWarning = 0;
      }
    }
  }
  else
  {
    // датчик кресла фактический
    // без каких либо задержек
    DataX->Safety.Chair.Signs.Bits.ChairOutput = InputX->HMI.Body.Bits.Chair;
  }
  // фиксируем старое значение фактическое
  DataX->Safety.Chair.Signs.Bits.ChairInputOld  =
    DataX->Safety.Chair.Signs.Bits.ChairInput;
  DataX->Safety.Chair.Signs.Bits.ChairOutputOld =
    DataX->Safety.Chair.Signs.Bits.ChairOutput;
}

//------------------------------------------------------------------------------


//------------------------------------------------------------------------------
