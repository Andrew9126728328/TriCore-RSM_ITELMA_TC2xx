//------------------------------------------------------------------------------
#include "middleware.h"
#include "harvester.h"
#include "bsp.h"
#include "can_protocol_detect.h"
//------------------------------------------------------------------------------
void MiddleWareInital(void)
{
  GST_initialize();
}

//------------------------------------------------------------------------------
void MiddleWareStep(void)
{
  InData();
  GST_step();
//  OutDebugData();
  OutData();
}

//------------------------------------------------------------------------------
// InData function - prepare data for next STEP in application layer
void InData(void)
{
  // prepare data for GST apps
  // main mode for GST (on PWN or off PWM)
  GST_U.inNetRegim            = (0x01 == tcu_command.mode_cmd) ? 1 : 0;
  // start of calibration
  GST_U.inNetRegimCalibr      = (0x02 == tcu_command.mode_cmd) ? 1 : 0;
  // command for joystick position
  // drive position
  GST_U.inNetComND            = 0; //(0x01 == tcu_command.calibration_cmd) ? 1 : 0;
  // rear position
  GST_U.inNetComNR            = 0;//(0x03 == tcu_command.calibration_cmd) ? 1 : 0;
  // neutral position from Rear or Drive
  GST_U.inNetComRN            = 0;//(0x02 == tcu_command.calibration_cmd) ? 1 : 0;
  GST_U.inNetComDN            = 0;//(0x02 == tcu_command.calibration_cmd) ? 1 : 0;
  // microswitch for neutral position
  GST_U.inExtNeytral          = (0x01 == tcu_data.inputs.di[DI_1_13].val) ? 1 : 0;
  // current joystick position
  GST_U.inExtAngleGst         = tcu_data.inputs.ai[U6_2_16].val;
  // work with memory
  // exist calibration sign in memory
  GST_U.InMemGstKallOk        = 1;
  // range for joystick position in memory
  GST_U.inMemDMin             = tcu_calibration.d_zero  * 10;
  GST_U.inMemDMax             = tcu_calibration.d_max   * 10;
  GST_U.inMemRMin             = tcu_calibration.r_zero  * 10;
  GST_U.inMemRMax             = tcu_calibration.r_min   * 10;
  // range for current in PWM from memory
  GST_U.inMemIMax             = tcu_calibration.pwm_curr_max;
  GST_U.inMemIMin             = tcu_calibration.pwm_curr_min;
  // Error in low layer
  // for next develop
  GST_U.inExtNotStatePlaceGst = 0;
  GST_U.inExtNotGstFront      = 0;
  GST_U.inExtNotGstBack       = 0;
  GST_U.inExtGstStopSign      = 0;
  GST_U.inExtGstFiltrPump     = 0;
  // part of speed
  GST_U.inNetLimitSpeed       = tcu_command.percent_of_max_speed;

}

//------------------------------------------------------------------------------
// OutDebugData function - prepare data after STEP for DEBUG information
void OutDebugData(void)
{
  can_message_t can_message;
  // all DI signals from MKU
  can_message.canID = 0x00FF52E3;
  can_message.dlc   = 8;
  can_message.ext   = 1;
  can_message.data16[0] = 0xFF00;
  can_message.data16[1] = GST_Y.outNetErrGst;
  can_message.data16[2] = (uint16_t)(GST_Y.outExtAGstFront);
  can_message.data16[3] = (uint16_t)(GST_Y.outExtAGstBack);
  RSM_write(dd_CAN, (void*)&can_message, CAN_1);

}

//------------------------------------------------------------------------------
// OutData function - prepare data after STEP in application layer
void OutData(void)
{
  // stop light
  tcu_data.outputs.dout[CTRL_2_01].setpoint = (1 == GST_Y.outExtSignGstStop) ? 1 : 0;
  // PWM for drive
  tcu_data.outputs.pwm[PWM_1_1].setpoint = (uint16_t)(GST_Y.outExtAGstFront);
  // PWM for rear
  tcu_data.outputs.pwm[PWM_1_2].setpoint = (uint16_t)(GST_Y.outExtAGstBack);
  // write to memory
  if (1 == GST_Y.outMemGstCallOk)
  {
    //
    //Mem.DMax = GST_Y.outMemGstDMax;
    //Mem.DMin = GST_Y.outMemGstDMin;
    //Mem.RMin = GST_Y.outMemGstRMin;
    //Mem.RMax = GST_Y.outMemGstRMax;
    // plus for Imax Imin for PWM  TASK FOR NEXT
  }
  // óñïåøíûé òåêóùèé øàã êàëèáğîâêè
  //GST_Y.outNetGstCallNext;

  // preform output CAN message
  // mode for GST
  tcu_control.mode                   = GST_Y.outNetRegimGst;
  // Status for calibration
  tcu_control.calibration->status    = GST_Y.outMemGstCallOk;
  // neutral for joystick
  tcu_control.zero                   = GST_Y.outNetSignGstNeytral;
  // for direction
  if (1 == GST_Y.outNetSignGstFront)
    tcu_control.direction              = 0x01;
  else if (1 == GST_Y.outNetSignGstBack)
    tcu_control.direction              = 0x02;
  else if (1 == GST_Y.outNetSignGstNeytral)
    tcu_control.direction              = 0x03;
  else
    tcu_control.direction              = 0x00;
  // value from EF04
  // output to EF04
  // current position for joystick
  tcu_control.joystick                = (uint16_t)(GST_Y.outNetAngleGstAGR / 10);
  // calibration position for Drive Max
  //tcu_calibration.d_max               = (uint16_t)(GST_Y.outMemGstDMax);
  // calibration position for Drive Min
  //tcu_calibration.d_zero              = (uint16_t)(GST_Y.outMemGstDMin);
  // calibration position for Rear Min
  //tcu_calibration.r_min               = (uint16_t)(GST_Y.outMemGstRMin);
  // calibration position for Rear Max
  //tcu_calibration.r_zero              = (uint16_t)(GST_Y.outMemGstRMax);

  // îøèáêè ïî ÃÑÒ
  //lbError->Caption = IntToHex(GST_Y.outNetErrGst);
  send_signal(SIG_DO_UPDATE);
}
//------------------------------------------------------------------------------
// çàäàíèå ñ îòëàäî÷íîé ïğîãğàììû
int MiddleWareCANSend(const can_message_t *can_message)
{
  if ( 0x00FF52F9 == can_message->canID)
  {
    //OutputX->Product.Bits.CloseRoof = 1;
    if (0xFFFF == can_message->data16[0])
    {
      ;
    }
  }
  return 0;
}
