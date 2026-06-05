//------------------------------------------------------------------------------
#include "tcu_gst_middleware.h"
#include "harvester.h"
#include "bsp.h"
#include "can_protocol_detect.h"
#include "can_j1939_protocol.h"
//------------------------------------------------------------------------------
// write to memory
// when false - we can write to memory
static bool BanToMem;
// counter for read/write to memory
static uint8_t cntrWriteMem;
static uint8_t cntrReadMem;
static bool wToMem;
static bool rToMem;
static uint8_t dbgCounter;

// при значении тру - переход в режим калибровки принудительно
static bool setCalibrateMode;
// при значении тру - переход в отладку нейтрали принудительно
static bool setDbgNeutralMode;
// микрики нейтрали вперед (вкл, откл) и назад (вкл, откл)
static uint16_t mDOn  = 0;
static uint16_t mDOff = 0;
static uint16_t mROn  = 0;
static uint16_t mROff = 0;

// счетчики ошибок
// Неверный сигнал датчика положения рукоятки ГСТ
static uint16_t erGSTSignal  = 0;
// Неисправности цепи или датчика рукоятки ГСТ: обрыв
static uint16_t erGSTBreak   = 0;
// Неисправности цепи или датчика рукоятки ГСТ: замыкание
static uint16_t erGSTShort   = 0;
// Требуется калибровка рычага управления движением
static uint16_t erGSTClbr    = 0;
// Отсутствует сигнал нейтрали рукоятки ГСТ движения
static uint16_t erGSTNtrl    = 0;
// Цепь клапана Движение вперед: обрыв
static uint16_t erDriveBrake = 0;
// Цепь клапана Движение вперед: замыкание
static uint16_t erDriveShort = 0;
// Цепь клапана Движение назад: обрыв
static uint16_t erRearBreak  = 0;
// Цепь клапана Движение назад: замыкание
static uint16_t erRearShort  = 0;
// Цепь управления реле стоп-сигнала: обрыв
static uint16_t erLEDBreak   = 0;
// Цепь управления реле стоп-сигнала: замыкание
static uint16_t erLEDShort   = 0;

//------------------------------------------------------------------------------
int MiddleWareCANSend(const can_message_t *can_message);
void MiddleWareInital(void)
{
  BanToMem = true;
  wToMem = false;
  rToMem = false;
  cntrWriteMem  = 0;
  cntrReadMem   = 0;
  setCalibrateMode = false;

  GST_initialize();

  // enabled common signal for analog ground
  tcu_data.outputs.dout[CTRL_2_14].setpoint = 1;
  send_signal(SIG_DO_UPDATE);
  CAN_rx_ext_callback = MiddleWareCANSend;
}

//------------------------------------------------------------------------------
void ErrorsGenerate(void)
//
{
  // обнуляем лампы
  j1939_dm.lamp(J1939_LS_MIL, J1939_LS_OFF,J1939_LS_FLASH_ON);
  j1939_dm.lamp(J1939_LS_RSL, J1939_LS_OFF,J1939_LS_FLASH_ON);
  j1939_dm.lamp(J1939_LS_AWL, J1939_LS_OFF,J1939_LS_FLASH_ON);
  j1939_dm.lamp(J1939_LS_PL,  J1939_LS_OFF,J1939_LS_FLASH_ON);
  // установить
  //j1939_dm.dtc_add(1, 2, 0, 1);
  // снять
  //j1939_dm.dtc_clr(1, 2);
  // стоп сигнал
  tcu_data.inputs.ai[CTRL_2_1_ST].status = (tcu_data.inputs.ai[CTRL_2_1_ST].val > 2500) ? 1 : 0;
#if 0
  // ход вперед
  tcu_data.inputs.ai[PWM_1_1_ST].status = (tcu_data.inputs.ai[PWM_1_1_ST].val > 2500) ? 1 : 0;
  // ход назад
  tcu_data.inputs.ai[PWM_1_2_ST].status = (tcu_data.inputs.ai[PWM_1_2_ST].val > 2500) ? 1 : 0;
#endif
  //Неверный сигнал датчика положения рукоятки ГСТ
  // из матлаба
  //Неисправности цепи или датчика рукоятки ГСТ: обрыв
  if (GST_U.inExtJoystick < 300)
    erGSTBreak++;
  else
    erGSTBreak = 0;
  //Неисправности цепи или датчика рукоятки ГСТ: замыкание
  if (GST_U.inExtJoystick > 5500)
    erGSTShort++;
  else
    erGSTShort = 0;
  //Требуется калибровка рычага управления движением
  if ((GST_Y.outNetCtrlError & 0x00020000) != 0)
    erGSTClbr++;
  else
    erGSTClbr = 0;
  //Отсутствует сигнал нейтрали рукоятки ГСТ движения
  if ((GST_Y.outNetCtrlError & 0x00000080) != 0)
    erGSTNtrl++;
  else
    erGSTNtrl = 0;

  // если нет управления, то диагностируем обрыв - там статус лоу
  // управление есть, диагностируем обрыв, статус - лоу


  //Цепь клапана Движение вперед
  if (0 == GST_Y.outExtPWMDrive)
  {
    erDriveShort = 0;
    // диагностика обрыва
    if (1 == tcu_data.inputs.ai[PWM_1_1_ST].status)
      erDriveBrake++;
    else
      erDriveBrake = 0;
  }
  else
  {
#if 0
    erDriveBrake = 0;
    // диагностика замыкания
    if (0 == tcu_data.inputs.ai[PWM_1_1_ST].status)
      erDriveShort++;
    else
      erDriveShort = 0;
#endif
  }

  //Цепь клапана Движение назад
  if (0 == GST_Y.outExtPWMRear)
  {
    erRearShort = 0;
    // диагностика обрыва
    if (1 == tcu_data.inputs.ai[PWM_1_2_ST].status)
      erRearBreak++;
    else
      erRearBreak = 0;
  }
  else
  {
#if 0
    erRearBreak = 0;
    // диагностика замыкания
    if (0 == tcu_data.inputs.ai[PWM_1_2_ST].status)
      erRearShort++;
    else
      erRearShort = 0;
#endif
  }


  //Цепь управления реле стоп-сигнала
  if (0 == GST_Y.outExtStopLED)
  {
    erLEDShort = 0;
    // диагностика обрыва
    if (1 == tcu_data.inputs.ai[CTRL_2_1_ST].status)
      erLEDBreak++;
    else
      erLEDBreak = 0;
  }
  else
  {
    erLEDBreak = 0;
    // диагностика замыкания
    if (0 == tcu_data.inputs.ai[CTRL_2_1_ST].status)
      erLEDShort++;
    else
      erLEDShort = 0;
  }


  // формируем ошибки и заполняем их по правилам

  j1939_dm.dtc_clr();

  // Неверный сигнал датчика положения рукоятки ГСТ
  //j1939_dm.dtc_clr(2661, 2);
  if (erGSTSignal > 100)
  {
    j1939_dm.lamp(J1939_LS_AWL, J1939_LS_ON,J1939_LS_FLASH_ON);
    j1939_dm.dtc_add(2661, 2, 0, 1);
  }

  // Неисправности цепи или датчика рукоятки ГСТ: обрыв
  //j1939_dm.dtc_clr(2661, 5);
  if (erGSTBreak > 100)
  {
    j1939_dm.lamp(J1939_LS_AWL, J1939_LS_ON,J1939_LS_FLASH_ON);
    j1939_dm.dtc_add(2661, 5, 0, 1);
  }

  // Неисправности цепи или датчика рукоятки ГСТ: замыкание
  //j1939_dm.dtc_clr(2661, 6);
  if (erGSTShort > 100)
  {
    j1939_dm.lamp(J1939_LS_AWL, J1939_LS_ON,J1939_LS_FLASH_ON);
    j1939_dm.dtc_add(2661, 6, 0, 1);
  }

  // Требуется калибровка рычага управления движением
  //j1939_dm.dtc_clr(2661, 13);
  if (erGSTClbr > 100)
  {
    j1939_dm.lamp(J1939_LS_AWL, J1939_LS_ON,J1939_LS_FLASH_ON);
    j1939_dm.dtc_add(2661, 13, 0, 1);
  }

  // Отсутствует сигнал нейтрали рукоятки ГСТ движения
  //j1939_dm.dtc_clr(2676, 2);
  if (erGSTNtrl > 100)
  {
    j1939_dm.lamp(J1939_LS_AWL, J1939_LS_ON,J1939_LS_FLASH_ON);
    j1939_dm.dtc_add(2676, 2, 0, 1);
  }

  // Цепь клапана Движение вперед: обрыв
  //j1939_dm.dtc_clr(741, 5);
  if (erDriveBrake > 500)
  {
    j1939_dm.lamp(J1939_LS_RSL, J1939_LS_ON,J1939_LS_FLASH_ON);
    j1939_dm.dtc_add(741, 5, 0, 1);
  }

  // Цепь клапана Движение вперед: замыкание
  //j1939_dm.dtc_clr(741, 6);
  if (erDriveShort > 500)
  {
    j1939_dm.lamp(J1939_LS_RSL, J1939_LS_ON,J1939_LS_FLASH_ON);
    j1939_dm.dtc_add(741, 6, 0, 1);
  }

  // Цепь клапана Движение назад: обрыв
  //j1939_dm.dtc_clr(4216, 5);
  if (erRearBreak > 500)
  {
    j1939_dm.lamp(J1939_LS_RSL, J1939_LS_ON,J1939_LS_FLASH_ON);
    j1939_dm.dtc_add(4216, 5, 0, 1);
  }

  // Цепь клапана Движение назад: замыкание
  //j1939_dm.dtc_clr(4216, 6);
  if (erRearShort > 500)
  {
    j1939_dm.lamp(J1939_LS_RSL, J1939_LS_ON,J1939_LS_FLASH_ON);
    j1939_dm.dtc_add(4216, 6, 0, 1);
  }

  // Цепь управления реле стоп-сигнала: замыкание
  //j1939_dm.dtc_clr(880, 6);
  if (erLEDShort > 100)
  {
    j1939_dm.lamp(J1939_LS_AWL, J1939_LS_ON,J1939_LS_FLASH_ON);
    j1939_dm.dtc_add(880, 6, 0, 1);
  }

  // Цепь управления реле стоп-сигнала: обрыв
  //j1939_dm.dtc_clr(880, 5);
  if (erLEDBreak > 100)
  {
    j1939_dm.lamp(J1939_LS_AWL, J1939_LS_ON,J1939_LS_FLASH_ON);
    j1939_dm.dtc_add(880, 5, 0, 1);
  }
}

//------------------------------------------------------------------------------
void MiddleWareStep(void)
{
  InData();
  ErrorsGenerate();
  GST_step();
  OutDebugData();
  OutData();
}

//------------------------------------------------------------------------------
// InData function - prepare data for next STEP in application layer
void InData(void)
{
  uint16_t rate = 0;

  // analize unconnect with VCU
  if (false == tcu_command.cmd_connect)
  {
    // don't have complectation
    tcu_command.complect    = 0;
    tcu_command.complectGst = 0;
    // don't have diesel rate
    tcu_command.diesel      = 0;
    // don't have speed part
    tcu_command.speed       = 0;
    // have parking if not connect with VCU
    tcu_command.parking     = 0;
    // dont have commands for calibration
    tcu_command.startstop   = 0;
  }

  GST_U.inExtJoystick         = tcu_data.inputs.ai[U6_2_16].val;
  uint16_t joyPos             = GST_U.inExtJoystick / 10;
  // prepare data for GST apps
  // in ideal this part will lock in real object mode
  if (false == setDbgNeutralMode)
  {
    GST_U.inExtNeutral          = (0x01 == tcu_data.inputs.di[DI_1_13].val) ? 1 : 0;
  }
  else
  {
    // работа с учетом заданного положения микриков
    if (((joyPos < mDOn) && (joyPos > mROn)) || ((joyPos > mDOn) && (joyPos < mROn)))
      GST_U.inExtNeutral = 1;
    if (((joyPos >= mDOff) && (joyPos >= mROff)) || ((joyPos <= mDOff) && (joyPos <= mROff)))
      GST_U.inExtNeutral = 0;
  }

  GST_U.inNetCalibrateStart   = (0x01 == tcu_command.startstop) ? 1 : 0;
  GST_U.inMemDriveMin         = tcu_calibration.d_zero  * 10;
  GST_U.inMemDriveMax         = tcu_calibration.d_max   * 10;
  GST_U.inMemRearMin          = tcu_calibration.r_zero  * 10;
  GST_U.inMemRearMax          = tcu_calibration.r_min   * 10;
  GST_U.inMemdDOWN            = tcu_calibration.deltaDown; //GST_Y.outMemdDOWN;
  GST_U.IinMemdUP             = tcu_calibration.deltaUp;   //GST_Y.outMemdUP;
  GST_U.inBspNeutralU         = (erGSTNtrl > 100) ? 1 : 0;
  GST_U.inBspPWMDriveBreak    = (erDriveBrake > 500) ? 1 : 0;
  GST_U.inBspPWMRearBreak     = (erRearBreak > 500) ? 1 : 0;
  GST_U.inBspStopLEDBreak     = (erLEDBreak > 100) ? 1 : 0;
  GST_U.inExtFilterClogged    = tcu_data.inputs.di[DI_1_14].val ? 1 : 0;
  GST_U.inNetLimitSpeed       = (tcu_command.speed > 0) ? 1 : 0;
  GST_U.inComplectDriveIMax   = 600;
  GST_U.inComplectDriveIMin   = 200;
  GST_U.inDbgFiltr            = 10;
  // analize for diesel rate
  // priority for J1939, if not here then use rate form VCU
  if (true == tcu_command.j1939_diesel.connect)
    rate = tcu_command.j1939_diesel.rpm;
  else
    rate = tcu_command.diesel;
  rate >>= 3;
  GST_U.inDieselRate          = (true == setCalibrateMode) ? 0 : rate;
  GST_U.inNetParking          = (true == setCalibrateMode) ? 1 : (0x01 == tcu_command.parking) ? 1 : 0;
  GST_U.inNetCalibrateStop    = (0x02 == tcu_command.startstop) ? 1 : 0;;
  GST_U.inComplectRearIMax    = 600;
  GST_U.inComplectRearIMin    = 200;
  //возвраты по фактическому току на выходе ПВМов
  GST_U.inExtDriveI           = tcu_data.outputs.pwm[PWM_1_1].feedback;
  GST_U.inExtRearI            = tcu_data.outputs.pwm[PWM_1_2].feedback;
  // диагностика состояния нижнего уровня
  GST_U.inBspPWMDriveShort    = (erDriveShort > 500) ? 1 : 0;
  GST_U.inBspPWMRearShort     = (erRearShort > 500) ? 1 : 0;
  GST_U.inBspStopLEDShort     = (erLEDShort > 100) ? 1 : 0;



  // данные из памяти
  GST_U.inMemCalibrateOk      = 1;//(0x01 == (tcu_calibration.status & 0x01)) ? 1 : 0;

  if ((true == GST_U.inNetCalibrateStop) || (true == GST_U.inNetCalibrateStart))
  {
    BanToMem = false;
    rToMem   = false;
    wToMem   = false;
  }

  // start of calibrate
  if ((GST_U.inNetCalibrateStart) && ((0x04 == tcu_control.clbr_cmd) ||
                                      (0x00 == tcu_control.clbr_cmd)))
    // start command and no calibrate or success calibrate before start
    BanToMem = false;
}

//------------------------------------------------------------------------------
// OutDebugData function - prepare data after STEP for DEBUG information
void OutDebugData(void)
{
  // каждые 100 мс нужно запускать отладку
  if (0 == (dbgCounter % 10))
  {

    can_message_t can_message;
#if 0
    can_message.canID = 0x00FF52E3;
    can_message.dlc   = 8;
    can_message.ext   = 1;
    can_message.data16[0] = 0xFF00;
    // task current for drive
    can_message.data16[1] = GST_Y.outExtPWMDrive;
    // task current for rear
    can_message.data16[2] = GST_Y.outExtPWMRear;
    // rsvd
    can_message.data8[6] = 0;
    can_message.data8[7] = 0;
    RSM_write(dd_CAN, (void*)&can_message, CAN_1);
#endif
    can_message.canID = 0x00FF52E3;
    can_message.dlc   = 8;
    can_message.ext   = 1;
    can_message.data16[0] = 0xFF01;
    // fact current for drive after filter
    can_message.data16[1] = tcu_data.outputs.pwm[PWM_1_1].feedback;
    // fact current for rear after filter
    can_message.data16[2] = tcu_data.outputs.pwm[PWM_1_2].feedback;
    // rsvd
    can_message.data8[6] = 0;
    can_message.data8[7] = 0;
    RSM_write(dd_CAN, (void*)&can_message, CAN_1);
#if 0
    can_message.canID = 0x00FF52E3;
    can_message.dlc   = 8;
    can_message.ext   = 1;
    can_message.data16[0] = 0xFF02;
    // min current for drive
    can_message.data16[1] = GST_U.inComplectDriveIMin;
    // max current for drive
    can_message.data16[2] = GST_U.inComplectDriveIMax;
    // rsvd
    can_message.data8[6] = 0;
    can_message.data8[7] = 0;
    RSM_write(dd_CAN, (void*)&can_message, CAN_1);

    can_message.canID = 0x00FF52E3;
    can_message.dlc   = 8;
    can_message.ext   = 1;
    can_message.data16[0] = 0xFF03;
    // min current for rear
    can_message.data16[1] = GST_U.inComplectRearIMin;
    // max current for rear
    can_message.data16[2] = GST_U.inComplectRearIMax;
    // rsvd
    can_message.data8[6] = 0;
    can_message.data8[7] = 0;
    RSM_write(dd_CAN, (void*)&can_message, CAN_1);

    can_message.canID = 0x00FF52E3;
    can_message.dlc   = 8;
    can_message.ext   = 1;
    can_message.data16[0] = 0xFF04;
    // clbr state
    can_message.data8[2]  = GST_Y.outDbdSostCalibr;
    can_message.data8[3]  = 0x00;
    // error ctrl
    can_message.data32[1] = (uint32)GST_Y.outNetCtrlError;
    RSM_write(dd_CAN, (void*)&can_message, CAN_1);
#endif
  }
  else
    dbgCounter++;
}

//------------------------------------------------------------------------------
// OutData function - prepare data after STEP in application layer
void OutData(void)
{
  tcu_control.joystick                            = GST_Y.outNetJoystick / 10;
  tcu_data.outputs.dout[CTRL_2_01].setpoint       = GST_Y.outExtStopLED;
  tcu_data.outputs.pwm[PWM_1_1].setpoint          = GST_Y.outExtPWMDrive;
  tcu_data.outputs.pwm[PWM_1_2].setpoint          = GST_Y.outExtPWMRear;


  // update data when calibrate is process
  if ((0x05 != GST_Y.outNetCalibrateCmd))
  {
    tcu_control.calibration->d_zero               = GST_Y.outNetDriveMin / 10;
    tcu_control.calibration->d_max                = GST_Y.outNetDriveMax / 10;
    tcu_control.calibration->r_zero               = GST_Y.outNetRearMin  / 10;
    tcu_control.calibration->r_min                = GST_Y.outNetRearMax  / 10;
    tcu_control.calibration->deltaDown            = (GST_Y.outMemdDOWN);
    tcu_control.calibration->deltaUp              = (GST_Y.outMemdUP);
    tcu_control.calibration->status               = 1;
    if (0x04 == GST_Y.outNetCalibrateCmd)
      wToMem                                      = true;
  }
  else if (0x01 == GST_U.inNetCalibrateStop)//0x05 == GST_Y.outNetCalibrateCmd)
    rToMem                                        = true;

  // correct result for current protocol
  if (0x05 == GST_Y.outNetCalibrateCmd)
    tcu_control.clbr_cmd = 0x04;
  else
    tcu_control.clbr_cmd = GST_Y.outNetCalibrateCmd;

  tcu_control.neutral                             = (1 == GST_Y.outNetNeural) ? 0x01 : 0x02;

  // формирование ошибок для J1939


  tcu_control.clbr_on                             = (1 == GST_Y.outNetCalibrateAllow) ? 0x01 : 0x02;
  // текущий режим работы
  tcu_control.direction                           = GST_Y.outNetMode;

  // if we have success calibration
  if ((true == wToMem) /*&& (false == BanToMem)*/)
  {
    // write to memory
    RSM_write(dd_CLBRTN, NULL, 0);
    cntrWriteMem++;
    BanToMem = true;
    wToMem = false;
  }
  if ((true == rToMem) && (false == BanToMem))
  {
    // read from memory
    cntrReadMem++;
    RSM_read(dd_CLBRTN, NULL, 0);
    BanToMem = true;
    rToMem = false;
  }

  send_signal(SIG_DO_UPDATE);
}
//------------------------------------------------------------------------------
// задание с отладочной программы
int MiddleWareCANSend(const can_message_t *can_message)
{
  if (0x00EF04F9 == can_message->canID)
  {
    // отладка первое сообщение
    if (0xFFFF == can_message->data16[0])
    {
      uint8_t tmp = can_message->data8[2];
      // 0 бит - принудительная калибровка
      setCalibrateMode  = ((tmp & 0x01) != 0) ? 0x01 : 0x00;
      // 1 бит - режим отладки нейтрали
      setDbgNeutralMode = ((tmp & 0x02) != 0) ? 0x01 : 0x00;
      // 2 бит - принудительная нейтраль
      //TmpMes.abData[2] |= (true == cbSet->Checked) ? 0x04 : 0x00;
      // 3 бит - принудительный сброс нейтрали
      //TmpMes.abData[2] |= (true == cbUnSet->Checked) ? 0x08 : 0x00;
      // 4 бит - задание КЗ на выход по ПВМ1
      //TmpMes.abData[2] |= (false) ? 0x10 : 0x00;
      // 5 бит - задание КЗ на выход по ПВМ2
      //TmpMes.abData[2] |= (false) ? 0x20 : 0x00;
      // 6 бит - задание обрыва на выход по ПВМ1
      //TmpMes.abData[2] |= (false) ? 0x40 : 0x00;
      // 7 бит - задание обрыва на выход по ПВМ2
      //TmpMes.abData[2] |= (false) ? 0x80 : 0x00;
      // 3 байт
      // резерв
      // 4-5 байт
      // вперед напряжение микрика нейтрали на отключение
      mDOff = can_message->data16[2];
      // 6-7 байт
      // вперед напряжение микрика нейтрали на включение
      mDOn  = can_message->data16[3];
    }

    if (0xFFFE == can_message->data16[0])
    {
      // 2-3 байт
      // назад напряжение микрика нейтрали на отключение
      mROff = can_message->data16[1];
      // 4-5
      // назад напряжение микрика нейтрила на включение
      mROn  = can_message->data16[2];
      // 6-7
      // резерв
    }
  }
  return 0;
}
