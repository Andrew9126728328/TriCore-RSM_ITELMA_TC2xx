//------------------------------------------------------------------------------
// Основной модуль прикладного алгоритма комбайна ACROS-585
// Здесь осуществляется вызов всех функций прикладного уровня
//------------------------------------------------------------------------------
#include "acros585.h"
//------------------------------------------------------------------------------
// Инициализация прикладного уровня
void InitalAL(uint16_t aDuration)
{
  // определение длительности рабочего цикла
  if (aDuration < DURATIONMIN)
    aDuration = DURATIONMIN;
  if (aDuration > DURATIONMAX)
    aDuration = DURATIONMAX;
  GlobalDuration = aDuration;

  // создаем структуры

  // проверка предельного размера кучи
  unsigned long int size = sizeof(tInputX) + sizeof(tOutputX) + sizeof(tDataX) +
    sizeof(tErrorX);

  //memset(&InputX,  0, sizeof(tInputX));
  //memset(&OutputX, 0, sizeof(tOutputX));
  //memset(&DataX,   0, sizeof(tDataX));
  //memset(&ErrorX,  0, sizeof(tErrorX));

  if (xPortGetFreeHeapSize() > size)
  {
    // ВНИМАНИЕ использовать calloc под Win нельзя,
    // так как будет перекрытие по памяти и данные
    // будут испорчены! Выделять только через  malloc
    InputX      = (tInputX*)  pvPortMalloc(sizeof(tInputX));
    OutputX     = (tOutputX*) pvPortMalloc(sizeof(tOutputX));
    DataX       = (tDataX*)   pvPortMalloc(sizeof(tDataX));
    ErrorX      = (tErrorX*)  pvPortMalloc(sizeof(tErrorX));

    memset(InputX,  0, sizeof(tInputX));
    memset(OutputX, 0, sizeof(tOutputX));
    memset(DataX,   0, sizeof(tDataX));
    memset(ErrorX,  0, sizeof(tErrorX));

    // отмечаем завершение инициализации
    DataX->Srv.Inital = 1;
  }
  else
  {
    InputX      = 0;
    OutputX     = 0;
    DataX       = 0;
    ErrorX      = 0;
  }

  // функция инициализации дизеля
  DieselInital();

  // matlab function for inital MSUOn
  MSUOn_initialize();
  // matlab function for inital MSU Regulator
  DataX->Threshing.KoefMSU      = 323;
  DataX->Threshing.DutyUp       = 60;
  DataX->Threshing.DutyDown     = 100;
  MSURegulator_initialize();
  // NK init
  NK_ON_initialize();

  // выгрузная труба
  InputX->HMI.Display.AugerOpenTime = 3000;
  InputX->HMI.Display.AugerCloseTime = 3000;
}

//------------------------------------------------------------------------------
// check inital variables
// return 1 if Ok
int IsInitalAL(void)
{
  if ((0 != InputX)  &&
      (0 != OutputX) &&
      (0 != DataX)   &&
      (0 != ErrorX))
  {
    return 1;
  }
  else
  {
    return 0;
  }
  return 1;
}

//------------------------------------------------------------------------------
// Основная функция прикладного уровня
void MainAL()
{
  // check inital variables
  if (0 == IsInitalAL())
    return;

  // входные данные
  #ifndef __MODEL
  InData();
  #endif

  // очистка всех ошибок
  ClearErrors();

  // инициализация в начале цикла
  // переменная для РПУ LS
  // подобный подход можно сделать для всех переменных, например !!!
  RPU_LS_INIT();

  // пока делаю комплектацию через ручное задание
  // затем нужно делать через отдельное задание с дисплея

  // !!! проработать этот момент
  // двигатель ЯМЗ
  //ConstructX->Diesel = ConstructDieselYamz;
  // двигатель Камминс
  //ConstructX->Diesel = ConstructDieselCummins;


  //=====Безопасность=====Safety=====
  // Функция сигнала
  HornWork();
  // Функция кресла
  Chair(GlobalDuration);

  //=====Движение=====Move=====
  // работа дизеля
  DieselWork(GlobalDuration);
  // стояночный тормоз
  ParkingWork();
  // скорость движения
  CalcVelocity();

  //=====Навесное=====Attach====
  //=====Преобмолот=====PreThreshing=====
  // включение наклонки
  OnNK(GlobalDuration);

  //=====Обмолот=====Threshing=====


  // включение МСУ и ИРС
  OnMSUandIRS(GlobalDuration);

  // регулировка молотильного барабана
  MSURegulator();

  // продукт
  // калибровка крыши бункера
  // калибровка крыши бункера
  BunkerRoofClbr(GlobalDuration);
  // крыша бункера
  BunkerRoof(GlobalDuration);
  // вибродно бункера
  VibroFloor(GlobalDuration);
  // управление выгрузной трубой
  Auger(GlobalDuration);
  // управление выгрузкой
  UnLoading(GlobalDuration);
  // работа извещателя дисплея
  BeepProduct();

  // сервис
  // фары капотов и очистки
  Light();
  // время для отладки
  TimeLED(GlobalDuration);

  // РПУ ЛС отдельно значение выводим
  OutputX->Hydro.Bits.RPU_LS = (uint16_t)RPU_LS();

  #ifndef __MODEL
#if 0
  OutDebugData();
#endif
  OutData();
  #endif
}

//------------------------------------------------------------------------------
