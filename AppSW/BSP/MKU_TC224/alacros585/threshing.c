//------------------------------------------------------------------------------
#include "threshing.h"
//------------------------------------------------------------------------------
// функция задания аварийного отключения МСУ и ИРС
// !!! контроль вращения механизмов !!!
// плюс по превышениям частот сделать !!!
void EmergencyMSUandIRS()
{
  // кнопка QS джойстика более 2 секунд во втором положении
  // !!! доделать !!!
  DataX->Threshing.Signs.Bits.CmdOffMSU = 1;
}

//------------------------------------------------------------------------------
// управление включением МСУ и ИРС
void OnMSUandIRS(uint16_t Duration)
{
  // input struct for matlab MSUOn
  MSUOn_U.Engine_franch = InputX->Diesel.Freq;
  MSUOn_U.Bt_MSU        = InputX->HMI.Danger.Bits.MSU;
  MSUOn_U.In_ROAD       = InputX->HMI.Body.Bits.IsRoad;
  // только полное нажатие на стоп для молотилки
  MSUOn_U.Bt_STOP       = InputX->HMI.Joystick.Bits.Stop2;
  // важно добавил это
  MSUOn_U.NF_OFF        = true;
  MSUOn_U.In_IRS        = InputX->HMI.Body.Bits.IRSChopper;
  MSUOn_U.In_Volok      = InputX->HMI.Body.Bits.IRSRoll;

  // matlab MSU On function
  MSUOn_step();
  // output struct from matlab MSUOn
  OutputX->Threshing.Bits.MSUOn = MSUOn_Y.Out_MSU;
  if (true == MSUOn_Y.Out_MSU)
  {
    // ON MSU PWM
    OutputX->Threshing.MSU.Cnfg.Imax     = 1;
    OutputX->Threshing.MSU.Cnfg.Umax     = 24;
    OutputX->Threshing.MSU.Fact.F        = 500;
    OutputX->Threshing.MSU.Task.I        = 1;
    OutputX->Threshing.MSU.Task.Duty     = 100;
    OutputX->Threshing.MSU.Task.Duration = 100;
    DataX->Threshing.Signs.Bits.CmdOnMSU = true;
  }
  else
  {
    // Off MSU
    OutputX->Threshing.MSU.Cnfg.Imax     = 1;
    OutputX->Threshing.MSU.Cnfg.Umax     = 24;
    OutputX->Threshing.MSU.Fact.F        = 500;
    OutputX->Threshing.MSU.Task.I        = 0;
    OutputX->Threshing.MSU.Task.Duty     = 0;
    OutputX->Threshing.MSU.Task.Duration = 0;
    DataX->Threshing.Signs.Bits.CmdOnMSU = false;
  }
  OutputX->Waste.Signs.Bits.IRSOn = MSUOn_Y.Out_IRS;
  if (true == MSUOn_Y.Out_IRS)
  {
    OutputX->Waste.IRS.Cnfg.Imax     = 1;
    OutputX->Waste.IRS.Cnfg.Umax     = 24;
    OutputX->Waste.IRS.Fact.F        = 500;
    OutputX->Waste.IRS.Fact.I        = 1;
    OutputX->Waste.IRS.Task.Duty     = 100;
    OutputX->Waste.IRS.Task.Duration = 100;
  }
  else
  {
    OutputX->Waste.IRS.Cnfg.Imax     = 1;
    OutputX->Waste.IRS.Cnfg.Umax     = 24;
    OutputX->Waste.IRS.Fact.F        = 500;
    OutputX->Waste.IRS.Fact.I        = 0;
    OutputX->Waste.IRS.Task.Duty     = 0;
    OutputX->Waste.IRS.Task.Duration = 0;
  }
  //rtY.Out_polova;
  if (true == MSUOn_Y.Out_LS) RPU_LS_ON();
  // степ
  DataX->Threshing.MSUStep = MSUOn_Y.Out_N;
  //rtY.Out_NK_OFF;
  // horn is separate function
  if (1 == MSUOn_Y.Out_HONR)
    SetHorn(Duration);
  if (0 < MSUOn_Y.Command_eng)
    DieselForceSet(DIESELMSUSTART);
  else
    DieselUnForceSet();
  if (true == MSUOn_Y.IGN_KEY5)
    DieselBlock();
  else
    DieselUnBlock();
  // errors
  switch (MSUOn_Y.Out_AVAR)
  {
    case 0:
    {
      // no errors
      ErrorX->Threshing.Alls = 0;
    }
    break;
    case 1:
    {
      // Diesel not work
      ErrorX->Threshing.Bits.DieselOff = 1;
    }
    break;
    case 2:
    {
      // Roll And IRS
      ErrorX->Threshing.Bits.RollAndIRS = 1;
    }
    break;

    case 3:
    {
      // NK not OFF
      ErrorX->Threshing.Bits.NKNotOff = 1;
    }
    break;

    case 4:
    {
      // NotRollAndIRS
      ErrorX->Threshing.Bits.NotRollAndIRS = 1;
    }
    break;

    case 5:
    {
      // IsRoad
      ErrorX->Threshing.Bits.IsRoad = 1;
    }
    break;
  }

}

//------------------------------------------------------------------------------
// ручная регулировка частоты вращения молотильного барабана
void MSURegulator(void)
{
  // Inputs
  MSURegulator_U.In_AutoMode         = InputX->HMI.Display.Signs.Bits.DrumAuto;
  MSURegulator_U.In_IsRoad           = InputX->HMI.Body.Bits.IsRoad;
  MSURegulator_U.In_FaultSensor      = false;
  MSURegulator_U.In_OnMSU            = DataX->Threshing.Signs.Bits.CmdOnMSU;
  MSURegulator_U.In_OnSTOP           = InputX->HMI.Joystick.Bits.Stop1 ||
    InputX->HMI.Joystick.Bits.Stop2;
  // добавить сюда потом клавиши с дисплея обязательно
  MSURegulator_U.In_BtPlus           = InputX->HMI.Panel.Bits.DrumFreqUp;
  MSURegulator_U.In_BtMinus          = InputX->HMI.Panel.Bits.DrumFreqDown;
  MSURegulator_U.In_FreqThresherFact = InputX->Threshing.DrumFreq;
  MSURegulator_U.In_FreqDiesel       = InputX->Diesel.Freq;
  // коэф
  MSURegulator_U.In_Preg             = DataX->Threshing.KoefMSU;
  // процент скважности набора и сброса тоже будем задавать
  // step
  MSURegulator_step();
  // Outputs
  OutputX->Threshing.Bits.DrumPlus =  MSURegulator_Y.out_CmdPlus;
  if (true == MSURegulator_Y.out_CmdPlus)
  {
    // набираем давление
    OutputX->Threshing.DrumUp.Cnfg.Imax     = 1;
    OutputX->Threshing.DrumUp.Cnfg.Umax     = 24;
    OutputX->Threshing.DrumUp.Fact.F        = 500;
    OutputX->Threshing.DrumUp.Task.I        = 1;
    OutputX->Threshing.DrumUp.Task.T        = 100;
    OutputX->Threshing.DrumUp.Task.Duty     = DataX->Threshing.DutyUp;
    OutputX->Threshing.DrumUp.Task.Duration = 100;
  }
  else
  {
    // отменяем команды
    // переанализировать сигналы ПВМ !!!
    OutputX->Threshing.DrumUp.Cnfg.Imax     = 0;
    OutputX->Threshing.DrumUp.Cnfg.Umax     = 24;
    OutputX->Threshing.DrumUp.Fact.F        = 500;
    OutputX->Threshing.DrumUp.Task.I        = 0;
    OutputX->Threshing.DrumUp.Task.Duty     = 0;
    OutputX->Threshing.DrumUp.Task.Duration = 100;
  }
  OutputX->Threshing.Bits.DrumMinus =  MSURegulator_Y.out_CmdMinus;
  if (true == MSURegulator_Y.out_CmdMinus)
  {
    // сбрасываем давление
    OutputX->Threshing.DrumDown.Cnfg.Imax     = 1;
    OutputX->Threshing.DrumDown.Cnfg.Umax     = 24;
    OutputX->Threshing.DrumDown.Fact.F        = 500;
    OutputX->Threshing.DrumDown.Task.I        = 1;
    OutputX->Threshing.DrumDown.Task.T        = 100;
    OutputX->Threshing.DrumDown.Task.Duty     = DataX->Threshing.DutyDown;
    OutputX->Threshing.DrumDown.Task.Duration = 100;
  }
  else
  {
    // отменяем команды
    // переанализировать сигналы ПВМ
    OutputX->Threshing.DrumDown.Cnfg.Imax     = 0;
    OutputX->Threshing.DrumDown.Cnfg.Umax     = 24;
    OutputX->Threshing.DrumDown.Fact.F        = 500;
    OutputX->Threshing.DrumDown.Task.I        = 0;
    OutputX->Threshing.DrumDown.Task.Duty     = 0;
    OutputX->Threshing.DrumDown.Task.Duration = 100;
  }
  ErrorX->Threshing.Bits.ErrorInRegulator =
    (true == MSURegulator_Y.out_ErrCode) ? 1 : 0;
  if (true == MSURegulator_Y.out_CmdLS) RPU_LS_ON();
  OutputX->HMI.DrumFreqTask                   =
    MSURegulator_Y.out_FreqThresherTask;
  DataX->Threshing.Signs.Bits.MSURegBlock = (1 == MSURegulator_Y.Blok) ? 1 : 0;
  DataX->Threshing.DrumFreqTaskInter = MSURegulator_Y.Zad_reg;
}

//------------------------------------------------------------------------------
