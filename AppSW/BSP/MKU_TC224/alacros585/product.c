//------------------------------------------------------------------------------
#include "product.h"
//------------------------------------------------------------------------------
// работа звукового извещателя на дисплее
// текущее время работы сигнала
int16_t BeepTime;
// текущая длительность сигнала
int16_t BeepTimeDuration;
// период включения сигнала
int16_t BeepTimePeriod;
// заполнение периода сигнала в %
int16_t BeepTimeDuty;
// признак выполнения
int8_t  BeepOn;
//------------------------------------------------------------------------------
// калибровка крыши бункера
void BunkerRoofClbr(uint16_t Duration)
{
  UNUSED(Duration);
  // получаем калибровочные значения с дисплея
  if (InputX->HMI.Display.BunkerOpenClbr > 0)
    DataX->Product.BunkerOpenU = InputX->HMI.Display.BunkerOpenClbr;
  else
    DataX->Product.BunkerOpenU  = ROOFOPENU;
  if (InputX->HMI.Display.BunkerCloseClbr > 0)
    DataX->Product.BunkerCloseU = InputX->HMI.Display.BunkerCloseClbr;
  else
    DataX->Product.BunkerCloseU  = ROOFCLOSEU;
}

//------------------------------------------------------------------------------
// крыша бункера
void BunkerRoof(uint16_t Duration)
{
  // старые команды на открытие/закрытие
  static int HMIPanelBitsRoofClose;
  static int HMIPanelBitsRoofOpen;
  // команда на открытие/закрытие
  int ChangeOpen  = 0;
  int ChangeClose = 0;
  // определение команд
  // открытие
  if ((0 == HMIPanelBitsRoofOpen) && (1 == InputX->HMI.Panel.Bits.RoofOpen))
    ChangeOpen = 1;
  HMIPanelBitsRoofOpen = InputX->HMI.Panel.Bits.RoofOpen;
  // закрытие
  if ((0 == HMIPanelBitsRoofClose) && (1 == InputX->HMI.Panel.Bits.RoofClose))
    ChangeClose = 1;
  HMIPanelBitsRoofClose = InputX->HMI.Panel.Bits.RoofClose;
  // алгоритм
  // нажатие на клавишу делает непрерывное открытие/закрытие
  // главное: не должно быть текущего процесса открытия/закрытия,
  // если он есть, то отмена нажатия на клавишу
  // открываем не более 60 секунд, но по факту смотрим по калибровке

  // данный ход выполняется только если не выполняется калибровка
  if (1 == InputX->HMI.Display.Signs.Bits.ClbrBunker)
    return;

  // проверка одновременности команд
  if ((1 == ChangeClose) &&
      (1 == ChangeOpen))
  {
    //==========одновременность команд==========
    // признак ошибки по одновременному нажатию
    ErrorX->Product.Temp.Bits.OpenCloseRoofTogether = 1;
    // снимаем все команды сразу при одновременном нажатии
    OutputX->Product.Bits.CloseRoof            = 0;
    OutputX->Product.Bits.OpenRoof             = 0;
  }
  else
  {
    // убираем ошибку одновременной команды
    ErrorX->Product.Temp.Bits.OpenCloseRoofTogether = 0;
    // при нажатии на кнопку и отсутствии текущей команды на открытие
    if ((1 == ChangeClose)                      &&
        (0 == OutputX->Product.Bits.CloseRoof)  &&
        (0 == OutputX->Product.Bits.OpenRoof)   &&
        (0 == InputX->HMI.Body.Bits.IsRoad)     &&
        (0 == InputX->HMI.Joystick.Bits.Stop1)  &&
        (0 == InputX->HMI.Joystick.Bits.Stop2))
    {
      //==========команда закрытие крыши==========
      // только если бункер не заполнен
      // и есть комплектация по датчикам для заполненности бункера !!!
      if ( (1 == InputX->Product.Signs.Bits.Bunker100)        ||
          ((1 == InputX->HMI.Complect.BunkerEmpty)           &&
           (0 == InputX->Product.Signs.Bits.Bunker0)))
      {
        // бункер полный, закрыть нельзя
        ErrorX->Product.Temp.Bits.CloseRoofWithFullBunker = 1;
        // команду на закрытие отменяем
        OutputX->Product.Bits.CloseRoof = 0;
      }
      else
      {
        // закрываем, только если крыша еще не закрыта
        // если есть комплектация по датчику положения крыши
        if (1 == InputX->HMI.Complect.RoofPosition)
        {
          if (InputX->Product.Roof >= DataX->Product.BunkerCloseU + ROOFDELTA)
            OutputX->Product.Bits.CloseRoof = 1;
        }
        else
        {
          // закрываем принудительно
          OutputX->Product.Bits.CloseRoof = 1;
        }
        OutputX->Product.Bits.OpenRoof  = 0;
        // сбрасываем время общее на закрытие
        DataX->Product.BunkerTimeMax  = 0;
      }
    }
    else if ((1 == ChangeOpen)                       &&
             (0 == OutputX->Product.Bits.CloseRoof)  &&
             (0 == OutputX->Product.Bits.OpenRoof)   &&
             (0 == InputX->HMI.Body.Bits.IsRoad)     &&
             (0 == InputX->HMI.Joystick.Bits.Stop1)  &&
             (0 == InputX->HMI.Joystick.Bits.Stop2))
    {
      //==========команда открытие крыши==========
      // команды на открытие крыши
      OutputX->Product.Bits.CloseRoof    = 0;
      // открываем, только если крыша еще не открыта полностью
      if (InputX->Product.Roof <= DataX->Product.BunkerOpenU - ROOFDELTA)
        OutputX->Product.Bits.OpenRoof     = 1;
      // сбрасываем время общее на открытие
      DataX->Product.BunkerTimeMax  = 0;
    }
    else if ((0 != InputX->HMI.Body.Bits.IsRoad)     ||
             (0 != InputX->HMI.Joystick.Bits.Stop1)  ||
             (0 != InputX->HMI.Joystick.Bits.Stop2))
    {
      // если есть режим движения по шоссе или кнопка стоп
      // снимаем задание сразу
      OutputX->Product.Bits.CloseRoof    = 0;
      OutputX->Product.Bits.OpenRoof     = 0;
    }
    else if (((1 == OutputX->Product.Bits.CloseRoof)   &&
              (1 == ChangeOpen))                       ||
             ((1 == OutputX->Product.Bits.OpenRoof)    &&
              (1 == ChangeClose)))
    {
      // если есть несоответствие текущей команды текущей операции
      // снимаем задание сразу
      OutputX->Product.Bits.CloseRoof    = 0;
      OutputX->Product.Bits.OpenRoof     = 0;
    }
  }
  // определяем состояние на открытие или закрытие крыши
  //==========фактическое открытие крыши==========
  if (1 == OutputX->Product.Bits.OpenRoof)
  {
    // работа с установленным датчиком положения крыши
    if (InputX->HMI.Complect.RoofPosition != NOTCOMPLECT)
    {
      // команда на открытие крыши, смотрим есть ли открытие
      if (InputX->Product.Roof >= DataX->Product.BunkerOpenU - ROOFDELTA)
      {
        // считаем время для полного открытия
        DataX->Product.BunkerTimeAux++;
      }
      else
      {
        DataX->Product.BunkerTimeAux = 0;
      }
    }
    // считаем общее время с начала открытия
    DataX->Product.BunkerTimeMax++;
    // если время вышло, бункер открыт, задание с него снимаем
    if (DataX->Product.BunkerTimeAux > ROOFTIMEAUX)
    {
      // снимаем задание
      OutputX->Product.Bits.OpenRoof = 0;
    }
    // если общее время вышло, то ошибка
    if (DataX->Product.BunkerTimeMax > ROOFTIMEMAX)
    {
      // формируем ошибку и снимаем задание
      if (InputX->HMI.Complect.RoofPosition != NOTCOMPLECT)
        ErrorX->Product.Temp.Bits.OpenRoofWithMaxTime  = 1;
       OutputX->Product.Bits.OpenRoof            = 0;
    }
  }
  //==========фактическое закрытие крыши==========
  if (1 == OutputX->Product.Bits.CloseRoof)
  {
    // работа с установленным датчиком положения крыши
    if (InputX->HMI.Complect.RoofPosition != NOTCOMPLECT)
    {
      // команда на закрытие крыши, смотрим есть ли закрытие
      if (InputX->Product.Roof <= DataX->Product.BunkerCloseU + ROOFDELTA)
      {
        // считаем время для полного заткрытия
        DataX->Product.BunkerTimeAux++;
      }
      else
      {
        DataX->Product.BunkerTimeAux = 0;
      }
    }
    // считаем общее время с начала заткрытия
    DataX->Product.BunkerTimeMax++;
    // если время вышло, бункер заткрыт, задание с него снимаем
    if (DataX->Product.BunkerTimeAux > ROOFTIMEAUX)
    {
      // снимаем задание
      OutputX->Product.Bits.CloseRoof = 0;
    }
    // если общее время вышло, то снимаем задание
    if (DataX->Product.BunkerTimeMax > ROOFTIMEMAX)
    {
      OutputX->Product.Bits.CloseRoof            = 0;
    }
  }
}

//------------------------------------------------------------------------------
// вибродно
void VibroFloor(uint16_t Duration)
{
  UNUSED(Duration);
  // наличие команды вибродна
  // и если нет движения по шоссе
  if ((1 == InputX->HMI.Panel.Bits.Vibro) &&
      (0 == InputX->HMI.Body.Bits.IsRoad))
  {
    // включение вибродна бункера
    OutputX->Product.Bits.Vibro = 1;
    // включение РПУ
    RPU_LS_ON();
  }
  else
  {
    // отключение вибро дна бункера
    OutputX->Product.Bits.Vibro = 0;
  }
}

//------------------------------------------------------------------------------
// управление выгрузкой
void UnLoading(uint16_t Duration)
{
  // общее разрешение на работу (тру)
  uint8_t Enabled = 0;
  // текущая команда на нажатие
  static uint8_t  CmdPress;
  static uint8_t  CmdOld;
  // текущая команда на отжатие
  //static uint8_t  CmdUnPress;
  // предыдущая команда
  // длительность нажатия клавиши
  //static uint16_t TimePress;
  // передаваемая длительность нажатия
  static int16_t TimePressLocal;

  // команда на прошлом шаге
  CmdOld = CmdPress;
  // формирование команды
  // только если кнопку отпускали
  if (1 == InputX->HMI.Joystick.Bits.UnLoad)
  {
    TimePressLocal--;
    CmdPress   = 1;
    if (TimePressLocal < 0)
    {
      // таймер отсчитал предельное значение
      TimePressLocal = 0;
      // команда задаваться не будет
      CmdPress   = 0;
    }
  }
  else
  {
    TimePressLocal = UNLOADMANPRESS;
    CmdPress = 0;
  }

  // обрабатываем стоп
  uint8_t Stop =  ((1 == InputX->HMI.Joystick.Bits.Stop1) ||
    (1 == InputX->HMI.Joystick.Bits.Stop2));

  // обрабатываем датчик транспортного положения выгрузного
  uint8_t AugerInRoad = (NOTCOMPLECT != InputX->HMI.Complect.AugerRoad)
    ? InputX->Product.Signs.Bits.AugerRoad : 0;

  // датчик кресла берем из специальной функции

  // разрешение на работу
  if ((0 == InputX->HMI.Body.Bits.IsRoad)                 &&
      (1 == DataX->Safety.Chair.Signs.Bits.ChairOutput)   &&
      (0 == AugerInRoad)                                  &&
      (0 == Stop))
  {
    Enabled = 1;
    // формируем возможные ошибки
  }
  else
  {
    Enabled = 0;
    // формируем возможные ошибки
  }
  // формируем ошибки только если у нас не начальное состояние
  if ((ulsIdle != DataX->Product.UnLoadState) || (1 == CmdPress))
  {
    ErrorX->Product.UnLoadCtrl.Bits.Road         = InputX->HMI.Body.Bits.IsRoad;
    ErrorX->Product.UnLoadCtrl.Bits.NotChair
      = !DataX->Safety.Chair.Signs.Bits.ChairOutput;
    ErrorX->Product.UnLoadCtrl.Bits.AugerRoad    = AugerInRoad;
    ErrorX->Product.UnLoadCtrl.Bits.StartStop    = Stop && CmdPress;
    ErrorX->Product.UnLoadCtrl.Bits.ChairWarning =
      DataX->Safety.Chair.Signs.Bits.ChairWarning;
  }

  // работаем в текущем режиме
  switch (DataX->Product.UnLoadState)
  {
    // состояние покоя / нет работы
    case ulsIdle:
    {
      if (1 == InputX->HMI.Display.Signs.Bits.UnLoadAuto)
      {
        // автомат
        if ((1 == CmdPress)   &&  (0 == CmdOld) &&
            (1 == Enabled))
        {
          DataX->Product.UnLoadState = ulsTaskOnAuto;
        }
      }
      else
      {
        // ручной
        if ((1 == CmdPress)   &&
            (1 == Enabled)    &&
            (TimePressLocal <= 0))
        {
          // звуковой индикатор
          BeepSet(UNLOADBEEPTIME, UNLOADBEEPTIME, MAXPROCENT);
          // переход на следующий уровень
          DataX->Product.UnLoadState = ulsOnMan;
          // сбрасываем команду
          CmdPress = 0;
        }
      }
      // сбрасываем счетчики
      DataX->Product.UnLoadOnTime = 0;
      // сбрасываем все команды управления
      OutputX->Product.Bits.UnLoadOn          = 0;
      OutputX->Product.Bits.UnLoadOff         = 0;
      OutputX->Product.Bits.BunkerHScrew      = 0;
    }
    break;

    // задание на вклчение автомат
    case ulsTaskOnAuto:
    {
      // включаем
      // если есть разрешение
      if (1 == Enabled)
      {
        // снимаем сигналы на выключение
        OutputX->Product.Bits.UnLoadOff         = 0;
        OutputX->Product.Bits.BunkerHScrew      = 0;
        DataX->Product.UnLoadState              = ulsOnAuto1;
      }
      else
      {
        // переходим на ожидание обратно
        DataX->Product.UnLoadState = ulsIdle;
      }
    }
    break;

    // выполение включения автомат первая часть
    case ulsOnAuto1:
    {
      // если есть разрешение и нет смены команды
      if ((1 == Enabled) && (!((1 == CmdPress) && (0 == CmdOld))))
      {
        // включаем первую часть в автомате
        if (DataX->Product.UnLoadOnTime <= UNLOADONTIME)
        {
          OutputX->Product.Bits.UnLoadOn  = 1;
          OutputX->Product.Bits.UnLoadOff = 0;
          RPU_LS_ON();
        }
        else
        {
          // снимаем команду
          OutputX->Product.Bits.UnLoadOn = 0;
          // включаем шнек затем
          if (DataX->Product.UnLoadOnTime >= UNLOADONTIME + UNLOADONHSCREWTIME)
          {
            // переходим на следующий уровень
            DataX->Product.UnLoadState = ulsOnAuto2;
          }
        }
        // время считаем
        DataX->Product.UnLoadOnTime++;
      }
      else
      {
        // переходим на отключение
        DataX->Product.UnLoadState = ulsOffAuto1;
      }
    }
    break;

    // выполнение включения автомат вторая часть
    case ulsOnAuto2:
    {
      // если есть разрешение и нет смены команды
      if ((1 == Enabled) && (!((1 == CmdPress) && (0 == CmdOld))))
      {
        OutputX->Product.Bits.BunkerHScrew    = 1;
        // ставим признак что у нас уже включилось
        DataX->Product.UnLoadState = ulsWorkAuto;
      }
      else
      {
        // переходим на отключение
        DataX->Product.UnLoadState = ulsOffAuto1;
      }
    }
    break;

    // выполнение включения ручной первая часть
    case ulsOnMan:
    {
      if (1 == Enabled)
      {
        // включение выгрузки и РПУ ЛС
        if (DataX->Product.UnLoadOnTime < UNLOADONTIME)
        {
          OutputX->Product.Bits.UnLoadOn = 1;
          RPU_LS_ON();
        }
        else
        {
          if (DataX->Product.UnLoadOnTime > UNLOADONTIME)
            DataX->Product.UnLoadOnTime = UNLOADONTIME;
          OutputX->Product.Bits.UnLoadOn = 0;
          // переходим на следующий шаг
          DataX->Product.UnLoadState = ulsWorkMan;
        }
        DataX->Product.UnLoadOnTime++;
      }
      else
      {
        // отменяем работу и отключаем все
        DataX->Product.UnLoadState = ulsOffMan1;
      }
    }
    break;

    // работа выгрузки в автомате
    case ulsWorkAuto:
    {
      if (((1 == CmdPress) && (0 == CmdOld)) || (0 == Enabled))
      {
        // в отключение автомата второго уровня
        DataX->Product.UnLoadState = ulsTaskOffAuto;
      }
      // время отключения второго уровня
      DataX->Product.UnLoadOffAutoTime    = 0;
      // время отключения первого уровня
      DataX->Product.UnLoadOffTime        = 0;
    }
    break;

    // работа выгрузки в ручном
    case ulsWorkMan:
    {
      if (1 == Enabled)
      {
        // режим ожидания запуска горизонтального шнека
        // обработка нажатий при выключенной выгрузке
        if ((0 == CmdPress) && (1 == CmdOld) && (TimePressLocal > 0))
        {
          // переключаем горизонтальный шнек
          // как только отпустили клавишу
          OutputX->Product.Bits.BunkerHScrew = !OutputX->Product.Bits.BunkerHScrew;
        }
        else if ((1 == CmdPress) && (TimePressLocal <= 0))
        {
          // отменяем включение шнека и переходим на предыдущий уровень
          OutputX->Product.Bits.BunkerHScrew    = 0;
          // отправляем в останов выгрузки
          DataX->Product.UnLoadState            = ulsTaskOffMan;
        }
      }
      else
      {
          // отменяем включение шнека и переходим на предыдущий уровень
          OutputX->Product.Bits.BunkerHScrew    = 0;
          // отправляем в останов выгрузки
          DataX->Product.UnLoadState            = ulsTaskOffMan;
          // сбрасываем время
          DataX->Product.UnLoadOffTime          = 0;
      }

    }
    break;

    // задание на выключение в автомате
    case ulsTaskOffAuto:
    {
      // отключаем горизонтальный шнек
      if (1 == OutputX->Product.Bits.BunkerHScrew)
        // на первый этап отключения
        DataX->Product.UnLoadState = ulsOffAuto1;
      else
        // сразу на второй этап отключения
        DataX->Product.UnLoadState = ulsOffAuto2;
      // отключаем шнек горизонтальный
      OutputX->Product.Bits.BunkerHScrew = 0;
    }
    break;

    // задание на выключение в ручном
    case ulsTaskOffMan:
    {
      //
      // останов в двойной индикацией на телевизоре
      // Значения в константы забить !!!
      BeepSet(150, 100, 50);
      DataX->Product.UnLoadState = ulsOffMan2;

    }
    break;

    // выполнение выключения автомат первая часть
    case ulsOffAuto1:
    {
      // ждем время после отключения шнека горизонтального
      if (DataX->Product.UnLoadOffTime < UNLOADOFFAUTOTIME)
      {
        ;
      }
      else
      {
        OutputX->Product.Bits.UnLoadOff = 0;
        DataX->Product.UnLoadOffTime = 0;
        // переходим на второй режим
        DataX->Product.UnLoadState = ulsOffAuto2;
      }
      DataX->Product.UnLoadOffTime++;
    }
    break;

    // выполение выключения автомат вторая часть
    case ulsOffAuto2:
    case ulsOffMan2:
    {
      // отключаем выгрузку
      if (DataX->Product.UnLoadOffTime < UNLOADOFFTIME)
      {
        OutputX->Product.Bits.UnLoadOn  = 0;
        OutputX->Product.Bits.UnLoadOff = 1;
        RPU_LS_ON();
      }
      else
      {
        OutputX->Product.Bits.UnLoadOn  = 0;
        OutputX->Product.Bits.UnLoadOff = 0;
        // переходим на холостой
        DataX->Product.UnLoadState = ulsIdle;
      }
      DataX->Product.UnLoadOffTime++;
    }
    break;

    // выполнение выключения ручной первая часть
    case ulsOffMan1:
    {
      // прекращаем горизонтальный шнек и включение выгрузки и переходим на
      // следующий уровень
      OutputX->Product.Bits.BunkerHScrew = 0;
      OutputX->Product.Bits.UnLoadOn     = 0;
      OutputX->Product.Bits.UnLoadOff    = 0;
      DataX->Product.UnLoadOffTime       = 0;
      DataX->Product.UnLoadState         = ulsOffMan2;
    }
    break;

    default:
    {
      ;
    }
  }
}

//------------------------------------------------------------------------------
// задание срабатывания для извещателя дисплея
// общее время работы, период, заполнение в процентах
void BeepSet(int16_t aBeepTimeDuration, int16_t aBeepTimePeriod, int16_t
  aBeepTimeDuty)
{
  // переопределяем только если длительность более оставшейся
  if (aBeepTimeDuration > (BeepTimeDuration - BeepTime))
  {
    BeepTimeDuration = aBeepTimeDuration;
    BeepTimePeriod   = aBeepTimePeriod;
    BeepTimeDuty     = aBeepTimeDuty;
    BeepOn           = 1;
  }
  // меньший по длительности сигнал просто игнорируется
}

//------------------------------------------------------------------------------
// общая работа извещателя дисплея
void BeepProduct(void)
{
  if (1 == BeepOn)
  {
    if (BeepTimePeriod > 0)
    {
      // смотрим позицию текущую по времени
      if ((BeepTime % BeepTimePeriod < BeepTimeDuty * BeepTimePeriod /
           MAXPROCENT) &&
         (BeepTime <= BeepTimeDuration))
      {
        // включаем
        OutputX->HMI.Signs.Bits.Beep = 1;
      }
      else
      {
        // отключаем
        OutputX->HMI.Signs.Bits.Beep = 0;
        if (BeepTime > BeepTimeDuration)
        {
          BeepTimeDuration = -1;
        }
      }
    }
    if ((BeepTimeDuration < 0))
    {
      BeepTime =  0;
    }
    BeepTime++;
  }
  else
  {
    BeepTime = 0;
  }
}

//------------------------------------------------------------------------------
// общая функция управления выгрузной трубой
void Auger(uint16_t Duration)
{
  AugerOpen(Duration);
  AugerClose(Duration);
  AugerCtrl(Duration);
}

//------------------------------------------------------------------------------
// управление раскладыванием выгрузной трубы
void AugerOpen(uint16_t Duration)
{
  // здесь и ниже куча условий, чтобы обеспечить все возможные
  // варианты нажатий клавиш и их совместного нажатия и отмены
  // действия клавиш при нажатии других клавиш

  // если есть команда на раскладывание выгрузной трубы
  // первого или второго положения
  // или стоит авторежим раскладывания
  // и при этом нет ошибки по транспортному положению
  // и нет задания на закрытие
  // а также есть разрешение на управление или
  // сейчас стоит в положении открытия
  // нет требования сбросить управление
  if (((1 == InputX->HMI.Joystick.Bits.AugerOpen1)      ||
       (1 == InputX->HMI.Joystick.Bits.AugerOpen2)      ||
       (1 == DataX->Product.Signs.Bits.AugerOpenAuto))  &&
       (0 == DataX->Product.Signs.Bits.AugerStop))
  {
    // если был процесс складывания, требуем сбросить управление
    if ((1 == DataX->Product.Signs.Bits.AugerClose) ||
        (1 == DataX->Product.Signs.Bits.AugerCloseAuto))
    {
      DataX->Product.Signs.Bits.AugerStop = 1;
    }
    // первая ступень
    // контролируем время реакции на первую ступень
    if ((1 == InputX->HMI.Joystick.Bits.AugerOpen1)  &&
        (0 == InputX->HMI.Joystick.Bits.AugerOpen2)  &&
        (0 == InputX->HMI.Body.Bits.IsRoad))
    {
      // раскладывание выгрузной трубы
      if (DataX->Product.AugerOpen1KeyTime > AUGEROPEN1TIME)
      {
        // складывание выгрузной трубы сбрасываем
        DataX->Product.Signs.Bits.AugerClose = 0;
        // даем команду на раскладывание выгрузной трубы
        DataX->Product.Signs.Bits.AugerOpen  = 1;
      }
      else
        DataX->Product.AugerOpen1KeyTime++;
    }
    else
    {
      DataX->Product.AugerOpen1KeyTime = 0;
    }
    // вторая ступень - нажата клавиша или режим автораскладывания
    // если клавиша отключилась, например
    if ((1 == InputX->HMI.Joystick.Bits.AugerOpen2) ||
        (1 == DataX->Product.Signs.Bits.AugerOpenAuto))
    {
      // по частоте дизеля
      //if (0 == DataX->Diesel.Signs.Bits.On)
      //{
      //  // тестовый режим
      //  // даем команду на раскладывание выгрузного
      //  DataX->Product.Signs.Bits.AugerOpen = 1;
      //}
      //else
      {
        // основной режим работы
        // отменяем команду на складывание выгрузного
        DataX->Product.Signs.Bits.AugerClose          = 0;
        // отменяем авторежим на складывание выгрузного
        DataX->Product.Signs.Bits.AugerCloseAuto  = 0;
        // считаем время нажатия кнопки
        if (DataX->Product.AugerOpen2KeyTime > AUGEROPEN2TIME)
        {
          if (0 == DataX->Product.Signs.Bits.AugerBeep)
          {
            BeepSet(AUGEROPENBEEPDURATION, AUGEROPENBEEPDURATION, MAXPROCENT);
            DataX->Product.Signs.Bits.AugerBeep = 1;
          }
          // включаем на нужное время движение шнека
          // переводим мс в количество циклов
          if (DataX->Product.AugerOpenTime <=
            InputX->HMI.Display.AugerOpenTime / Duration)
          {
            // раскладываем выгрузную трубу
            DataX->Product.Signs.Bits.AugerOpen = 1;
            // даем сигнал на дисплей (звуковой сигнализатор на 1 секунду)
            //if (DataX->Product.AugerOpenTime <= AUGEROPENBEEPDURATION)
            //  OutputX->HMI.Bits.Beep = 1;
            //else
            //  OutputX->HMI.Bits.Beep = 0;
            // включаем авторежим раскладывания
            DataX->Product.Signs.Bits.AugerOpenAuto = 1;
          }
          else
          {
            // снимаем управление
            DataX->Product.Signs.Bits.AugerOpen     = 0;
            // снимаем авторежим
            DataX->Product.Signs.Bits.AugerOpenAuto = 0;
          }
          // контроль времени раскладывания
          DataX->Product.AugerOpenTime++;
          if (DataX->Product.AugerOpenTime >
              InputX->HMI.Display.AugerOpenTime)
          {
            // переводим время из мс в количество циклов
            // !!! в будущем можно вынести отдельно
            DataX->Product.AugerOpenTime =
              InputX->HMI.Display.AugerOpenTime / Duration;
          }
        }
        else
        {
          DataX->Product.AugerOpen2KeyTime++;
          // сбрсываем время открытия шнека
          // время удержания клавиши не учитываем, так как открытия еще нет
          DataX->Product.AugerOpenTime            = 0;
          // авторежим отключаем
          DataX->Product.Signs.Bits.AugerOpenAuto = 0;
        }
      }
    }
    else
    {
      // для повторного включения звукового сигнала
      DataX->Product.Signs.Bits.AugerBeep = 0;
    }

    // транспортное положение выгрузной трубы
    if ((1 == OutputX->Product.Bits.AugerOpen) &&
        (1 == InputX->Product.Signs.Bits.AugerRoad))
    {
      // если при наличии команды на раскладывание есть транспортное положение
      // более установленного времени, то это ошибка
      if (DataX->Product.AugerRoadTime >= AUGERROADTIME)
      {
        // временно убрал - нет сигналов с мку
        // ошибка
        //ErrorX->Product.Bits.AugerRoad = 1;
        //// управление снимаем
        //DataX->Product.Signs.Bits.AugerOpen     = 0;
        //// режим автораскладывания снимаем
        //DataX->Product.Signs.Bits.AugerOpenAuto = 0;
      }
      else
      {
        // считаем время
        DataX->Product.AugerRoadTime++;
        if (DataX->Product.AugerRoadTime > AUGERROADTIME)
          DataX->Product.AugerRoadTime = AUGERROADTIME;
      }
    }
    else
    {
      // сбрасываем ошибку только при отсутствии задания
    }
  }
  else
  {
    // если клавиши не нажаты, снимаем открытие выгрузной трубы
    DataX->Product.Signs.Bits.AugerOpen       = 0;
    DataX->Product.Signs.Bits.AugerOpenAuto   = 0;
    // если нет команды на раскладывание, ошибку снимаем
    // по транспортному положению выгрузной трубы
    ErrorX->Product.Temp.Bits.AugerRoad            = 0;
    // сбрасываем время определения ошибки
    DataX->Product.AugerRoadTime              = 0;
    // сбрасываем время учета нажатия
    DataX->Product.AugerOpen1KeyTime          = 0;
    DataX->Product.AugerOpen2KeyTime          = 0;
    // сбрасываем сигнал бипа
    OutputX->HMI.Signs.Bits.Beep              = 0;
  }
}

//------------------------------------------------------------------------------
// управление складыванием выгрузной трубы
void AugerClose(uint16_t Duration)
{
  // если есть команда на складывание выгрузной трубы первого или второго
  // положения
  // или есть режим автоматического складывания
  // и при этом нет транспортного положения
  // и при этом нет команд на раскладывание
  // при этом есть разрешение на управление или сейчас в положении
  // закрытия стоит
  if (((1 == InputX->HMI.Joystick.Bits.AugerClose1)      ||
       (1 == InputX->HMI.Joystick.Bits.AugerClose2)      ||
       (1 == DataX->Product.Signs.Bits.AugerCloseAuto))  &&
       (0 == DataX->Product.Signs.Bits.AugerStop))
  {
    // если был процесс раскладывания, требуем сбросить управление
    if ((1 == DataX->Product.Signs.Bits.AugerOpen) ||
        (1 == DataX->Product.Signs.Bits.AugerOpenAuto))
    {
      DataX->Product.Signs.Bits.AugerStop = 1;
    }
    // если нет движения по шоссе и нет включения горизонтального шнека бункера
    if ((0 == InputX->HMI.Body.Bits.IsRoad) &&
        (0 == OutputX->Product.Bits.BunkerHScrew))
    {
      // первая ступень
      if (1 == InputX->HMI.Joystick.Bits.AugerClose1)
      {
        // раскладывание выгрузной трубы сбрасываем
        DataX->Product.Signs.Bits.AugerOpen   = 0;
        // даем команду на раскладывание выгрузной трубы
        DataX->Product.Signs.Bits.AugerClose  = 1;
      }
      // вторая ступень
      if ((1 == InputX->HMI.Joystick.Bits.AugerClose2)   ||
          (1 == DataX->Product.Signs.Bits.AugerCloseAuto))
      {
        // по частоте дизеля
        //if (0 == DataX->Diesel.Signs.Bits.On)
        //{
        //  // тестовый режим
        //  // даем команду на складывание выгрузного
        //  DataX->Product.Signs.Bits.AugerClose = 1;
        //}
        //else
        {
          // основной режим работы
          // отменяем команду на раскладывание выгрузного
          DataX->Product.Signs.Bits.AugerOpen      = 0;
          // отменяем авторежим на раскладывание выгрузного
          DataX->Product.Signs.Bits.AugerOpenAuto  = 0;
          // контроль времени раскладывания
          DataX->Product.AugerCloseTime++;
          if (DataX->Product.AugerCloseTime <=
            InputX->HMI.Display.AugerCloseTime / Duration)
          {
            // складываем выгрузную трубу
            DataX->Product.Signs.Bits.AugerClose = 1;
            // включаем авторежим складывания
            DataX->Product.Signs.Bits.AugerCloseAuto = 1;
          }
          else
          {
            DataX->Product.AugerOpenTime =
              InputX->HMI.Display.AugerOpenTime / Duration;
            DataX->Product.Signs.Bits.AugerCloseAuto = 0;
          }
        }
      }
    }
  }
  else
  {
    // если клавиши не нажаты, снимаем закрытие выгрузной трубы
    DataX->Product.Signs.Bits.AugerClose      = 0;
    DataX->Product.Signs.Bits.AugerCloseAuto  = 0;
    DataX->Product.AugerCloseTime             = 0;
  }
  // контроль складывания по транспортному положению
  //if (1 == InputX->Product.Signs.Bits.AugerRoad)
  //{
  //  // отменяем сразу складывание
  //  DataX->Product.Signs.Bits.AugerClose     = 0;
  //  DataX->Product.Signs.Bits.AugerCloseAuto = 0;
  //  DataX->Product.AugerCloseTime            = 0;
  //}
}

//------------------------------------------------------------------------------
// непосредственное управление выгрузной трубой
void AugerCtrl(uint16_t Duration)
{
  UNUSED(Duration);
  // если есть команды на открытие и закрытие одновременно, требуем нуля
  if (((1 == InputX->HMI.Joystick.Bits.AugerOpen1)     ||
       (1 == InputX->HMI.Joystick.Bits.AugerOpen2))    &&
      ((1 == InputX->HMI.Joystick.Bits.AugerClose1)     ||
       (1 == InputX->HMI.Joystick.Bits.AugerClose2)))
  {
    DataX->Product.Signs.Bits.AugerStop  = 1;
  }


  // если есть команда на раскладывание или автораскладывание
  if ((1 == DataX->Product.Signs.Bits.AugerOpen) ||
      (1 == DataX->Product.Signs.Bits.AugerOpenAuto))
  {
    OutputX->Product.Bits.AugerOpen       = 1;
  }
  else
  {
    OutputX->Product.Bits.AugerOpen       = 0;
  }

  // если есть команда на складывание или автоскладывание
  if ((1 == DataX->Product.Signs.Bits.AugerClose) ||
      (1 == DataX->Product.Signs.Bits.AugerCloseAuto))
  {
    OutputX->Product.Bits.AugerClose      = 1;
  }
  else
  {
    OutputX->Product.Bits.AugerClose      = 0;
  }

  // включение РПУ ЛС
  if ((1 == OutputX->Product.Bits.AugerOpen)  ||
      (1 == OutputX->Product.Bits.AugerClose))
  {
    // включаем РПУ ЛС
    RPU_LS_ON();
  }

  // если нет команды на закрытие/открытие, то разрешаем смену режима
  // сбрасываем управление обязательно
  if ((0 == InputX->HMI.Joystick.Bits.AugerOpen1)    &&
      (0 == InputX->HMI.Joystick.Bits.AugerOpen2)    &&
      (0 == InputX->HMI.Joystick.Bits.AugerClose1)   &&
      (0 == InputX->HMI.Joystick.Bits.AugerClose2))
  {
    DataX->Product.Signs.Bits.AugerStop  = 0;
  }
}

//------------------------------------------------------------------------------
