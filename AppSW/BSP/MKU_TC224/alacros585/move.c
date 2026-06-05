//------------------------------------------------------------------------------
#include "move.h"
//------------------------------------------------------------------------------
// Функция блокирования частоты
void DieselBlock()
{
  DataX->Diesel.Signs.Bits.BlockFreq = 1;
}

//------------------------------------------------------------------------------
// Функция разблокирования частоты
void DieselUnBlock()
{
  DataX->Diesel.Signs.Bits.BlockFreq = 0;;
}

//------------------------------------------------------------------------------
// Функция принудительного задания частоты
void DieselForceSet(uint16_t Freq)
{
  // задаем значение на которое регулируем
  DataX->Diesel.ForceFreq = Freq;
  // ставим форсирование
  DataX->Diesel.Signs.Bits.Force     = 1;

  // конкретные диапазоны смотреть
  if (abs(DIESELYAMZFREQSLOW - Freq) < DIESELDELTATASK)
    DataX->Diesel.Signs.Bits.TaskAuto = 0x01;
  else if (abs(DIESELYAMZFREQMID - Freq) < DIESELDELTATASK)
    DataX->Diesel.Signs.Bits.TaskAuto = 0x02;
  else if (abs(DIESELYAMZFREQFAST - Freq) < DIESELDELTATASK)
    DataX->Diesel.Signs.Bits.TaskAuto = 0x03;
  else
  {
    // задание с кнопок сбрасываем
    DataX->Diesel.Signs.Bits.TaskAuto  = 0x00;
    // индикацию сбрасываем
    OutputX->Diesel.Signs.Bits.LedSlow   = 0;
    OutputX->Diesel.Signs.Bits.LedMid    = 0;
    OutputX->Diesel.Signs.Bits.LedFast   = 0;
  }
}

//------------------------------------------------------------------------------
// Функция отмены принудительного задания частоты
void DieselUnForceSet(void)
{
  // просто алиас для снятия блокировки
  DieselUnBlock();
}

//------------------------------------------------------------------------------
// функция инициализации дизеля
void DieselInital(void)
{

}

//------------------------------------------------------------------------------
// функция управления дизелем (условное управление и диагностика)
// вход: длительность рабочего цикла
void DieselWork(uint16_t Duration)
{
  // проверка признака работы
  if (InputX->Diesel.Freq > DIESELFREQSTOP)
  {
    if ((0 == DataX->Diesel.Signs.Bits.On) &&
        (0 == DataX->Diesel.Signs.Bits.OnStrobe))
    {
      DataX->Diesel.Signs.Bits.OnStrobe      = 1;
      // если конфигурация дизель Cummins
      if (ComplectDieselCummins == InputX->HMI.Complect.Diesel)
        OutputX->Diesel.TaskFreq  = DIESELCUMMINSFREQSLOW;
      // если конфигурация дизель ЯМЗ
      if (ComplectDieselYamz == InputX->HMI.Complect.Diesel)
        OutputX->Diesel.TaskFreq  = DIESELYAMZFREQSLOW;
    }
    else
    {
      DataX->Diesel.Signs.Bits.OnStrobe    = 0;
    }
    // дизель запущен
    DataX->Diesel.Signs.Bits.On = 1;
  }
  else
  {
    DataX->Diesel.Signs.Bits.On = 0;
  }

  // если дизель остановлен, управление не осуществляем
  if (0 == DataX->Diesel.Signs.Bits.On)
  {
    // подсветка
    OutputX->Diesel.Signs.Bits.LedFast  = 0;
    OutputX->Diesel.Signs.Bits.LedMid   = 0;
    OutputX->Diesel.Signs.Bits.LedSlow  = 0;
    // задание
    OutputX->Diesel.TaskFreq            = 0;
    // снимаем ХХ
    OutputX->Diesel.Signs.Bits.SetHH    = 1;
    // выходим
    return;
  }

  // определяем ручной или автоматический режим набора частоты
  if (1 == InputX->HMI.Display.Signs.Bits.DslAuto)
  {
    // если конфигурация дизель ЯМЗ - то возможен автомат, иначе нет
    if (ComplectDieselYamz == InputX->HMI.Complect.Diesel)
    {
      DataX->Diesel.Signs.Bits.Auto = 1;
    }
    if (ComplectDieselCummins == InputX->HMI.Complect.Diesel)
    {
      DataX->Diesel.Signs.Bits.Auto = 0;
    }
  }
  else
  {
    DataX->Diesel.Signs.Bits.Auto = 0;
  }

  // частота блокируется
  if (0 == DataX->Diesel.Signs.Bits.BlockFreq)
  {
    // при одинаковом задании формируем ошибку и выходим
    if ((InputX->HMI.Panel.Bits.DslSlow + InputX->HMI.Panel.Bits.DslSlow +
         InputX->HMI.Panel.Bits.DslFast) > 1)
    {
      DataX->Diesel.Signs.Bits.CmdError = 1;
    }
    else
    {
      DataX->Diesel.Signs.Bits.CmdError = 0;
    }
    // автоматический режим
    if (1 == DataX->Diesel.Signs.Bits.Auto)
    {
      // конфигурация для ЯМЗ
      if (ComplectDieselYamz == InputX->HMI.Complect.Diesel)
      {
        // должна быть нажата только одна клавиша
        int btn = InputX->HMI.Panel.Bits.DslSlow +
                  InputX->HMI.Panel.Bits.DslMid +
                  InputX->HMI.Panel.Bits.DslFast;
        if ((1 == btn) || (1 == DataX->Diesel.Signs.Bits.OnStrobe))
        {
          // разбираем нажатие клавиш
          if (1 == InputX->HMI.Panel.Bits.DslFast)
          {
            // номинальная частота
            //OutputX->Diesel.TaskFreq            = DIESELYAMZFREQFAST;
            DieselForceSet(DIESELYAMZFREQFAST);
            // снимаем ХХ
            OutputX->Diesel.Signs.Bits.SetHH    = 0;
            DataX->Diesel.Signs.Bits.TaskAuto   = 0x03;
          }

          else if (1 == InputX->HMI.Panel.Bits.DslMid)
          {
            // промежуточная частота
            // номинальная частота
            //OutputX->Diesel.TaskFreq            = DIESELYAMZFREQMID;
            DieselForceSet(DIESELYAMZFREQMID);
            // снимаем ХХ
            OutputX->Diesel.Signs.Bits.SetHH    = 0;
            DataX->Diesel.Signs.Bits.TaskAuto  = 0x02;
          }

          // если нажата клавиша или же если дизель только заведен
          else if ((1 == InputX->HMI.Panel.Bits.DslSlow) ||
                   (1 == DataX->Diesel.Signs.Bits.OnStrobe))
          {
            // промежуточная частота
            // номинальная частота
            //OutputX->Diesel.TaskFreq            = DIESELYAMZFREQSLOW;
            DieselForceSet(DIESELYAMZFREQSLOW);
            // снимаем ХХ
            OutputX->Diesel.Signs.Bits.SetHH    = 1;
            DataX->Diesel.Signs.Bits.TaskAuto   = 0x01;
          }
        }
      }
      // конфигурация для Камминс
      // не предусматривается для автоматического режима
    }
    else
    {
      // ручной режим
      // конфигурация для ЯМЗ
      if (ComplectDieselYamz == InputX->HMI.Complect.Diesel)
      {
        // сброс автозадания
        DataX->Diesel.Signs.Bits.TaskAuto = 0;
        // сброс частоты
        // обрабатываем задание кнопками
        if ((1 == InputX->HMI.Panel.Bits.DslSlow) &&
            (0 == InputX->HMI.Panel.Bits.DslFast))
        {
          OutputX->Diesel.Signs.Bits.LedSlow   = 1;
          // сброс частоты
          OutputX->Diesel.TaskFreq -= DIESEFREQDELTASLOW;
          // ускоренный набор частоты
          if (DataX->Diesel.MinusFreqTime >= DIESELFREQMINUSMORETIME)
          {
            OutputX->Diesel.TaskFreq -= DIESELFREQDELTAFAST;
            // сбрасываем счетчик
            DataX->Diesel.MinusFreqTime = 0;
          }
          // счетчик нажатия
          DataX->Diesel.MinusFreqTime++;
        }
        else if ((0 == InputX->HMI.Panel.Bits.DslSlow) &&
                 (1 == InputX->HMI.Panel.Bits.DslFast))
        {
          // набор частоты
          OutputX->Diesel.Signs.Bits.LedFast   = 1;
          OutputX->Diesel.TaskFreq += DIESEFREQDELTASLOW;
          // ускоренный набор частоты
          if (DataX->Diesel.PlusFreqTime >= DIESELFREQPLUSMORETIME)
          {
            OutputX->Diesel.TaskFreq += DIESELFREQDELTAFAST;
            // сбрасываем счетчик
            DataX->Diesel.PlusFreqTime = 0;
          }
          // счетчик нажатия
          DataX->Diesel.PlusFreqTime++;
        }
        else
        {
          // сбрасываем таймеры кнопок
          DataX->Diesel.MinusFreqTime = 0;
          DataX->Diesel.PlusFreqTime  = 0;
          // заданная частота равна текущей получаемой
          //OutputX->Diesel.TaskFreq = InputX->Diesel.Freq;
          // округляем заданную до 10
          //OutputX->Diesel.TaskFreq /= DIESEFREQDELTASLOW;
          //OutputX->Diesel.TaskFreq *= DIESEFREQDELTASLOW;
          // снимаем светодиоды
          OutputX->Diesel.Signs.Bits.LedSlow   = 0;
          OutputX->Diesel.Signs.Bits.LedMid    = 0;
          OutputX->Diesel.Signs.Bits.LedFast   = 0;
        }
        // заданную частоту проверяем на граничные условия для конкретного дизеля
        if (OutputX->Diesel.TaskFreq < DIESELYAMZFREQSLOW)
          OutputX->Diesel.TaskFreq = DIESELYAMZFREQSLOW;
        if (OutputX->Diesel.TaskFreq > DIESELYAMZFREQFAST)
          OutputX->Diesel.TaskFreq = DIESELYAMZFREQFAST;
        // если частота не равна ХХ, то снимаем ХХ
        if (DIESELYAMZFREQSLOW != OutputX->Diesel.TaskFreq)
          OutputX->Diesel.Signs.Bits.SetHH = 0;
        else
          OutputX->Diesel.Signs.Bits.SetHH = 1;
      }
      // конфигурация для Камминс
      if (ComplectDieselCummins == InputX->HMI.Complect.Diesel)
      {
        // набор частоты дискретными сигналами
        if ((1 == InputX->HMI.Panel.Bits.DslSlow) &&
            (0 == InputX->HMI.Panel.Bits.DslFast))
        {
          // сброс частоты
          OutputX->Diesel.Signs.Bits.FuelMinus = 1;
          OutputX->Diesel.Signs.Bits.FuelPlus  = 0;
        }
        else if ((0 == InputX->HMI.Panel.Bits.DslSlow) &&
                 (1 == InputX->HMI.Panel.Bits.DslFast))
        {
          // набор частоты
          OutputX->Diesel.Signs.Bits.FuelMinus = 0;
          OutputX->Diesel.Signs.Bits.FuelPlus  = 1;
        }
        else
        {
          // при любых других командах, сброс сигналов управления
          OutputX->Diesel.Signs.Bits.FuelMinus = 0;
          OutputX->Diesel.Signs.Bits.FuelPlus  = 0;
          // снимаем светодиоды
          OutputX->Diesel.Signs.Bits.LedSlow   = 0;
          OutputX->Diesel.Signs.Bits.LedMid    = 0;
          OutputX->Diesel.Signs.Bits.LedFast   = 0;
        }
      }
    }
  }

  // отработка форсирования на всех движках
  // блокировка двигателя не запрещает форсирование
  if (1 == DataX->Diesel.Signs.Bits.Force)
  {
    // конфигурация для Камминс
    if (ComplectDieselCummins == InputX->HMI.Complect.Diesel)
    {
      ;
    }
    // конфигурация ямз
    if (ComplectDieselYamz == InputX->HMI.Complect.Diesel)
    {
      // выдаем заданное значение частоты
      int delta = (OutputX->Diesel.TaskFreq - DataX->Diesel.ForceFreq);
      if (delta > DIESELFREQDELTAFAST)
        delta = DIESELFREQDELTAFAST;
      if (delta < -DIESELFREQDELTAFAST)
        delta = -DIESELFREQDELTAFAST;
      // задание на выполнение
      OutputX->Diesel.TaskFreq += -delta;
      // ограничение на частоту
      // проверка завершения
      if (abs(OutputX->Diesel.TaskFreq - DataX->Diesel.ForceFreq) <
        DIESELDELTATASK)
      {
        // завершаем форсирование
        DataX->Diesel.Signs.Bits.Force     = 0;
        // задаем итоговую частоту
        OutputX->Diesel.TaskFreq = DataX->Diesel.ForceFreq;
        OutputX->Diesel.Signs.Bits.SetHH = 0;
      }
    }
  }
  else
  {
    ;
  }

  // диагностика состояния задания в автоматическом режиме
  // проверить что тут у нас ЯМЗ комплектация или для других комплектаций по аналогии
  if (ComplectDieselYamz == InputX->HMI.Complect.Diesel)
  {
    if (1 == InputX->HMI.Display.Signs.Bits.DslAuto)
    {
      // если частота заданная и фактическая отличны, то мигаем
      // иначе подсвечиваем нужную
      int blink = 0;
      int delta = abs(InputX->Diesel.Freq - OutputX->Diesel.TaskFreq);
      if (delta > DIESELDELTATASK)
        blink = 1;
      // определяем светодиод
      switch (DataX->Diesel.Signs.Bits.TaskAuto)
      {
        case 0x00:
        {
          // конкретные диапазоны смотреть
          if (abs(DIESELYAMZFREQSLOW - OutputX->Diesel.TaskFreq) < DIESELDELTATASK)
            DataX->Diesel.Signs.Bits.TaskAuto = 0x01;
          if (abs(DIESELYAMZFREQMID - OutputX->Diesel.TaskFreq) < DIESELDELTATASK)
            DataX->Diesel.Signs.Bits.TaskAuto = 0x02;
          if (abs(DIESELYAMZFREQFAST - OutputX->Diesel.TaskFreq) < DIESELDELTATASK)
            DataX->Diesel.Signs.Bits.TaskAuto = 0x03;
          // индикацию сбрасываем
          OutputX->Diesel.Signs.Bits.LedSlow   = 0;
          OutputX->Diesel.Signs.Bits.LedMid    = 0;
          OutputX->Diesel.Signs.Bits.LedFast   = 0;
        }
        break;
        case 0x01:
        {
          if (0 == blink)
            OutputX->Diesel.Signs.Bits.LedSlow   = 1;
          else
          {
            if (0 == (DataX->Srv.TimeLED % DIESELLEDBLINK))
            {
              OutputX->Diesel.Signs.Bits.LedSlow   = !OutputX->Diesel.Signs.Bits.LedSlow;
              OutputX->Diesel.Signs.Bits.LedMid    = 0;
              OutputX->Diesel.Signs.Bits.LedFast   = 0;
            }
          }
        }
        break;
        case 0x02:
        {
          if (0 == blink)
            OutputX->Diesel.Signs.Bits.LedMid   = 1;
          else
          {
            if (0 == (DataX->Srv.TimeLED % DIESELLEDBLINK))
            {
              OutputX->Diesel.Signs.Bits.LedSlow   = 0;
              OutputX->Diesel.Signs.Bits.LedMid    = !OutputX->Diesel.Signs.Bits.LedMid;
              OutputX->Diesel.Signs.Bits.LedFast   = 0;
            }
          }
        }
        break;
        case 0x03:
        {
          if (0 == blink)
            OutputX->Diesel.Signs.Bits.LedFast   = 1;
          else
          {
            if (0 == (DataX->Srv.TimeLED % DIESELLEDBLINK))
            {
              OutputX->Diesel.Signs.Bits.LedSlow   = 0;
              OutputX->Diesel.Signs.Bits.LedMid    = 0;
              OutputX->Diesel.Signs.Bits.LedFast   = !OutputX->Diesel.Signs.Bits.LedFast;
            }
          }
        }
        break;
      }
    }
  }
}

//------------------------------------------------------------------------------
// стояночный тормоз
void ParkingWork(void)
{
  // предыдущий сигнал
  static int HMIPanelBitsParkingBrake;
  // команда на переключение тормоза
  int Change = 0;
  if ((1 == InputX->HMI.Panel.Bits.Parking) && (0 == HMIPanelBitsParkingBrake))
    Change = 1;
  HMIPanelBitsParkingBrake = InputX->HMI.Panel.Bits.Parking;
  if (0 == OutputX->Transmission.Bits.ParkingBrake)
  {
    // тормоз сейчас включен
    // отключаем в любом случае
    // потом добавить если дизель заведен
    if (1 == Change)
    {
      OutputX->Transmission.Bits.ParkingBrake = 1;
      OutputX->Transmission.Bits.ParkingLED   = 0;
      //SetHorn(100);
    }
    else
    {
      // по умолчанию после перезагрузки
      OutputX->Transmission.Bits.ParkingBrake = 0;
      OutputX->Transmission.Bits.ParkingLED   = 1;
    }
  }
  else
  {
    // тормоз сейчас отключен
    if (1 == Change)
    {
      // если скорости нет, включаем
      //if (InputX->Transmission.Velocity == 0)
        OutputX->Transmission.Bits.ParkingBrake = 0;
        OutputX->Transmission.Bits.ParkingLED   = 1;
        //SetHorn(100);
    }
  }
  // если дизель остановлен, то включаем паркинг
  if (0 == DataX->Diesel.Signs.Bits.On)
  {
    OutputX->Transmission.Bits.ParkingBrake = 0;
    OutputX->Transmission.Bits.ParkingLED   = 1;
  }
}

//------------------------------------------------------------------------------
// скорость движения
void CalcVelocity(void)
{
  // временные настройки - потом их отправить в комплектацию
  uint16_t z = 59;
  float i    = 17.17;
  float pi   = 3.1415926;
  float r    = 0.83;

  float tmpvelocity = 2 * InputX->Transmission.VelocityHZ10 * pi * r * 3.6 / (z * i);

  DataX->Transmission.VelocityKMH10 = (uint16_t)(tmpvelocity);
}
//------------------------------------------------------------------------------
