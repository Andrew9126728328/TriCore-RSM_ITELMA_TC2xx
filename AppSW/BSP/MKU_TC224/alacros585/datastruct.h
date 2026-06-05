//------------------------------------------------------------------------------
// Структура диагностических данных для прикладного уровня ПО
//------------------------------------------------------------------------------
// Только диагностические данные без управления. Содержит только
// фактическое состояние, может быть критические задания.
//------------------------------------------------------------------------------
#ifndef DATASTRUCT_H
#define DATASTRUCT_H
//------------------------------------------------------------------------------
#include "alctrlsignal.h"
//------------------------------------------------------------------------------
// структура служебных данных прикладного уровня
// используется для диагностики работы
typedef struct
{
  // сервисные данные
  struct
  {
    // длительность рабочего цикла в мс
    uint8_t Duration;
    // таймер времени для отладки
    uint8_t TimeLED;
    // признак проведенной инициализации
    uint8_t Inital                  : 1;
    // резерв
    uint8_t Rsvd                    : 7;
  }
  Srv;
  // безопасность
  struct
  {
    // звуковой сигнал
    struct
    {
      // время сигнала заданное
      uint16_t DurationTask;
      // фактическое время сигнала
      uint16_t DurationFact;
    }
    Horn;
    // кресло
    struct
    {
      union
      {
        struct
        {
          // фактическое состояние кресла
          uint8_t ChairInput       : 1;
          // фактическое состояние кресла на предыдущем шаге
          uint8_t ChairInputOld    : 1;
          // наличие предупреждения по креслу
          uint8_t ChairWarning     : 1;
          // обработанное состояние кресла (выходное из функции кресла)
          uint8_t ChairOutput      : 1;
          // обработанное состояние кресла на предыдущем шаге
          uint8_t ChairOutputOld   : 1;
          // резерв
          uint8_t rsvd             : 3;
        }
        Bits;
        uint8_t Alls;
      }
      Signs;
      // таймер для датчика кресла
      uint16_t ChairTime;
    }
    Chair;
  }
  Safety;
  // управление интерфейсом
  struct
  {
    // резерв
    uint8_t Rsvd;
  }
  HMI;
  // управление дизелем
  struct
  {
    union
    {
      uint16_t Alls;
      struct
      {
        // задание на медленно в автомате
        //uint16_t TaskSlow              : 1;
        // задание на средне в автомате
        //uint16_t TaskMid               : 1;
        // задание на быстро в автомате
        //uint16_t TaskFast              : 1;
        // задание в автомате
        // 01b - холостой
        // 10b - средне
        // 11b - быстро
        uint16_t TaskAuto              : 3;
        // ошибка дизеля / высокий приоритет
        uint16_t Fault                 : 1;
        // признак запущенного дизеля
        uint16_t On                    : 1;
        // однократный признак
        uint16_t OnStrobe              : 1;
        // признак авторегулирования частоты
        uint16_t Auto                  : 1;
        // признак форсирования частоты
        uint16_t Force                 : 1;
        // признак блокировки частоты
        uint16_t BlockFreq             : 1;
        // ошибка управления дизелем (одновременные команды)
        uint16_t CmdError              : 1;
        // резерв
        uint16_t Rsvd                  : 6;
      }
      Bits;
    }
    Signs;
    // таймер нажатия кнопки сброса/набора частоты
    int16_t PlusFreqTime;
    int16_t MinusFreqTime;
    // форсируемое значение частоты
    uint16_t ForceFreq;

  }
  Diesel;
  // управление трансмиссией
  struct
  {
    // скорость движения (км/час * 10)
    uint16_t VelocityKMH10;
  }
  Transmission;
  // управление гидравликой
  struct
  {
    // резерв
    uint8_t Rsvd;
  }
  Hydro;
  // управление электрикой
  struct
  {
    // резерв
    uint8_t Rsvd;
  }
  Electro;
  // управление навесным
  struct
  {
    // резерв
    uint8_t Rsvd;
  }
  Attach;
  // управление преобмолотом
  struct
  {
    // статистика для отладки
    uint8_t Stat;
    // резерв
    uint8_t Rsvd;
  }
  PreThreshing;
  // управление обмолотом
  struct
  {
    // заданная частота барабана внутренняя
    uint16_t DrumFreqTaskInter;
    // текущий шаг выполнения включения МСУ
    uint8_t MSUStep;
    // время после включения ИРС
    uint16_t AfterIRSOn;
    // время после включения МСУ
    uint16_t AfterMSUOn;
    // коэф регулятора барабана
    uint16_t KoefMSU;
    // скважность набора
    uint8_t  DutyUp;
    // скважность сброса
    uint8_t  DutyDown;
    union
    {
      uint16_t Alls;
      struct
      {
        // положение грибка МСУ на прошлой итерации
        uint8_t StsHmiMSU           : 1;
        // команда на включение МСУ
        uint8_t CmdOnMSU            : 1;
        // команда на отключение МСУ аварийное
        uint8_t CmdOffMSU           : 1;
        // статус признак включенного МСУ
        uint8_t StsOnMSU            : 1;
        // статус признак включенного ИРС
        uint8_t StsOnIRS            : 1;
        // ошибка включения МСУ
        uint8_t ErrMSU              : 1;
        // блокировка авторежима регулятора МСУ
        uint8_t MSURegBlock         : 1;
        // резерв
        uint8_t rsvd                : 1;
      }
      Bits;
    }
    Signs;
  }
  Threshing;
  // управление домолотом
  struct
  {
    // резерв
    uint8_t Rsvd;
  }
  AddThreshing;
  // управление продуктом
  struct
  {
    // калибровочное значение напряжения открытия крыши
    float BunkerOpenU;
    // калибровочное значение напряжения закрытия крыши
    float BunkerCloseU;
    // счетчик время дооткрытия/дозакрытия
    int16_t BunkerTimeAux;
    // счетчик время максимального открытия/закрытия крыши
    int16_t BunkerTimeMax;
    // счетчик время фиксации клавиши открытия выгрузной трубы первой ступени
    int16_t AugerOpen1KeyTime;
    // счетчик время фиксации клавиши открытия выгрузной трубы второй ступени
    int16_t AugerOpen2KeyTime;
    // счетчик время фиксации клавиши закрытия выгрузной трубы
    int16_t AugerCloseKeyTime;
    // счетчик времени открытия выгрузной трубы
    int16_t AugerOpenTime;
    // счетчик времени закрытия выгрузной трубы
    int16_t AugerCloseTime;
    // счетчик времени на ошибку транспортного положения выгрузной трубы
    int16_t AugerRoadTime;
    // время включения выгрузки
    int16_t UnLoadOnTime;
    // время отключения выгрузки в автомате
    int16_t UnLoadOffAutoTime;
    // время отключения выгрузки
    int16_t UnLoadOffTime;
    // время срабатывания для датчика кресла
    int16_t ChairTime;
    // длительность сигнала на дисплей
    int16_t UnLoadBeepTime;
    // режим выгрузки текущий
    uint16_t UnLoadState;
    union
    {
      struct
      {
        // разрешение на работу выгрузной трубы
        uint16_t AugerAllow         : 1;
        // требование сброса управления выгрузной
        uint16_t AugerStop          : 1;
        // режим раскладывания
        uint16_t AugerOpen          : 1;
        // режим складывания
        uint16_t AugerClose         : 1;
        // режим автоматического раскладывания выгрузной
        uint16_t AugerOpenAuto      : 1;
        // режим автоматического складывания выгрузной
        uint16_t AugerCloseAuto     : 1;
        // команда на выгрузку
        uint16_t UnLoadCmd          : 1;
        // режим выгрузки автоматической задан на включение
        uint16_t UnLoadAutoTaskOn   : 1;
        // режим выгрузки автоматической задан на выключение
        uint16_t UnLoadAutoTaskOff  : 1;
        // работает выгрузка в автоматическом режиме
        uint16_t UnLoadAuto         : 1;
        // работает выгрузка в ручном режиме
        uint16_t UnLoadMan          : 1;
        // одиночный сигнал для трубы в автомате
        uint16_t AugerBeep          : 1;
        // резерв
        uint16_t rsvd               : 3;
      }
      Bits;
      uint16_t Alls;
    }
    Signs;
  }
  Product;
  // управление отходами
  struct
  {
    // резерв
    uint8_t Rsvd;;
  }
  Waste;
}
tDataX;

//------------------------------------------------------------------------------
// структура ошибок
typedef struct
{
  // сервисные
  //struct
  //{
  //}
  //Srv;
  // интерфейс
  //struct
  //{
  //}
  //HMI;
  // управление дизелем
  struct
  {
    // ошибка дизеля / высокий приоритет
    uint8_t Fault                  : 1;
    // ошибка дизеля / низкий приоритет
    uint8_t Warn                   : 1;
    // ошибка управления дизелем (одновременные команды)
    uint8_t CmdError               : 1;
    // !!! промежуточная частота
    // !!! ошибка дизеля
    // резерв
    uint8_t   Rsvd                 : 5;
  }
  Diesel;
  // трансмиссия
  //struct
  //{
  //}
  //Transmission;
  // гидравлика
  //struct
  //{
  //}
  //Hydro;
  // электрика
  //struct
  //{
  //  // резерв
  //  uint8_t Rsvd;
  //}
  //Electro;
  // навесное
  //struct
  //{
  //  // резерв
  //  uint8_t Rsvd;
  //}
  //Attach;
  // преобмолот
  //struct
  //{
  //  // резерв
  //  uint8_t Rsvd;
  //}
  //PreThreshing;
  union
  {
    struct
    {
      // InRoad
      uint16_t InRoad             : 1;
      // режим или обороты более 1050
      uint16_t Mode               : 1;
      // NK On false
      uint16_t NKOnFalse          : 1;
      // NK not off
      uint16_t NKNotOff           : 1;
      // InChair
      uint16_t InChair            : 1;
      // Is road
      uint16_t IsRoad             : 1;
      // резерв
      uint16_t rsvd               : 2;

    }
    Bits;
    uint16_t Alls;
  }
  Prethreshing;
  // обмолот
  union
  {
    struct
    {
      // DieselOff
      uint8_t DieselOff           : 1;
      // Roll And IRS
      uint8_t RollAndIRS          : 1;
      // NK not OFF
      uint8_t NKNotOff            : 1;
      // NotRollAndIRS
      uint8_t NotRollAndIRS       : 1;
      // Error in regulator
      uint8_t ErrorInRegulator    : 1;
      // Is road
      uint8_t IsRoad              : 1;
      // резерв
      uint8_t rsvd                : 2;
    }
    Bits;
    uint8_t Alls;
  }
  Threshing;
  // домолот
  //struct
  //{
  //  // резерв
  //  uint8_t Rsvd;
  //}
  //AddThreshing;

  // управление продуктом
  struct
  {
    // выгрузка неисправности
    union
    {
      struct
      {
        // резерв
        uint8_t rsvd;
      }
      Bits;
      uint8_t Alls;
    }
    UnLoadTech;
    // выгрузка ошибки управления
    union
    {
      struct
      {
        // стоит режим дорога
        uint8_t Road                     : 1;
        // нет датчика кресла при выгрузке
        uint8_t NotChair                 : 1;
        // транспортное положения выгрузной
        uint8_t AugerRoad                : 1;
        // одновременные команды
        uint8_t StartStop                : 1;
        // предупреждение по возвращению в кресло
        uint8_t ChairWarning             : 1;
        // резерв
        uint8_t rsvd                     : 3;
      }
      Bits;
      uint8_t Alls;
    }
    UnLoadCtrl;

    union
    {
      struct
      {
        // попытка закрытия крыши при полном бункере
        uint16_t CloseRoofWithFullBunker          : 1;
        // ошибка открытия бункера по максимальному времени
        uint16_t OpenRoofWithMaxTime              : 1;
        // ошибка закрытия бункера по максимальному времени
        uint16_t CloseRoofWithMaxTime             : 1;
        // одновременные команды на закрытие и открытие бункера
        uint16_t OpenCloseRoofTogether            : 1;
        // при раскладывании выгрузной трубы сохраняется транспортное положение
        uint16_t AugerRoad                        : 1;
        // резерв
        uint16_t rsvd                             : 11;
      }
      Bits;
      uint16_t Alls;
    }
    Temp;
  }
  Product;
  // Отходы
  //struct
  //{
  //  // резерв
  //  uint8_t Rsvd;;
  //}
  //Waste;
}
tErrorX;

//------------------------------------------------------------------------------
//#else
//------------------------------------------------------------------------------
//extern tDataX* DataX;
//------------------------------------------------------------------------------
#endif
