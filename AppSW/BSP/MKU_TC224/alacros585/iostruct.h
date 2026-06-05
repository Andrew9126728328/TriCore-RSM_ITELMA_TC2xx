//------------------------------------------------------------------------------
// Структура ввода-вывода для прикладного уровня ПО
//------------------------------------------------------------------------------
// Генерация кода пока не используется
// Структура входных данных физических и передаваемых по сети
// как это связывать с нижным уровнем пока не ясно.
// !!!
//------------------------------------------------------------------------------
#ifndef IOSTRUCT_H
#define IOSTRUCT_H
//------------------------------------------------------------------------------
// сигналы ПВМ
#include "alctrlsignal.h"
// комплектация комбайна
#include "complect.h"

//------------------------------------------------------------------------------
// структура входные данные прикладного уровня (физические и по сети)
typedef struct
{
  // тестовое значение
  uint32_t Test;

  // безопасность


  // Взаимодействие с оператором
  struct
  {
    // комплектация / выделена отдельно от дисплея
    // так как особо важна и должна регулироваться отдельно
    tComplect Complect;
    // Joystick
    union
    {
      struct
      {
        // сигнал
        uint32_t  Signal                : 1;
        // управление приводом выгрузки
        uint32_t  UnLoad                : 1;
        // Втягивание мотовила
        uint32_t  ReelIn                : 1;
        // выдвижение мотовила
        uint32_t  ReelOut               : 1;
        // подъем мотовила
        uint32_t  ReelUp                : 1;
        // опускание мотовила
        uint32_t  ReelDown              : 1;
        // складывание выгрузной трубы (2 ступени)
        uint32_t  AugerClose1           : 1;
        uint32_t  AugerClose2           : 1;
        // раскладывание выгрузной трубы (2 ступени)
        uint32_t  AugerOpen1            : 1;
        uint32_t  AugerOpen2            : 1;
        // подъем наклонной камеры (2 ступени)
        uint32_t  NKUp1                 : 1;
        uint32_t  NKUp2                 : 1;
        // опускание наклонной камеры (2 ступени)
        uint32_t  NKDown1               : 1;
        uint32_t  NKDown2               : 1;
        // жатка (НК) влево - вынос вперед
        uint32_t  NKLeft                 : 1;
        // жатка (НК) вправо - занос назад
        uint32_t  NKRight                : 1;
        // Управление режимом 1 СКРП
        uint32_t  One                   : 1;
        // Управление режимом 2 СКРП
        uint32_t  Two                   : 1;
        // Функциональная клавиша
        uint32_t  F                     : 1;
        // Аварийное отключение (2 ступени)
        uint32_t  Stop1                 : 1;
        uint32_t  Stop2                 : 1;
        // резерв
        uint32_t  rsvd                  : 11;
      }
      Bits;
      uint32_t Alls;
    }
    Joystick;

    // данные от панели управления
    union
    {
      struct
      {
        // управление для МСМ
        // стрелки курсора и клавиша ввода, отмена
        uint32_t Up                    : 1;
        uint32_t Down                  : 1;
        uint32_t Left                  : 1;
        uint32_t Right                 : 1;
        uint32_t Enter                 : 1;
        uint32_t Esc                   : 1;
        // управление частотой вращения коленвала
        // холостой ход
        uint32_t DslSlow               : 1;
        // низкие обороты
        uint32_t DslMid                : 1;
        // высокие обороты
        uint32_t DslFast               : 1;
        // реверс наклонной камеры
        uint32_t ReverseGrainConveyor  : 1;
        // управление вращением мотовила
        uint32_t ReelFreqUp            : 1;
        uint32_t ReelFreqDown          : 1;
        // управление вращением молотильного барабана
        uint32_t DrumFreqUp            : 1;
        uint32_t DrumFreqDown          : 1;
        // управление частотой вентилятора очистки
        uint32_t FanFreqUp             : 1;
        uint32_t FanFreqDown           : 1;
        // Зазоры дек
        uint32_t ConcaveUp             : 1;
        uint32_t ConcaveDown           : 1;
        // зазоры верхнего решета
        uint32_t TopSieveUp            : 1;
        uint32_t TopSieveDown          : 1;
        // зазоры удлинителя
        uint32_t LongerUp              : 1;
        uint32_t LongerDown            : 1;
        // зазоры нижнего решета
        uint32_t BottomSieveUp         : 1;
        uint32_t BottomSieveDown       : 1;
        // включение вибродна бункера
        uint32_t Vibro                 : 1;
        // управление крышей бункера
        uint32_t RoofOpen              : 1;
        uint32_t RoofClose             : 1;
        // отключение стояночного тормоза
        uint32_t Parking               : 1;
        // включение заднего привода
        uint32_t Rear                  : 1;
        // резерв
        uint32_t Rsvd                  : 3;
      }
      Bits;
      uint32_t Alls;
    }
    Panel;

    // danger button
    union
    {
      struct
      {
        // включение молотилки
        uint8_t MSU                     : 1;
        // включение наклонки
        uint8_t NK                      : 1;
        // резерв
        uint8_t Rsvd                    : 6;
      }
      Bits;
      uint8_t Alls;
    }
    Danger;

    // задания с ПО верхнего уровня (с кадров экрана)
    struct
    {
      // время заданное открытия выгрузного шнека (в мс)
      uint16_t AugerOpenTime;
      // время заданное закрытия выгрузного шнека (в мс)
      uint16_t AugerCloseTime;
      // калибровочное значение открытия крыши бункера (в мв)
      uint16_t BunkerOpenClbr;
      // калибровочное значение закрытия крыши бункера (в мв)
      uint16_t BunkerCloseClbr;
      union
      {
        struct
        {
          // автоматическая регулировка частоты дизеля
          uint16_t DslAuto                : 1;
          // продукт
          // задание на калибровку крыши бункера
          uint16_t ClbrBunker             : 1;
          // настройка в дисплее
          // одновременная работа привода выгрузной и выгрузной трубы
          uint16_t UnLoadAuto             : 1;
          // обмолот
          // автоматическая регулировка частоты барабана
          uint16_t DrumAuto               : 1;
          // резерв
          uint16_t Rsvd                   : 12;
        }
        Bits;
        uint16_t Alls;
      }
      Signs;
    }
    Display;

    // переключатели по кузову
    union
    {
      struct
      {
        // режим движения по шоссе
        uint16_t IsRoad                 : 1;
        // датчик кресла
        uint16_t Chair                  : 1;
        // ИРС в положении измельчитель
        uint16_t IRSChopper             : 1;
        // ИРС в положении валок
        uint16_t IRSRoll                : 1;
        // резерв
        uint16_t Rsvd                   : 13;
      }
      Bits;
      uint16_t Alls;
    }
    Body;
  }
  HMI;

  // Дизель
  struct
  {
    // частота вращения
    int16_t  Freq;
    // давление масла
    float    POil;
    // температура охлаждайки
    float    TWater;
    // тепература во впускном коллекторе
    float    TAirInput;
    // положение предочистителя воздушной системы
    float    AirFilter;
    // уровень топлива
    float    GasPosition;
    union
    {
      struct
      {
        // резерв
        uint16_t Rsvd;
      }
      Bits;
      uint16_t Alls;
    }
    Signs;
  }
  Diesel;

  // трансмиссия
  struct
  {
    // скорость движения в Гц * 10
    int16_t VelocityHZ10;
    // температура ГСТ
    float TGST;
    union
    {
      struct
      {
        //
        // резерв
        uint16_t Rsvd;
      }
      Bits;
      uint16_t Alls;
    }
    Signs;
  }
  Transmission;

  // навесное
  struct
  {
    // частота вращения мотовила
    int16_t ReelFreq;
    union
    {
      struct
      {
        // резерв
        uint16_t Rsvd                     : 16;
      }
      Bits;
      uint16_t Alls;
    }
    Signs;
  }
  Attach;

  // преобмолот
  union
  {
    struct
    {
      // привод НК отключен
      uint16_t NKOff                    : 1;
      // привод НК включен
      uint16_t NKOn                     : 1;
      // резерв
      uint16_t Rsvd                     : 14;
    }
    Bits;
    uint16_t Alls;
  }
  PreThreshing;

  // обмолот
  struct
  {
    // частота молотильного барабана
    uint16_t DrumFreq;
    // частота вентилятора очистки
    uint16_t FanFreq;
    // частота вала привода очистки
    uint16_t ClearShaftFreq;
    union
    {
      struct
      {
        // резерв
        uint16_t Rsvd;
      }
      Bits;
      uint16_t Alls;
    }
    Signs;
  }
  Threshing;

  // дообмолот
  struct
  {
    // частота вала шнека колосового
    uint16_t TailingAugerFreq;
    // частота вращения вала соломотряса
    uint16_t StrawWalkerFreq;
    // датчик домолота
    float AddThreshing;
  }
  AddThreshing;

  // отходы
  struct
  {
    // частота ИРС
    uint16_t IRSFreq;
    union
    {
      struct
      {
        // резерв
        uint16_t Rsvd                     : 14;
      }
      Bits;
      uint16_t Alls;
    }
    Signs;
  }
  Waste;

  // продукт
  struct
  {
    // частота вращения шнека зернового
    uint16_t GrainAugerFreq;
    // датчик положения крыши бункера в В
    uint16_t Roof;
    // потери за очисткой
    float LoseCleaning;
    // потери за соломотрясом
    float LoseStrawWalker;
    union
    {
      struct
      {
        // бункер заполнени на 100%
        uint16_t Bunker100                : 1;
        // бункер заполнен на 75%
        uint16_t Bunker75                 : 1;
        // бункер заполнен на 50%
        uint16_t Bunker50                 : 1;
        // бункер заполнен на 25%
        uint16_t Bunker25                 : 1;
        // бункер заполнен на 0%
        uint16_t Bunker0                  : 1;
        // транспортное положение выгрузного шнека
        uint16_t AugerRoad                : 1;
        // резерв
        uint16_t rsvd                     : 10;
      }
      Bits;
      uint16_t Alls;
    }
    Signs;
  }
  Product;
}
tInputX;

/// !!!! нужно набивать данные в соответствии с таблицей входов выходов
// в таблице продумать представление физических сигналов и представление КАН
// и продумать общую структуру и вложенность структур в нее
// работаем с одной глобальной структурой !!!

//------------------------------------------------------------------------------
// структура выходных данных прикладного уровня (физические и по сети)
typedef struct
{
  // Тестовое значение
  uint32_t Test;

  // безопасноть
  union
  {
    struct
    {
      // сигнал
      uint8_t Horn          : 1;
      // датчик кресла фактический
      uint8_t ChairFact     : 1;
      // резерв
      uint8_t Rsvd          : 6;
    }
    Bits;
    uint8_t Alls;
  }
  Safety;
  // управление интерфейсом
  struct
  {
    // частота заданная на молотильный барабан
    uint16_t DrumFreqTask;
    union
    {
      struct
      {
        // звуковой сигнализатор на дисплее
        uint16_t Beep         : 1;
        // резерв
        uint16_t rsvd         : 15;
      }
      Bits;
      uint16_t Alls;
    }
    Signs;
  }
  HMI;

  // управление дизелем
  struct
  {
    // заданная частота вращения
    int16_t TaskFreq;
    union
    {
      struct
      {
        // команда уменьшение подачи топлива
        uint8_t FuelMinus     : 1;
        // команда увеличение подачи топлива
        uint8_t FuelPlus      : 1;
        // светодиоды кнопок дизеля
        uint8_t LedSlow       : 1;
        uint8_t LedMid        : 1;
        uint8_t LedFast       : 1;
        // признак принудительного ХХ
        uint8_t SetHH         : 1;
        // резерв
        uint8_t Rsvd          : 2;
      }
      Bits;
      uint8_t Alls;
    }
    Signs;
  }
  Diesel;

  // управление трансмиссией
  union
  {
    struct
    {
      // выключение стояночного тормоза
      uint8_t ParkingBrake    : 1;
      // подсветка пульта в паркинге
      uint8_t ParkingLED      : 1;
      // резерв
      uint8_t rsvd            : 6;
    }
    Bits;
    uint8_t Alls;
  }
  Transmission;
  // управление гидравликой
  union
  {
    struct
    {
      // управление РПУ ЛС
      uint16_t RPU_LS       : 1;
      // резерв
      uint16_t rsvd         : 15;
    }
    Bits;
    uint16_t Alls;
  }
  Hydro;
  // управление электрикой
  union
  {
    struct
    {
      uint16_t rsvd;
    }
    Bits;
    uint16_t Alls;
  }
  Electro;
  // управление навесным
  union
  {
    struct
    {
      // подъем мотовила
      uint8_t ReelUp              : 1;
      // опускание мотовила
      uint8_t ReelDown            : 1;
      uint8_t rsvd                : 6;
    }
    Bits;
    uint16_t Alls;
  }
  Attach;
  // управление преобмолотом
  struct
  {
    // включение наклонки
    //tPWM NK;
    // признаки
    union
    {
      struct
      {
        // включение НК
        uint8_t NKOn              : 1;
        // отключение НК
        uint8_t NKOff             : 1;
        // подъем НК
        uint8_t NKUp              : 1;
        // опускание НК
        uint8_t NKDown            : 1;
        // резерв
        uint8_t rsvd              : 4;

      }
      Bits;
      uint8_t Alls;
    }
    Signs;
  }
  PreThreshing;
  // управление обмолотом
  struct
  {
    // включение молотилки
    tPWM MSU;
    // управление барабаном набор
    tPWM DrumUp;
    // управление барабаном сброс
    tPWM DrumDown;
    // управление вентилятором набор
    tPWM FanUp;
    // управление вентилятором сброс
    tPWM FanDown;
    // признаки
    union
    {
      struct
      {
        // включение МСУ команда
        uint8_t MSUOn         : 1;
        // барабан набор частоты команда
        uint8_t DrumPlus      : 1;
        // барабан сброс частоты команда
        uint8_t DrumMinus     : 1;
        // вентилятор набор частоты команда
        uint8_t FanPlus       : 1;
        // вентилятор сброч частоты команда
        uint8_t FanMinus      : 1;
        // резерв
        uint8_t rsvd          : 3;
      }
      Bits;
      uint8_t Alls;
    };
  }
  Threshing;
  // управление домолотом
  struct
  {
    // признаки
    union
    {
      struct
      {
        // резерв
        uint16_t rsvd;
      }
      Bits;
      uint16_t Alls;
    }
    Signs;
  }
  AddThreshing;
  // сервис
  union
  {
    struct
    {
      // включение фар капотов и очистки
      uint16_t ClearLightOn               : 1;
      // индикатор общего времени (светодиод на пульте)
      uint16_t TimeLED                    : 1;
      // резерв
      uint16_t rsvd                       : 14;
    }
    Bits;
    uint16_t Alls;
  }
  Service;
  // управление продуктом
  union
  {
    struct
    {
      // вибродно бункера
      uint16_t Vibro                      : 1;
      // выход открытия крыши бункера
      uint16_t OpenRoof                   : 1;
      // выход закрытия крыши бункера
      uint16_t CloseRoof                  : 1;
      // складывание выгрузной трубы
      uint16_t AugerClose                 : 1;
      // раскладывание выгрузной трубы
      uint16_t AugerOpen                  : 1;
      // включение горизонтального шнека бункера
      uint16_t BunkerHScrew               : 1;
      // включение выгрузки
      uint16_t UnLoadOn                   : 1;
      // отключение выгрузки
      uint16_t UnLoadOff                  : 1;
      // резерв
      uint16_t rsvd                       : 10;
    }
    Bits;
    uint16_t Alls;
  }
  Product;
  // управление отходами
  struct
  {
    // включение ИРС
    tPWM IRS;
    // признаки
    union
    {
      struct
      {
        // включение ИРС ПВМ
        uint8_t IRSOn               : 1;
        // резерв
        uint8_t rsvd                : 7;
      }
      Bits;
      uint8_t Alls;
    }
    Signs;
  }
  Waste;
}
tOutputX;

//------------------------------------------------------------------------------
#endif
//------------------------------------------------------------------------------
