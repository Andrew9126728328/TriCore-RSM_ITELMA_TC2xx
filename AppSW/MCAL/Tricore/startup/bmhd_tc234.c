/*
 * bmhd.c
 *
 *  Created on: 13 рту. 2020 у.
 *      Author: 037512
 *      Revision for TC234
 */

/*
* BMHD is needed to correct download and run the application via debugger
* They will be changed after reboot via reset
*/

#pragma section ".bmhd_0xa0000000"

unsigned int RSM_BootModeHeader_0[] = {
/*
* CRC calculated on https://crccalc.com/
* BMHD0
* Bootloader starts
* BMHD0 will be changed after downloading the new bootloader from firmware.
*/
     0x80080020,                 /* STADBM first user code at 0x80080020h */
     0xb3590060,                 /* BMI = 0060h BMHDID = B359h Alternate Boot Mode (ABM) */
     0x80000000,                 /* ChkStart */
     0x8000000f,                 /* ChkEnd */
     0xBE8CE6B2,                 /* CRCrange */
     0x4173194D,                 /* !CRCrange */
     0x97A665D4,                 /* CRChead */
     0x68599A2B                  /* !CRChead */

};

#pragma section
#pragma section ".bmhd_0xa0020000"
unsigned int RSM_BootModeHeader_1[] = {
/*
* BMHD1
* FirmWare starts
* BMHD1 will be changed after copying  the firmware from copy.
*/
    0x00000000u,                 /* STADBM first user code at 0x8000 0020h */
    0xb3590070u,                 /* BMI = 0070h BMHDID = B359h */
    0x00000000u,                 /* ChkStart */
    0x00000000u,                 /* ChkEnd */
    0x00000000u,                 /* CRCrange */
    0x00000000u,                 /* !CRCrange */
    0x791eb864u,                 /* CRChead */
    0x86e1479bu                  /* !CRChead */
};

#pragma section
#pragma section ".bmhd_0xa000FFE0"

unsigned int RSM_BootModeHeader_2[] = {
/*
* BMHD2
* A copy of FirmWare starts
* BMHD2 will be changed after downloading the copy of firmware.
*/
    0x00000000u,                 /* STADBM first user code at 0x8000 0020h */
    0xb3590070u,                 /* BMI = 0070h BMHDID = B359h */
    0x00000000u,                 /* ChkStart */
    0x00000000u,                 /* ChkEnd */
    0x00000000u,                 /* CRCrange */
    0x00000000u,                 /* !CRCrange */
    0x791eb864u,                 /* CRChead */
    0x86e1479bu                  /* !CRChead */
};

#pragma section
#pragma section ".bmhd_0xa001FFE0"
unsigned int RSM_BootModeHeader_3[] = {

/*
* BMHD3
* Last line of safety!
* If we are here, it all crashed!
* For escape we will Bootstrap Loader.
* We will need Infineon MemTool.
* To connect MemTool via Bootstrap Loader, the value of HWCFG [3] must be high.
* Before connecting, restart the microcontroller.
* After the connection is established, download the new firmware to the microcontroller.
*
* To connect a debugger in this case.
* The value of HWCFG [3] must be low.
* The value of HWCFG [4,5] must be high,high.
* To connecting, restart the microcontroller.
*
*/

/* BMHD for ASC0 Bootloader */
     0x00000000u,                 /* STADBM first user code at 0x8000 0020h */
     0xb3590030u,                 /* BMI = 0030h BMHDID = B359h ASC0 Bootstrap Loader P15.2/3*/
     0x00000000u,                 /* ChkStart */
     0x00000000u,                 /* ChkEnd */
     0x00000000u,                 /* CRCrange */
     0x00000000u,                 /* !CRCrange */
     0x2458DD90u,                 /* CRChead */
     0xDBA7226Fu                  /* !CRChead */
};

#pragma section
