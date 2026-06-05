//------------------------------------------------------------------------------
#include "middleware.h"
#include "harvester.h"
#include "bsp.h"
#include "can_protocol_detect.h"
//------------------------------------------------------------------------------
void MiddleWareInital(void)
{
  // настройка скорости на датчик холла
  RSM_write(dd_NI, (void *)NI_HALL, NI_2_4);

  // включение питания датчиков
  onboard_io.mku_data->outputs.dout[CTRL_2_25].setpoint = 1;
  onboard_io.mku_data->outputs.dout[CTRL_2_26].setpoint = 1;
  onboard_io.mku_data->outputs.dout[CTRL_2_27].setpoint = 1;
  send_signal(SIG_DO_UPDATE);
#if 0
  RSM_write(dd_DO, (void *)DO_ON, CTRL_2_25);
  RSM_write(dd_DO, (void *)DO_ON, CTRL_2_26);
  RSM_write(dd_DO, (void *)DO_ON, CTRL_2_27);
#endif
  CAN_rx_ext_callback = MiddleWareCANSend;

}
//------------------------------------------------------------------------------
// получение значения бита по маске однобитовой
// !!! написать шаблонную под плюсы !!!
// вход: значение переменной
// вход: номер бита проверяемого
uint8_t GetBit(uint32_t Value, tPanelInCAN NumberOfBit)
{
  uint32_t Mask = (0x01 << (uint32_t)(NumberOfBit));
  if ((Value & Mask) == Mask)
    return 1;
  else
    return 0;
}

//------------------------------------------------------------------------------
// InData function - prepare data for next STEP in application layer
void InData(void)
{
  // Дизель
  // конфигурация дизеля ЯМЗ
  InputX->HMI.Complect.Diesel = ComplectDieselYamz;
  // Продукт
  // наличие датчика транспортного положения выгрузной
  InputX->HMI.Complect.AugerRoad = AugerRoadSet;

  // Консоль оператора
  // обработка пульта
  uint32_t Value = onboard_io.pu_data->key_board.scancode;
  if (0 != Value)
  {
    // управление для МСМ
    // стрелки курсора и клавиша ввода, отмена
    InputX->HMI.Panel.Bits.Up                   = GetBit(Value, pcUp);
    InputX->HMI.Panel.Bits.Down                 = GetBit(Value, pcDown);
    InputX->HMI.Panel.Bits.Left                 = GetBit(Value, pcLeft);
    InputX->HMI.Panel.Bits.Right                = GetBit(Value, pcRight);
    InputX->HMI.Panel.Bits.Enter                = GetBit(Value, pcEnter);
    InputX->HMI.Panel.Bits.Esc                  = GetBit(Value, pcEsc);
    // управление частотой вращения коленвала
    // холостой ход
    InputX->HMI.Panel.Bits.DslSlow              = GetBit(Value, pcSlow);
    // низкие обороты
    InputX->HMI.Panel.Bits.DslMid               = GetBit(Value, pcMid);
    // высокие обороты
    InputX->HMI.Panel.Bits.DslFast              = GetBit(Value, pcFast);
    // реверс наклонной камеры
    InputX->HMI.Panel.Bits.ReverseGrainConveyor = GetBit(Value, pcReverse);
    // управление вращением мотовила
    InputX->HMI.Panel.Bits.ReelFreqUp           = GetBit(Value, pcMotoPlus);
    InputX->HMI.Panel.Bits.ReelFreqDown         = GetBit(Value, pcMotoMinus);
    // управление вращением молотильного барабана
    InputX->HMI.Panel.Bits.DrumFreqUp           = GetBit(Value, pcDrumPlus);
    InputX->HMI.Panel.Bits.DrumFreqDown         = GetBit(Value, pcDrumMinus);
    // управление частотой вентилятора очистки
    InputX->HMI.Panel.Bits.FanFreqUp            = GetBit(Value, pcFanPlus);
    InputX->HMI.Panel.Bits.FanFreqDown          = GetBit(Value, pcFanMinus);
    // Зазоры дек
    InputX->HMI.Panel.Bits.ConcaveUp            = GetBit(Value, pcDekaPlus);
    InputX->HMI.Panel.Bits.ConcaveDown          = GetBit(Value, pcDekaMinus);
    // зазоры верхнего решета
    InputX->HMI.Panel.Bits.TopSieveUp           = GetBit(Value, pcSieveUpPlus);
    InputX->HMI.Panel.Bits.TopSieveDown         = GetBit(Value, pcSieveUpMinus);
    // зазоры удлинителя
    InputX->HMI.Panel.Bits.LongerUp             = GetBit(Value, pcLongPlus);
    InputX->HMI.Panel.Bits.LongerDown           = GetBit(Value, pcLongMinus);
    // зазоры нижнего решета
    InputX->HMI.Panel.Bits.BottomSieveUp        = GetBit(Value, pcSieveDownPlus);
    InputX->HMI.Panel.Bits.BottomSieveDown      = GetBit(Value, pcSieveDownMinus);
    // включение вибродна бункера
    InputX->HMI.Panel.Bits.Vibro                = GetBit(Value, pcVibro);
    // управление крышей бункера
    InputX->HMI.Panel.Bits.RoofOpen             = GetBit(Value, pcRoofOpen);
    InputX->HMI.Panel.Bits.RoofClose            = GetBit(Value, pcRoofClose);
    // включение заднего привода
    InputX->HMI.Panel.Bits.Rear                 = GetBit(Value, pcRear);
    // отключение стояночного
    InputX->HMI.Panel.Bits.Parking              = GetBit(Value, pcParking);
    // резерв
    InputX->HMI.Panel.Bits.Rsvd                 = 0;
  }
  else
  {
    InputX->HMI.Panel.Alls                      = 0;
  }

  // Джойстик
  InputX->HMI.Joystick.Bits.Signal              = (onboard_io.jstck_data->key[0] & 0x01);
  // закрытие выгрузной трубы
  InputX->HMI.Joystick.Bits.AugerClose1         = (onboard_io.jstck_data->key[6] & 0x01);
  InputX->HMI.Joystick.Bits.AugerClose2         = (onboard_io.jstck_data->key[6] & 0x02) >> 1;
  // открытие выгрузной трубы
  InputX->HMI.Joystick.Bits.AugerOpen1          = (onboard_io.jstck_data->key[7] & 0x01);
  InputX->HMI.Joystick.Bits.AugerOpen2          = (onboard_io.jstck_data->key[7] & 0x02) >> 1;
  // выгрузка
  InputX->HMI.Joystick.Bits.UnLoad              = (onboard_io.jstck_data->key[1] & 0x01);
  // сигнал стоп
  InputX->HMI.Joystick.Bits.Stop1               = (onboard_io.jstck_data->quick_stop  & 0x01);
  InputX->HMI.Joystick.Bits.Stop2               = (onboard_io.jstck_data->quick_stop  & 0x02) >> 1;
  // Втягивание мотовила
  InputX->HMI.Joystick.Bits.ReelIn              = (onboard_io.jstck_data->key[2]  & 0x01);
  // Подъём мотовила
  InputX->HMI.Joystick.Bits.ReelUp              = (onboard_io.jstck_data->key[3]  & 0x01);
  // Опускание мотовила
  InputX->HMI.Joystick.Bits.ReelDown            = (onboard_io.jstck_data->key[4]  & 0x01);
  // Выдвижение мотовила
  InputX->HMI.Joystick.Bits.ReelOut             = (onboard_io.jstck_data->key[5]  & 0x01);
  // Наклон жатки вправо
  InputX->HMI.Joystick.Bits.NKRight             = (onboard_io.jstck_data->key[8]  & 0x01);
  // Подъём наклонной камеры 1
  InputX->HMI.Joystick.Bits.NKUp1               = (onboard_io.jstck_data->key[9]  & 0x01);
  InputX->HMI.Joystick.Bits.NKUp2               = (onboard_io.jstck_data->key[9]  & 0x02) >> 1;
  // Опускание НК
  InputX->HMI.Joystick.Bits.NKDown1             = (onboard_io.jstck_data->key[10] & 0x01);
  InputX->HMI.Joystick.Bits.NKDown1             = (onboard_io.jstck_data->key[10] & 0x02) >> 1;
  // Наклон жатки влево
  InputX->HMI.Joystick.Bits.NKLeft              = (onboard_io.jstck_data->key[11]  & 0x01);
  // Управление режимом 1 СКРП
  InputX->HMI.Joystick.Bits.One                 = (onboard_io.jstck_data->key[12]  & 0x01);
  // Управление режимом 2 СКРП
  InputX->HMI.Joystick.Bits.Two                 = (onboard_io.jstck_data->key[13]  & 0x01);
  // Функциональная клавиша
  InputX->HMI.Joystick.Bits.F                   = (onboard_io.jstck_data->key[14]  & 0x01);

  // дизель входная частота

  InputX->Diesel.Freq                           = (onboard_io.mku_data->engine.feedback.rpm >> 3);

  // калибровка
  InputX->HMI.Display.BunkerOpenClbr            = 5500;
  InputX->HMI.Display.BunkerCloseClbr           = 500;

  InputX->HMI.Complect.RoofPosition             = 1;

  InputX->Product.Roof                          = onboard_io.mku_data->inputs.ai[U6_2_22].val;

  // транспортное выгрузного
  InputX->Product.Signs.Bits.AugerRoad           = onboard_io.mku_data->inputs.di[DI_1_22].val;

  // основные частоты
  // скорость движения
  // формулу для скорости движения использовать !!!
  InputX->Transmission.VelocityHZ10     = onboard_io.mku_data->inputs.ni[NI_2_4].freq;
  // частота вращения мотовила
  // не используется пока
  InputX->Attach.ReelFreq               = 0                                                       / THREEL * FREQHZTORPM / FREQDIVIDER;
  // частота вращения шнека зернового
  InputX->Product.GrainAugerFreq        = onboard_io.mku_data->inputs.ni[NI_TOTAL + NI_2_6].freq  / THGRAINAUGER  * FREQHZTORPM / FREQDIVIDER;
  // частота вращения вентилятора очистки
  InputX->Threshing.FanFreq             = onboard_io.mku_data->inputs.ni[NI_2_7].freq             / THFAN  * FREQHZTORPM / FREQDIVIDER;
  // частота вращения вала соломотряса
  InputX->AddThreshing.StrawWalkerFreq  = onboard_io.mku_data->inputs.ni[NI_TOTAL + NI_2_8].freq  / THSTRAWWALKER * FREQHZTORPM / FREQDIVIDER;
  // частота вращения барабана ИРС
  InputX->Waste.IRSFreq                 = onboard_io.mku_data->inputs.ni[NI_2_15].freq            / THIRS  * FREQHZTORPM / FREQDIVIDER;
  // частота вращения молотильного барабана
  InputX->Threshing.DrumFreq            = onboard_io.mku_data->inputs.ni[NI_2_16].freq            / THDRUM * FREQHZTORPM / FREQDIVIDER;
  // частота вращения шнека колосового
  InputX->AddThreshing.TailingAugerFreq = onboard_io.mku_data->inputs.ni[NI_2_18].freq            / THTAILINGAUGER * FREQHZTORPM / FREQDIVIDER;
  // частота вращения вала привода очистки
  InputX->Threshing.ClearShaftFreq      = onboard_io.mku_data->inputs.ni[NI_2_19].freq            / THCLEARSHAFT * FREQHZTORPM / FREQDIVIDER;


  // грибок МСУ
  InputX->HMI.Danger.Bits.MSU           = onboard_io.pu_data->inputs.di[0].val;
  // грибок НК
  InputX->HMI.Danger.Bits.NK            = onboard_io.pu_data->inputs.di[1].val;
  // ИРС или Валок признаки
  InputX->HMI.Body.Bits.IRSChopper      = onboard_io.mku_data->inputs.di[DI_1_21].val;
  InputX->HMI.Body.Bits.IRSRoll         = onboard_io.mku_data->inputs.di[DI_1_20].val;

  // признак включенной наклонки
  InputX->PreThreshing.Bits.NKOn        = onboard_io.mku_data->inputs.di[DI_1_11].val;
  // признак отключенной наклонки
  InputX->PreThreshing.Bits.NKOff       = onboard_io.mku_data->inputs.di[DI_1_10].val;
}

//------------------------------------------------------------------------------
// OutDebugData function - prepare data after STEP for DEBUG information
void OutDebugData(void)
{
  static uint16_t test_counter = 0;
  can_message_t can_message;
  // debug information
  // work cycle counter
  can_message.canID = 0x00FF52E3;
  can_message.dlc   = 8;
  can_message.ext   = 1;
  can_message.data16[0] = 0xFF00;
  can_message.data16[1] = test_counter++;
  RSM_write(dd_CAN, (void*)&can_message, CAN_1);

  // all DI signals from MKU
  can_message.canID = 0x00FF52E3;
  can_message.dlc   = 8;
  can_message.ext   = 1;
  can_message.data16[0] = 0xFF01;
  uint8_t tmp = 0;
  // 0 byte
  tmp += (onboard_io.mku_data->inputs.di[DI_1_01].val << 0);
  tmp += (onboard_io.mku_data->inputs.di[DI_1_02].val << 1);
  tmp += (onboard_io.mku_data->inputs.di[DI_1_03].val << 2);
  tmp += (onboard_io.mku_data->inputs.di[DI_1_04].val << 3);
  tmp += (onboard_io.mku_data->inputs.di[DI_1_05].val << 4);
  tmp += (onboard_io.mku_data->inputs.di[DI_1_06].val << 5);
  tmp += (onboard_io.mku_data->inputs.di[DI_1_07].val << 6);
  tmp += (onboard_io.mku_data->inputs.di[DI_1_08].val << 7);
  can_message.data8[2]  = tmp;
  tmp = 0;
  // 1 byte
  tmp += (onboard_io.mku_data->inputs.di[DI_1_09].val << 0);
  tmp += (onboard_io.mku_data->inputs.di[DI_1_10].val << 1);
  tmp += (onboard_io.mku_data->inputs.di[DI_1_11].val << 2);
  tmp += (onboard_io.mku_data->inputs.di[DI_1_12].val << 3);
  tmp += (onboard_io.mku_data->inputs.di[DI_1_13].val << 4);
  tmp += (onboard_io.mku_data->inputs.di[DI_1_14].val << 5);
  tmp += (onboard_io.mku_data->inputs.di[DI_1_15].val << 6);
  tmp += (onboard_io.mku_data->inputs.di[DI_1_16].val << 7);
  can_message.data8[3]  = tmp;
  tmp = 0;
  // 2 byte
  tmp += (onboard_io.mku_data->inputs.di[DI_1_17].val << 0);
  tmp += (onboard_io.mku_data->inputs.di[DI_1_18].val << 1);
  tmp += (onboard_io.mku_data->inputs.di[DI_1_19].val << 2);
  tmp += (onboard_io.mku_data->inputs.di[DI_1_20].val << 3);
  tmp += (onboard_io.mku_data->inputs.di[DI_1_21].val << 4);
  tmp += (onboard_io.mku_data->inputs.di[DI_1_22].val << 5);
  tmp += (onboard_io.mku_data->inputs.di[DI_1_23].val << 6);
  tmp += (onboard_io.mku_data->inputs.di[DI_1_28].val << 7);
  can_message.data8[4]  = tmp;
  tmp = 0;
  // 3 byte
  tmp += (onboard_io.mku_data->inputs.di[DI_1_29].val << 0);
  tmp += (onboard_io.mku_data->inputs.di[DI_1_35].val << 1);
  tmp += (onboard_io.mku_data->inputs.di[DI_2_14].val << 2);
  can_message.data8[5]  = tmp;
  tmp = 0;
  RSM_write(dd_CAN, (void*)&can_message, CAN_1);

  // all freq signal in MKU part 1
  can_message.canID = 0x00FF52E3;
  can_message.dlc   = 8;
  can_message.ext   = 1;
  can_message.data16[0] = 0xFF02;
  // скорость движения
  can_message.data16[1] = DataX->Transmission.VelocityKMH10;
  // частота вращения мотовила
  can_message.data16[2] = (InputX->Attach.ReelFreq / 10) * 10;
  // частота вращения шнека зернового
  can_message.data16[3] = (InputX->Product.GrainAugerFreq / 10) * 10;
  // отправка
  RSM_write(dd_CAN, (void*)&can_message, CAN_1);

  // all freq signal in MKU part 2
  can_message.canID = 0x00FF52E3;
  can_message.dlc   = 8;
  can_message.ext   = 1;
  can_message.data16[0] = 0xFF03;
  // частота вращения вентилятора очистки
  can_message.data16[1] = (InputX->Threshing.FanFreq / 10) * 10;
  // частота вращения коленвала дизеля
  can_message.data16[2] = (InputX->Diesel.Freq / 10) * 10;
  // частота вращения вала привода очистки
  can_message.data16[3] = (InputX->Threshing.ClearShaftFreq / 10) * 10;
  // отправка
  RSM_write(dd_CAN, (void*)&can_message, CAN_1);

  // all freq signal in MKU part 3
  can_message.canID = 0x00FF52E3;
  can_message.dlc   = 8;
  can_message.ext   = 1;
  can_message.data16[0] = 0xFF04;
  // заданная частота для молотильного барабана
  can_message.data16[1] = (OutputX->HMI.DrumFreqTask / 10) * 10;
  // положение крыши бункера
  can_message.data16[2] = (InputX->Product.Roof / 10) * 10;
  // частота соломотряса
  can_message.data16[3] = (InputX->AddThreshing.StrawWalkerFreq / 10) * 10;
  // отправка
  RSM_write(dd_CAN, (void*)&can_message, CAN_1);

  // all freq signal in MKU part 4
  can_message.canID = 0x00FF52E3;
  can_message.dlc   = 8;
  can_message.ext   = 1;
  can_message.data16[0] = 0xFF05;
  // частота шнека колосового
  can_message.data16[1] = (InputX->AddThreshing.TailingAugerFreq / 10) * 10;
  // частота молотильного барабана
  can_message.data16[2] = (InputX->Threshing.DrumFreq / 10) * 10;
  // частота ИРС
  can_message.data16[3] = (InputX->Waste.IRSFreq / 10) * 10;
  // отправка
  RSM_write(dd_CAN, (void*)&can_message, CAN_1);

  // work signs in MKU
  can_message.canID = 0x00FF52E3;
  can_message.dlc   = 8;
  can_message.ext   = 1;
  can_message.data16[0] = 0xFF06;
  // 0 byte
  tmp = 0;
  // барабан автомат
  tmp |= InputX->HMI.Display.Signs.Bits.DrumAuto;
  // дизель автомат
  tmp |= (InputX->HMI.Display.Signs.Bits.DslAuto << 1);
  // датчик кресла фактический
  tmp |= (InputX->HMI.Body.Bits.Chair << 2);
  // положение дорога
  tmp |= (InputX->HMI.Body.Bits.IsRoad << 3);
  // выгрузка автоматически
  tmp |= (InputX->HMI.Display.Signs.Bits.UnLoadAuto << 4);
  // ИРС включение ПВМ
  tmp |= (OutputX->Waste.Signs.Bits.IRSOn << 5);
  // МСУ включение ПВМ
  tmp |= (OutputX->Threshing.Bits.MSUOn << 6);
  // признак блокировки МСУ регулятора
  tmp |= (DataX->Threshing.Signs.Bits.MSURegBlock << 7);
  can_message.data8[2] = tmp;
  // 1 byte
  tmp = 0;
  // MSUOn Avar Diesel not work
  tmp |= (ErrorX->Threshing.Bits.DieselOff << 0);
  // MSUOn Avar Roll and IRS
  tmp |= (ErrorX->Threshing.Bits.RollAndIRS << 1);
  // MSUOn Avar NK not work
  tmp |= (ErrorX->Threshing.Bits.NKNotOff << 2);
  // MSUOn Avar Not Roll and IRS
  tmp |= (ErrorX->Threshing.Bits.NotRollAndIRS << 3);
  // MSUOn Avar Is road
  tmp |= (ErrorX->Threshing.Bits.IsRoad << 4);
  // MSU Reg CMDPlus
  tmp |= (OutputX->Threshing.Bits.DrumPlus << 5);
  // MSU Reg CMDMinus
  tmp |= (OutputX->Threshing.Bits.DrumMinus << 6);
  // MSU Reg ErrCode
  tmp |= (ErrorX->Threshing.Bits.ErrorInRegulator << 7);
  can_message.data8[3] = tmp;
  // 2 byte
  // MSUOn N
  can_message.data8[4] = DataX->Threshing.MSUStep;
  // 3 byte
  // ошибки по дизелю
  can_message.data8[5] = ErrorX->Diesel.CmdError;;
  // 4 byte - 5 byte
  // заданная внутренняя частота МСУ барабана
  can_message.data16[3] = DataX->Threshing.DrumFreqTaskInter;
  // отправка
  RSM_write(dd_CAN, (void*)&can_message, CAN_1);

  // work signs 2 in MKU
  can_message.canID = 0x00FF52E3;
  can_message.dlc   = 8;
  can_message.ext   = 1;
  can_message.data16[0] = 0xFF07;
  // CtrlError in UnLoad
  can_message.data8[2] = ErrorX->Product.UnLoadCtrl.Alls;
  // состояние выгрузки
  can_message.data8[3] = DataX->Product.UnLoadState;
  // проценты длительности шимов МСУ
  // набор
  can_message.data8[4] = DataX->Threshing.DutyUp;
  // сброс
  can_message.data8[5] = DataX->Threshing.DutyDown;
  // коэф регулятора мсу
  can_message.data16[3] = DataX->Threshing.KoefMSU;
  // отправка
  RSM_write(dd_CAN, (void*)&can_message, CAN_1);

  // work signs 3 in MKU
  can_message.canID = 0x00FF52E3;
  can_message.dlc   = 8;
  can_message.ext   = 1;
  can_message.data16[0] = 0xFF08;
  // 0 byte
  tmp = 0;
  // включение наклонки
  tmp |= OutputX->PreThreshing.Signs.Bits.NKOn;
  // отключение наклонки
  tmp |= (OutputX->PreThreshing.Signs.Bits.NKOff << 1);
  //
  tmp |= (0 << 2);
  //
  tmp |= (0 << 3);
  //
  tmp |= (0 << 4);
  //
  tmp |= (0 << 5);
  //
  tmp |= (0 << 6);
  //
  tmp |= (0 << 7);
  can_message.data8[2] = tmp;
  // внутренний признак по наклонки
  can_message.data8[3] = DataX->PreThreshing.Stat;
  // ошибки наклонки
  can_message.data16[2] = ErrorX->Prethreshing.Alls;
  // резерв
  can_message.data8[6] = 0;
  // резерв
  can_message.data8[7] = 0;
  // отправка
  RSM_write(dd_CAN, (void*)&can_message, CAN_1);
}

//------------------------------------------------------------------------------
// OutData function - prepare data after STEP in application layer
void OutData(void)
{
  // звуковой сигнал
  onboard_io.pu_data->outputs.dout[13].setpoint = (OutputX->Safety.Bits.Horn) ? 1 : 0;

  // РПУ ЛС
  onboard_io.pu_data->outputs.dout[11].setpoint = (OutputX->Hydro.Bits.RPU_LS) ? 1 : 0;

  // стояночный 20 на пульте
  onboard_io.pu_data->outputs.dout[20].setpoint = (OutputX->Transmission.Bits.ParkingBrake) ? 1 : 0;

  // дизель
  // заданная частота
  onboard_io.mku_data->engine.setpoint.rpm      = (OutputX->Diesel.TaskFreq << 3);
  // потом добавить это в инициализацию на миддлварэ уровне !!!
  // минимальная
  onboard_io.mku_data->engine.settings.rpm_min  = ((DIESELYAMZFREQSLOW) << 3);
  // максимальная
  onboard_io.mku_data->engine.settings.rpm_max  = ((DIESELYAMZFREQMAX) << 3);

  // светодиоды режимов
  onboard_io.pu_data->outputs.dout[6].setpoint  = (OutputX->Diesel.Signs.Bits.LedSlow) ? 1 : 0;
  onboard_io.pu_data->outputs.dout[5].setpoint  = (OutputX->Diesel.Signs.Bits.LedMid)  ? 1 : 0;
  onboard_io.pu_data->outputs.dout[4].setpoint  = (OutputX->Diesel.Signs.Bits.LedFast) ? 1 : 0;

  // паркинг
  onboard_io.pu_data->outputs.dout[2].setpoint  = (OutputX->Transmission.Bits.ParkingLED) ? 1 : 0;
  // индикатор времени
  onboard_io.pu_data->outputs.dout[3].setpoint  = (OutputX->Service.Bits.TimeLED) ? 1 : 0;

  // открытие крыши
  onboard_io.mku_data->outputs.dout[CTRL_4_01].setpoint = (OutputX->Product.Bits.OpenRoof) ? 1 : 0;
  // закрытие крыши
  onboard_io.mku_data->outputs.dout[CTRL_4_02].setpoint = (OutputX->Product.Bits.CloseRoof) ? 1 : 0;
  // выгрузной открыть
  onboard_io.mku_data->outputs.dout[CTRL_4_33].setpoint = (OutputX->Product.Bits.AugerOpen) ? 1 : 0;
  // выгрузной закрыть
  onboard_io.mku_data->outputs.dout[CTRL_4_34].setpoint = (OutputX->Product.Bits.AugerClose) ? 1 : 0;
  // фары капотов и очистки
  onboard_io.mku_data->outputs.dout[CTRL_1_30].setpoint = (OutputX->Service.Bits.ClearLightOn) ? 1 : 0;
  // вибродно
  onboard_io.mku_data->outputs.dout[CTRL_4_31].setpoint = (OutputX->Product.Bits.Vibro) ? 1 : 0;
  send_signal(SIG_DO_UPDATE);
  // ПВМ включения ИРС 3.3
  onboard_io.mku_data->outputs.pwm[PWM_3_3_4].setpoint      = OutputX->Waste.IRS.Task.Duty           * 10;
  // ПВМ включение МСУ 3.1
  onboard_io.mku_data->outputs.pwm[PWM_3_1_2].setpoint      = OutputX->Threshing.MSU.Task.Duty       * 10;
  // ПВМ уменьшения частоты молотильного барабана
  onboard_io.mku_data->outputs.pwm[PWM_4_7_8].setpoint      = OutputX->Threshing.DrumDown.Task.Duty  * 10;
  // ПВМ увеличения частоты молотильного барабана
  onboard_io.mku_data->outputs.pwm[PWM_4_3_4].setpoint     = OutputX->Threshing.DrumUp.Task.Duty    * 10;

  // включение выгрузки
  onboard_io.mku_data->outputs.dout[CTRL_4_27].setpoint = (OutputX->Product.Bits.UnLoadOn) ? 1 : 0;
  // отключение выгрузки
  onboard_io.mku_data->outputs.dout[CTRL_4_28].setpoint = (OutputX->Product.Bits.UnLoadOff) ? 1 : 0;
  // включение горизонтального шнека
  onboard_io.mku_data->outputs.dout[CTRL_4_30].setpoint = (OutputX->Product.Bits.BunkerHScrew) ? 1 : 0;

  // управление на включение наклонки
  onboard_io.pu_data->outputs.dout[14].setpoint = (OutputX->PreThreshing.Signs.Bits.NKOn) ? 1 : 0;
  // управление на выключение наклонки
  onboard_io.pu_data->outputs.dout[15].setpoint = (OutputX->PreThreshing.Signs.Bits.NKOff) ? 1 : 0;
}
//------------------------------------------------------------------------------
// задание с отладочной программы
int MiddleWareCANSend(const can_message_t *can_message)
{
  if ( 0x00FF52F9 == can_message->canID)
  {
    //OutputX->Product.Bits.CloseRoof = 1;
    if (0xFFFF == can_message->data16[0])
    {
      // барабан автомат
      InputX->HMI.Display.Signs.Bits.DrumAuto   = (can_message->data8[2] & 0x01);
      if (1 == InputX->HMI.Display.Signs.Bits.DrumAuto)
      {
        OutputX->Product.Bits.OpenRoof = 1;
      }
      // дизель автомат
      InputX->HMI.Display.Signs.Bits.DslAuto    = ((can_message->data8[2] & 0x02) >> 1);
      // датчик кресла фактический
      InputX->HMI.Body.Bits.Chair               = ((can_message->data8[2] & 0x04) >> 2);
      // положение дорога
      InputX->HMI.Body.Bits.IsRoad              = ((can_message->data8[2] & 0x08) >> 3);
      // выгрузка автоматически
      InputX->HMI.Display.Signs.Bits.UnLoadAuto = ((can_message->data8[2] & 0x10) >> 4);

      // скважность пвм в наборе барабана
      DataX->Threshing.DutyUp                   = can_message->data8[4];
      // скважность пвм в сбросе барабана
      DataX->Threshing.DutyDown                 = can_message->data8[5];

      // коэффициент для регулятора барабана
      DataX->Threshing.KoefMSU                  = can_message->data16[3];
    }

    if (0xFFFE == can_message->data16[0])
    {
      // Время открытия трубы в сек
      InputX->HMI.Display.AugerOpenTime                  = can_message->data8[2] * 1000;
      // время закрытия трубы в сек
      InputX->HMI.Display.AugerCloseTime                 = can_message->data8[3] * 1000;
    }
  }
  return 0;
}
