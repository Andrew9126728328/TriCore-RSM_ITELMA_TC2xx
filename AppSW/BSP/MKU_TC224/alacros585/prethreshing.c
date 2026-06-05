//------------------------------------------------------------------------------
#include <alacros585/prethreshing.h>
//------------------------------------------------------------------------------
// временно по наклонке тут
void OnNK(uint16_t Duration)
{
  NK_ON_U.In_MSU     = OutputX->Threshing.Bits.MSUOn;
  NK_ON_U.In_Mode    = true;
  NK_ON_U.In_NK_ON   = InputX->PreThreshing.Bits.NKOn;
  NK_ON_U.In_NK_OFF  = InputX->PreThreshing.Bits.NKOff;
  NK_ON_U.In_Road    = InputX->HMI.Body.Bits.IsRoad;
  NK_ON_U.In_VKL_NK  = InputX->HMI.Danger.Bits.NK;
  NK_ON_U.In_W       = InputX->Diesel.Freq;
  NK_ON_U.In_chair   = DataX->Safety.Chair.Signs.Bits.ChairOutput;
  NK_ON_U.AVAR_NK    = false;
  NK_ON_U.QS         = InputX->HMI.Joystick.Bits.Stop1 || InputX->HMI.Joystick.Bits.Stop2;
  NK_ON_U.RED_STOP   = false;
  NK_ON_step();
  ErrorX->Prethreshing.Alls = NK_ON_Y.ERROR;
  if (1 == NK_ON_Y.Horn)
    SetHorn(Duration);
  if (true == NK_ON_Y.Ign_KEY5)
    DieselBlock();
  //NK_ON_Y.Out_MOTO_ON;
  if (true == NK_ON_Y.Out_vkl_LS) RPU_LS_ON();
  OutputX->PreThreshing.Signs.Bits.NKOn  = NK_ON_Y.Out_vkl_NK;
  OutputX->PreThreshing.Signs.Bits.NKOff = NK_ON_Y.Out_vikl_NK;
  if (0 < NK_ON_Y.Out_midle)
    DieselForceSet(DIESELMSUSTART);
  else
    DieselUnForceSet();
  DataX->PreThreshing.Stat = NK_ON_Y.Statnk;
}

//------------------------------------------------------------------------------
