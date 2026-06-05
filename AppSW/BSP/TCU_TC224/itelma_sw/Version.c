//**************************************************************************************************
// @Module        cpu
// @Filename      Version.c
//--------------------------------------------------------------------------------------------------
// @Description   Version
//--------------------------------------------------------------------------------------------------
// @Notes         The constants in this file are processor-independent.
//--------------------------------------------------------------------------------------------------
// @Version       1.0.0
//--------------------------------------------------------------------------------------------------
// @Date          11.09.2017
//--------------------------------------------------------------------------------------------------
// @History       Version  Author    Comment
//                1.0.0    Semenov   First release.
//**************************************************************************************************
#pragma section ".user_def_ver_crc"
unsigned char Nulls2[12]={0,0,0,0,0,0,0,0,'0','0','0','0'};
const unsigned char Datetime_compilation[] = __DATE__ __TIME__;
unsigned char Nulls1[4]={0,0,0,0};
const unsigned int Datetime_compilation_UNIX = 1533197501;
unsigned char Version[4]="H101";
#if 0
unsigned char Version[4]="HR01";
const unsigned int Datetime_compilation =  0x11223344;
unsigned char Nulls[4]={0,0,0,0};
#endif
#pragma section

