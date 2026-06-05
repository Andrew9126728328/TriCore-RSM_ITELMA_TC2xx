//**************************************************************************************************
// @Module        CCP
// @Filename      CCPMonitor.c
//--------------------------------------------------------------------------------------------------
// @Description   This file contains functions for processing CCP in slave device.
//                Functions of CAN driver are used to transmit and receive CAN messages.
//
//                Abbreviations:
//                  CRO - Command Receive Object
//                  CRM - Command Return Message
//                  DAQ - Data Acquisition
//                  DTO - Data Transmission Object
//                  ECU - Electronic Control Unit
//                  MO  - Message Object
//                  MTA - Memory Transfer Address
//                  ODT - Object Descriptor Table
//                  RP  - Reference Page
//                  WP  - Work Page
//
//                Global (public) functions:
//                  _InitCCPMonitor()
//                  vProcessCCPCmd()
//                  _DAQprocessor()
//                  CCP_vSaveCalibrationData()
//
//                Local (private) functions:
//                  CCP_vInitGlobalVariables()
//                  CCP_vResetDAQList()
//                  CCP_vResetDAQ()
//                  CCP_vResetCCPMonitor()
//                  CCP_vFillPtrFromCANObj()
//                  CCP_vFillCANObjFromPtr()
//                  CCP_AddressRangeInSlaveDevIdArea()
//                  CCP_AddressRangeInDebugArea()
//                  CCP_AddressRangeInCalibrationArea()
//                  CCP_vSaveRecalcRomChecksum()
//
//                Local (private) functions: CCP commands:
//                  CCP_vProcessUnknownCMD()
//                  CCP_vProcessCMDConnect()
//                  CCP_vProcessCMDSetMTA()
//                  CCP_vProcessCMDDnload()
//                  CCP_vProcessCMDUpload()
//                  CCP_vProcessCMDTest()
//                  CCP_vProcessCMDStartStop()
//                  CCP_vProcessCMDDisconnect()
//                  CCP_vProcessCMDStartStopAll()
//                  CCP_vProcessCMDGetActiveCalPage()
//                  CCP_vProcessCMDSetSStatus()
//                  CCP_vProcessCMDGetSStatus()
//                  CCP_vProcessCMDBuildChksum()
//                  CCP_vProcessCMDShortUp()
//                  CCP_vProcessCMDClearMemory()
//                  CCP_vProcessCMDSelectCalPage()
//                  CCP_vProcessCMDGetSeed()
//                  CCP_vProcessCMDUnlock()
//                  CCP_vProcessCMDGetDAQSize()
//                  CCP_vProcessCMDSetDAQPtr()
//                  CCP_vProcessCMDWriteDAQ()
//                  CCP_vProcessCMDExchangeID()
//                  CCP_vProcessCMDProgram()
//                  CCP_vProcessCMDMove()
//                  CCP_vProcessCMDGetCCPVersion()
//                  CCP_vProcessCMDDiagService()
//                  CCP_vProcessCMDActionService()
//                  CCP_vProcessCMDProgram6()
//                  CCP_vProcessCMDDnload6()

//**************************************************************************************************
// Project Includes
//**************************************************************************************************

#include "ccp.h"  // Native header
                         // get configuration and read parameters of calibration RAM and ROM
//#include "rom_crc32.h"   // To count flash checksum after saving calibration data
//#include "Flash.h"       // To get flash page size
//#include "flashmem.h"    // To write recalculated flash checksum into the flash
//#include "flashload.h"   // To execute external functions


//**************************************************************************************************
// Definitions of global (public) variables
//**************************************************************************************************

// Can Calibration Protocol enable flag
 volatile uint8_t osCCPENABLE;

// Global active page flag: TRUE - Work page; FALSE - Reference page
// Referenced in MSE DA as well
uint8_t bWrkPage;
uint8_t osCOPYWPTORP;
//**************************************************************************************************
// Definitions of local (private) constants
//**************************************************************************************************
#define CCP_FOR_MASTER	1
// Defines for CCP Master
#if CCP_FOR_MASTER == 1
# define ETAS_PCMCIA_INCA54 // CCP Master is INCA v5.4 through ETAS PCMCIA
#endif
#if CCP_FOR_MASTER == 2
# define ELCAR_USB          // CCP Master is INCA through ELCAR USB
#endif
// NB: Otherwise CCP Master is INCA v5.3 through ETAS PCMCIA (default)

#define OFF     (0)
#define ON     (1)

// Defines for other CCP Configuration
#define CCP_MAIN_VER_IMPL     (0x02) // Main Protocol version as implemented
#define CCP_RELEASE_VER_IMPL  (0x01) // Release within version as implemented
#define CCP_SLAVE_DEV_ID_TYPE (0x00) // Data type qualifier of slave device ID
#define CCP_RES_PROT_MSK_VAL  (0x00) // Resource Protection Mask Value

// Defines for CCP commands (1st CRO byte)
#define CCP_CMD_CONNECT             (0x01) // Connect
#define CCP_CMD_DISCONNECT          (0x07) // Disconnect
#define CCP_CMD_SET_MTA             (0x02) // Set Memory Transfer Address
#define CCP_CMD_GET_CCP_VER         (0x1B) // Get Implemented Version of CCP
#define CCP_CMD_EXCHANGE_ID         (0x17) // Exchange Station Identifications
#define CCP_CMD_UPLOAD              (0x04) // Data Upload
#define CCP_CMD_SHORT_UPLD          (0x0F) // Short Upload
#define CCP_CMD_DNLOAD              (0x03) // Data Download
#define CCP_CMD_DNLOAD_6            (0x23) // Data Download 6 bytes
#define CCP_CMD_SELECT_CAL_PAGE     (0x11) // Select Calibration Data Page
#define CCP_CMD_GET_ACTIVE_CAL_PAGE (0x09) // Get currently active Calibration Page
#define CCP_CMD_MOVE                (0x19) // Move memory block
#define CCP_CMD_GET_S_STATUS        (0x0D) // Get Session Status
#define CCP_CMD_SET_S_STATUS        (0x0C) // Set Session Status
#define CCP_CMD_BUILD_CHKSUM        (0x0E) // Build Checksum
#define CCP_CMD_GET_DAQ_SIZE        (0x14) // Get Size of DAQ list
#define CCP_CMD_SET_DAQ_PTR         (0x15) // Set DAQ list pointer
#define CCP_CMD_WRITE_DAQ           (0x16) // Write DAQ list entry
#define CCP_CMD_START_STOP          (0x06) // Start / Stop Data transmission
#define CCP_CMD_START_STOP_ALL      (0x08) // Start / Stop Synchronized Data transmission
#define CCP_CMD_ACTION_SERVICE      (0x21) // Action Service

// Defines for CCP DTO IDs (1st DTO byte)
#define CCP_ID_DTO_CRM (0xFFU) // DTO contains a Command Return Message
#define CCP_ID_DTO_EVM (0xFEU) // DTO contains a Event Message
// NB: Other DTO are DAQ messages and its IDs are equal to numbers of appropriate ODT accordingly

// Defines for CCP error codes (2nd DTO-CRM byte)
#define CCP_ERR_ACKNOWLEDGE        (0x00) // Acknowledge (no error)
#define CCP_ERR_COLD_START_REQUEST (0x20) // Cold start request
#define CCP_ERR_UNKNOWN_COMMAND    (0x30) // Unknown command
#define CCP_ERR_PARAM_OUT_RANGE    (0x32) // Parameter(s) out of  range
#define CCP_ERR_ACCESS_DENIED      (0x33) // Access denied
#define CCP_ERR_OVERLOAD           (0x34) // Overload
#define CCP_ERR_RESOURCE_NOT_AVAIL (0x36) // Resource/function not available

#define CCP_ERR_DISCONECT			(0x10)

// Defines for DAQ
#define CCP_DAQ_LIST_MAX_NUM  (3) // Total number of DAQ lists [0..4]
#define CCP_DAQ_LIST_SIZE    (50) // Number of ODT per DAQ list
#define CCP_ODT_SIZE          (7) // Number of Elements per ODT
// NB: DAQ structures (1 DAQ list with 20 ODTs with 7 elements each)

// Defines for Action Service
#define CCP_ACT_SRV_CALIBRATION 0x03

// Other CCP Defines
#define CCP_MAX_CMD_NUM            (0x23) // Last number of CCP command
#define CCP_CHKSUM_SIZE               (2) // Size of check sum is 2 bytes (last)
#define CCP_LAST_BYTE_OF_SIZE_MOVE    (5) // Last byte of parameter "size of DB" in CMD MOVE
#define CCP_MAX_SENT_BYTES            (6) // Max number of bytes which could be sent by 1 object (sending)
#define CCP_SS_CAL                 (0x01) // Calibration data initialized, bit 0 of session status byte
#define CCP_SS_DAQ                 (0x02) // DAQ list(s) initialize,  bit 1 of session status byte
#define CCP_MES_DATA_SIZE             (8) // Size of data filed of Message Object



//**************************************************************************************************
// Declarations of local (private) data types
//**************************************************************************************************

// For work with status byte in GET_S_STATUS и SET_S_STATUS commands
typedef union {
    struct {
    	uint8_t bCAL     : 1; // Bit 0 - Calibration data initialized
        uint8_t bDAQ     : 1; // Bit 1 - DAQ list(s) initialized
        uint8_t bRESUME  : 1; // Bit 2 - Request to save DAQ setup during shutdown in ECU
        uint8_t          : 3; // Bit [3..5] - Reserved
        uint8_t bSTORE   : 1; // Bit 6 - Request to save calibration data during shut-down in ECU
        uint8_t bRUN     : 1; // Bit 7 - Session in progress
    } B;                 // Flags of 8-bit session status register
    uint8_t REG;              // 8-bit session status register
} stCAN_SESSION_STATUS;

// Object Descriptor (OD): 1 element of the ODT
typedef struct {
    uint8_t* pubAddr;   // Address of DAQ element
    uint8_t  ubSize;    // Size of DAQ element in bytes {1, 2, 4}
    uint8_t  ubAddrExt; // Address extension of DAQ element
} stDAQ_ODT_Element_type;

// ODT type
typedef stDAQ_ODT_Element_type stODT_type[CCP_ODT_SIZE];

// DAQ list parameters
typedef struct {
    bool blDAQIsRunning;             // If TRUE then DAQ process for the list is running
    bool blPrepared;                 // If TRUE then the list is ready to start DAQ process
    uint16_t  usDAQRatePrescaler;            // Transmission rate prescaler
    uint16_t  usDAQRatePrescalerCtr;         // Counter for usDAQRatePrescaler
    uint8_t   ubDAQLastODTNum;               // Specifies which ODTs [0..LastODT] of this DAQ list should be transmitted
    uint8_t   ubDAQEventChannel;             // Number of event channel
    uint16_t  uwDAQCANID;                    // CAN ID for MO servicing this DAQ list
    uint8_t   ubCANMO;                       // Number of МО servicing this DAQ list
    //uint16_t  volatile __far* puwCANMOAR;    // Address of CAN MOAR register
    stODT_type ODTs[CCP_DAQ_LIST_SIZE]; // Every DAQ list contains 20 ODTs of 7 elements each
} stDAQ_LIST_PARAM;

// Constant parameters for initialization
typedef struct {
    uint8_t  ubCANMO;                    // Number of МО servicing this DAQ list
    //uint16_t volatile __far* puwCANMOAR; // Address of CAN MOAR register
} stDAQ_LIST_CONST_PARAM;

typedef union	STRUCTURED_UNION_tag
{
		struct
		{
			uint8_t	byte[8];
		} bytes;
		uint64_t	frame;
} STRUCTURED_FRAME_TYPE;


//**************************************************************************************************
// Definitions of local (private) constants
//**************************************************************************************************

// Constant parameters for every DAQ list: МО and its MOAR
// (CAN_MOARxH aren't used as 11-bit standard ID is used)
static const stDAQ_LIST_CONST_PARAM DAQListsConsts[CCP_DAQ_LIST_MAX_NUM] = {{CCP_DAQ_0_MO_NUM/*, &CAN_MOAR10H.U*/},
                                                                            {CCP_DAQ_1_MO_NUM/*, &CAN_MOAR11H.U*/},
                                                                            {CCP_DAQ_2_MO_NUM/*, &CAN_MOAR12H.U*/},
                                                                            {CCP_DAQ_3_MO_NUM/*, &CAN_MOAR13H.U*/},
                                                                            {CCP_EMU_4_MO_NUM/*, &CAN_MOAR14H.U*/}};
static const uint8_t ubDeviceId[] = CCP_SLAVE_DEV_ID;      // Slave device ID
static const uint8_t ubDeviceIdLen = sizeof(ubDeviceId);   // Length of slave device ID in bytes
//static const uint8_t ubResAvMsk = CCP_SS_CAL | CCP_SS_DAQ; // Resource Availability Mask
static const uint8_t ubResAvMsk = CCP_SS_DAQ; // Resource Availab



//**************************************************************************************************
// Definitions of static global (private) variables
//**************************************************************************************************

// Common semaphore for CCP global functions
static volatile int16_t semaphoreCCP;

// To work with status byte in GET_S_STATUS and SET_S_STATUS commands
static stCAN_SESSION_STATUS CANSessionStatus;


// Content of received MO
static can_message_t stCANObjRXContent;

// Content of transmit MO
static can_message_t stCANObjTXContent;

// Parameters of every DAQ list
static stDAQ_LIST_PARAM DAQLists[CCP_DAQ_LIST_MAX_NUM];

// Source pointer
static uint8_t* pubMTAPtr0;

// Destination pointer
static uint8_t*  pubMTAPtr1;

// Depends on the slave controller's organization, may identify a switchable memory bank or a memory segment
static uint8_t ubMTAAddressExtension;

// Pointer to calibration page (RP or WP)
static uint8_t* pubCalPageAddr;

// DAQ list number
static uint8_t ubDAQElemIdx;

// ODT number
static  uint8_t ubDAQODTIdx;

// Element number within ODT
static  uint8_t ubDAQListIdx;

// Request to save calibration data
static  bool bSaveCalibDataRequest;

// Calibration active flag
static  bool CCP_bCalibration;

// Local active page flag: TRUE - Work page; FALSE - Reference page
static  bool CCP_bWrkPage;

// CCP connected flag: TRUE - connected; FALSE - disconnected
static  bool CCP_bConnected;

// CCP disconnect request
static  bool CCP_bDisconnectRequest;

// Element number within ODT
static  uint8_t Inca_Type = 0;			//0 - 5.4, 1 - 7.2
//**************************************************************************************************
// Prototypes of local (private) functions
//**************************************************************************************************


static void CCP_vInitGlobalVariables(void);

static void CCP_vResetDAQList(const uint8_t ubDAQListNum);

static void CCP_vResetDAQ(void);

static void CCP_vResetCCPMonitor(void);

static void CCP_vFillPtrFromCANObj(uint8_t** const pubPtr,
                                   can_message_t* const CANObj,
                                   const uint8_t ubCANLastByteOfAddr);

static void CCP_vFillCANObjFromPtr(can_message_t* const CANObj,
                                   uint8_t** const pubPtr,
                                   const uint8_t ubCANLastByteOfAddr);


static bool CCP_AddressRangeInSlaveDevIdArea(const uint32_t ulAddrStart,
                                                const uint32_t ulAddrEnd);

static bool CCP_AddressRangeInDebugArea(const uint32_t ulAddrStart,
                                           const uint32_t ulAddrEnd);

static bool CCP_AddressRangeInCalibrationArea(const uint32_t ulAddrStart,
                                                 const uint32_t ulAddrEnd);

//static void CCP_vSaveRecalcRomChecksum(void);
const uint32 ccp_test_const= 0x12345678;
// CCP commands
static uint8_t CCP_vProcessUnknownCMD(void);
static uint8_t CCP_vProcessCMDConnect(void);
static uint8_t CCP_vProcessCMDSetMTA(void);
static uint8_t CCP_vProcessCMDDnload(void);
static uint8_t CCP_vProcessCMDUpload(void);
//static uint8_t CCP_vProcessCMDTest(void);
static uint8_t CCP_vProcessCMDStartStop(void);
static uint8_t CCP_vProcessCMDDisconnect(void);
//static uint8_t CCP_vProcessCMDStartStopAll(void);
//static uint8_t CCP_vProcessCMDGetActiveCalPage(void);
//static uint8_t CCP_vProcessCMDSetSStatus(void);
//static uint8_t CCP_vProcessCMDGetSStatus(void);
//static uint8_t CCP_vProcessCMDBuildChksum(void);
//static uint8_t CCP_vProcessCMDShortUp(void);
//static uint8_t CCP_vProcessCMDClearMemory(void);
//static uint8_t CCP_vProcessCMDSelectCalPage(void);
//static uint8_t CCP_vProcessCMDGetSeed(void);
//static uint8_t CCP_vProcessCMDUnlock(void);
static uint8_t CCP_vProcessCMDGetDAQSize(void);
static uint8_t CCP_vProcessCMDSetDAQPtr(void);
static uint8_t CCP_vProcessCMDWriteDAQ(void);
static uint8_t CCP_vProcessCMDExchangeID(void);
//static uint8_t CCP_vProcessCMDProgram(void);
//static uint8_t CCP_vProcessCMDMove(void);
static uint8_t CCP_vProcessCMDGetCCPVersion(void);
//static uint8_t CCP_vProcessCMDDiagService(void);
//static uint8_t CCP_vProcessCMDActionService(void);
//static uint8_t CCP_vProcessCMDProgram6(void);
//static uint8_t CCP_vProcessCMDDnload6(void);

// Table of pointers to functions processing CCP commands
static uint8_t (* const pvProcessCMDFunctions[CCP_MAX_CMD_NUM + 1U])(void) = {
    CCP_vProcessUnknownCMD,          // CMD code 0x00, not defined
    CCP_vProcessCMDConnect,          // CMD code 0x01	ok
    CCP_vProcessCMDSetMTA,           // CMD code 0x02
    CCP_vProcessCMDDnload,           // CMD code 0x03
    CCP_vProcessCMDUpload,           // CMD code 0x04
	CCP_vProcessUnknownCMD,	//CCP_vProcessCMDTest,             // CMD code 0x05
    CCP_vProcessCMDStartStop,        // CMD code 0x06
    CCP_vProcessCMDDisconnect,       // CMD code 0x07	ok
	CCP_vProcessUnknownCMD,	//CCP_vProcessCMDStartStopAll,     // CMD code 0x08
	CCP_vProcessUnknownCMD,	//CCP_vProcessCMDGetActiveCalPage, // CMD code 0x09
    CCP_vProcessUnknownCMD,          // CMD code 0x0A, not defined
    CCP_vProcessUnknownCMD,          // CMD code 0x0B, not defined
	CCP_vProcessUnknownCMD,	//CCP_vProcessCMDSetSStatus,       // CMD code 0x0C
	CCP_vProcessUnknownCMD,	//CCP_vProcessCMDGetSStatus,       // CMD code 0x0D
	CCP_vProcessUnknownCMD,	//CCP_vProcessCMDBuildChksum,      // CMD code 0x0E
	CCP_vProcessUnknownCMD,	//CCP_vProcessCMDShortUp,          // CMD code 0x0F
	CCP_vProcessUnknownCMD,	//CCP_vProcessCMDClearMemory,      // CMD code 0x10
	CCP_vProcessUnknownCMD,	//CCP_vProcessCMDSelectCalPage,    // CMD code 0x11
	CCP_vProcessUnknownCMD,	//CCP_vProcessCMDGetSeed,          // CMD code 0x12
	CCP_vProcessUnknownCMD,	//CCP_vProcessCMDUnlock,           // CMD code 0x13
    CCP_vProcessCMDGetDAQSize,       // CMD code 0x14
    CCP_vProcessCMDSetDAQPtr,        // CMD code 0x15
    CCP_vProcessCMDWriteDAQ,         // CMD code 0x16
    CCP_vProcessCMDExchangeID,       // CMD code 0x17
	CCP_vProcessUnknownCMD,	//CCP_vProcessCMDProgram,          // CMD code 0x18
	CCP_vProcessUnknownCMD,	//CCP_vProcessCMDMove,             // CMD code 0x19
    CCP_vProcessUnknownCMD,          // CMD code 0x1A, not defined
    CCP_vProcessCMDGetCCPVersion,    // CMD code 0x1B	ok
    CCP_vProcessUnknownCMD,          // CMD code 0x1C, not defined
    CCP_vProcessUnknownCMD,          // CMD code 0x1D, not defined
    CCP_vProcessUnknownCMD,          // CMD code 0x1E, not defined
    CCP_vProcessUnknownCMD,          // CMD code 0x1F, not defined
	CCP_vProcessUnknownCMD,	//CCP_vProcessCMDDiagService,      // CMD code 0x20
	CCP_vProcessUnknownCMD,	//CCP_vProcessCMDActionService,    // CMD code 0x21
	CCP_vProcessUnknownCMD,	//CCP_vProcessCMDProgram6,         // CMD code 0x22
	CCP_vProcessUnknownCMD	//CCP_vProcessCMDDnload6           // CMD code 0x23
};


//**************************************************************************************************
//==================================================================================================
// Global (public) functions
//==================================================================================================
//**************************************************************************************************



//**************************************************************************************************
// @Function      _InitCCPMonitor()
//--------------------------------------------------------------------------------------------------
// @Description   Initializes CAN [rf1], global variables [rf2], fills CRM [rf3], then initializes
//                Calibration RAM [rf4], resets CCP Monitor [rf5].
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//                Should be called in general initialization function.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
void _InitCCPMonitor(void)
{
	TaskHandle_t xCCPprocessor = NULL;

    CCP_vInitGlobalVariables();                                                               // rf2

    stCANObjTXContent.data8[0] = CCP_ID_DTO_CRM;                                             // rf3

//    CalRAM_Init();                                                                            // rf4
//    CalRAM_Clean();
//    pubCalPageAddr = (uint8_t*)uwRPSTART;			// FIXME
    CCP_bWrkPage = 0;
    bWrkPage = 0;
    CCP_bCalibration = 1;
    CCP_bConnected = 0;
    CCP_bDisconnectRequest = 0;
/*    for(uint8_t MO_daq=0;MO_daq<CCP_DAQ_LIST_MAX_NUM;MO_daq++)
    {
    	API_CAN_Init_MO(DAQListsConsts[MO_daq].ubCANMO, CCP_CAN_NODE_NUM);
    }*/
    CCP_vResetCCPMonitor();
//    if (pdTRUE != xTaskCreate(_DAQprocessor,"CCPproc",configMINIMAL_STACK_SIZE * 2,(void *) NULL,tskIDLE_PRIORITY + 3,&xCCPprocessor))
//    {
//
//    }
    // rf5
} // end of _InitCCPMonitor()


//**************************************************************************************************

//API_CAN_Thread_HexFlash(uint32_t const MsgId,
//						uint32_t const Buffer8_Addr
//						)
//{
//	API_CAN_Thread_CCP(MsgId, Buffer8_Addr);
//}
//
//void API_CAN_Thread_CCP(uint32_t const MsgId,
//						uint32_t const Buffer8_Addr
//						) // Action Call
//{
//	STRUCTURED_FRAME_TYPE pFrameData;
//
//	// Close semaphore -> capture code
//    semaphoreCCP++;
//    // If code is free
//    if (0 == semaphoreCCP)
//    {
//        // If CCP is enabled
//        if (osCCPENABLE)
//        {
//        	uint8_t *pData=NULL;
//        	pData=Buffer8_Addr;
//        	for (uint8_t cnt=0;cnt<8;cnt++)
//        	{
//        		pFrameData.bytes.byte[cnt]=pData[cnt];
//        	}
//        	if (pFrameData.frame != stCANObjRXContent.frame)
//            {
//            			stCANObjRXContent.frame=pFrameData.frame;
// 						stCANObjRXContent.id = MsgId;
//                        out_data[1] = CCP_ERR_ACKNOWLEDGE;
//                        out_data[2] = stCANObjRXContent[1];
//                        out_data[3] = 0U;
//                        out_data[4] = 0U;
//                        out_data[5] = 0U;
//                        out_data[6] = 0U;
//                        out_data[7] = 0U;
//
//                        // Processes the current command and form the answer
//                        if (stCANObjRXContent->data[0] <= CCP_MAX_CMD_NUM)
//                        {
//                            pvProcessCMDFunctions[stCANObjRXContent->data[0]]();
//                        }
//                        else
//                        {
//                            CCP_vProcessUnknownCMD();
//                        }
//             }
////             else
////             {
//                  // Do nothing, just repeat the previous answer to CCP master
////             }
//             // Send answer only if connected
//             if (CCP_bConnected)
//             {
//            	 if(MsgId!=0x04)
//            	 {
//                   CAN_TransmitMsg(CAN_NODE_FOR_CCP,
//                                   CCP_CRM_MO_NUM,
//                                   ID_CRM,
//                                   out_data,
//                                   8);
//            	 }
//            	 else
//            	 {
//            		 CAN_TransmitMsg(0,
//            				  	   MO_NODE0_OUT,
//                                   0x05,
//                                   out_data,
//                                   8);
//            	 }
//                   if (CCP_bDisconnectRequest)
//                   {
//                        CCP_bDisconnectRequest = 0;
//                        CCP_bConnected = 0;
//                   }
//            }
//        } // end of if (osCCPENABLE)
//    } // end of if (0 == semaphoreCCP)
//    // Open semaphore -> free code
//    semaphoreCCP--;
//}
//

//**************************************************************************************************
// @Function      vProcessCCPCmd()
//--------------------------------------------------------------------------------------------------
// @Description   If CCP is enabled, reads one CCP command from CAN receive buffer.
//                Ignores the current command if it equals the previous one, otherwise processes
//  the current command, forms answer and puts it into the CAN transmit buffer.
//  This function is reentrant. Reentrance is provided by semaphoreCCP closing, check busy and opening.
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//                Should be called from periodical time triggered level.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
uint8_t vCCPCmdProcessor(const can_message_t *can_message)
{
	uint8_t ret = ERR_SUCCESS;
//	can_message_t stCANObjTXContent;
    // Close semaphore -> capture code
    semaphoreCCP++;
    // If code is free
    if (0 == semaphoreCCP)
    {
        // If CCP is enabled
//        if (osCCPENABLE)
        {
//            if (CAN_NO_ERR == canErr)
            {
            	// Ignore the current command if it equals the previous one
            	if (*((uint32_t*)&stCANObjRXContent.data64[0]) != *((uint32_t*)&can_message->data64[0]))
            	{
            		stCANObjRXContent = *can_message;

            		stCANObjTXContent.dlc = 8;
            		stCANObjTXContent.ext = TRUE;
            		stCANObjTXContent.rtr = FALSE;
                   	//set self address
            		stCANObjTXContent.canID = rsm_my_address;
                   	//set destination address
            		stCANObjTXContent.canID |= (stCANObjRXContent.canID & 0xFF) << 8;
                   	//set PDU format
            		stCANObjTXContent.canID |= CAN_J1939_CCP_DTO << 16;
            		stCANObjTXContent.canID |= SET_CAN_J1939_PRIO(CAN_J1939_PRIO_7);

            		stCANObjTXContent.data8[0] = 0xFF;
            		stCANObjTXContent.data8[1] = CCP_ERR_ACKNOWLEDGE;
            		stCANObjTXContent.data8[2] = stCANObjRXContent.data8[1];
            		stCANObjTXContent.data8[3] = 0U;
            		stCANObjTXContent.data8[4] = 0U;
            		stCANObjTXContent.data8[5] = 0U;
            		stCANObjTXContent.data8[6] = 0U;
                    stCANObjTXContent.data8[7] = 0U;

                    // Processes the current command and form the answer
                    if (stCANObjRXContent.data8[0] <= CCP_MAX_CMD_NUM)
                    {
                    	ret = pvProcessCMDFunctions[stCANObjRXContent.data8[0]]();
                    }
                    else
                    {
                    	ret = CCP_vProcessUnknownCMD();
                    }
            	}
            	else
            	{
            		// Do nothing, just repeat the previous answer to CCP master
            	}

//                    // Send answer only if connected
            	if (CCP_bConnected)
            	{
            		RSM_write(dd_CAN, &stCANObjTXContent, CAN_CCP);
            		if (CCP_bDisconnectRequest)
            		{
            			CCP_bDisconnectRequest = 0;
            			CCP_bConnected = 0;
            		}
            	}
            }
        } // end of if (osCCPENABLE)
    } // end of if (0 == semaphoreCCP)
    // Open semaphore -> free code
    semaphoreCCP--;
    return ret;
} // end of vProcessCCPCmd()



//**************************************************************************************************
// @Function      _DAQprocessor()
//--------------------------------------------------------------------------------------------------
// @Description   Executes DAQ process. Scans all ODT, collects requested data using pointed
//                addresses and puts it into transmit buffer. Starts from null ODT, and finishes by
//  ODT used in command START_STOP. If ODT element is not filled, just pass it.
//  This function is reentrant. Reentrance is provided by semaphore semaphoreCCP.
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//                Should be called from periodical time triggered level.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    uwEventChannel - number of event channel.
//**************************************************************************************************
//void _DAQprocessor(const uint32_t uwEventChannel)
void _DAQprocessor(void)

{
	can_message_t stCANObjTXDaqContent;
	stDAQ_LIST_PARAM * pstThisDAQList;
	uint8_t *p8debug;
	uint8_t tmp;
//	vTaskDelay(300);
//    while(true)
    {
//    	vTaskDelay(25);
		// Close semaphore -> capture code
    	semaphoreCCP++;
    	// If code is free
    	if (0 == semaphoreCCP)
    	{
    		pstThisDAQList = DAQLists;
    		for (uint8_t ubListIdx = 0 ; ubListIdx < CCP_DAQ_LIST_MAX_NUM; ubListIdx++)
    		{
//    			if ((uwEventChannel == pstThisDAQList->ubDAQEventChannel) && (pstThisDAQList->blDAQIsRunning))
    			if (pstThisDAQList->blDAQIsRunning)
    			{
    				if (pstThisDAQList->usDAQRatePrescalerCtr == pstThisDAQList->usDAQRatePrescaler)
    				{
    					uint8_t ubDAQFirstODTNum = ubListIdx * CCP_DAQ_LIST_SIZE;
    					for (uint8_t ubODTidx = 0; ubODTidx <= pstThisDAQList->ubDAQLastODTNum; ubODTidx++)
    					{   // Send ODTs from 0 to requested
    						stCANObjTXDaqContent.data64[0]=0;
    						stCANObjTXDaqContent.data8[0] = ubODTidx + ubDAQFirstODTNum; // ODT number (DTO PID)
    						uint8_t ubDAQMsgIdx = 1;
    						stDAQ_ODT_Element_type * pstDAQ_ODT_ThisElement = *(pstThisDAQList->ODTs + ubODTidx);
    						for (int8_t ubElemIdx = 0 ; ubElemIdx < CCP_ODT_SIZE; ubElemIdx++)
    						{
    							uint8_t ubThisElementSize = pstDAQ_ODT_ThisElement->ubSize;
    							if ((ubThisElementSize) && (ubThisElementSize + ubDAQMsgIdx <= CCP_MES_DATA_SIZE))
    							{
    								uint8_t ubI=0;
    								for (ubI = 0; ubI < ubThisElementSize; ubI++)
    								{
//    									p8debug = (uint8*)(pstDAQ_ODT_ThisElement->pubAddr + ubI);
//    									tmp = *(p8debug);
    									stCANObjTXDaqContent.data8[ubDAQMsgIdx] = /*tmp;/*/*(pstDAQ_ODT_ThisElement->pubAddr + ubI);
    									ubDAQMsgIdx++;
    								} // end of for

    							} // end of if
    							pstDAQ_ODT_ThisElement++;
    						} // end of for
    						// Send DAQ to CCP master via CAN
    						stCANObjTXDaqContent.canID = pstThisDAQList->uwDAQCANID;
    						//set PDU format
    						stCANObjTXDaqContent.canID |= CAN_J1939_CCP_DTO << 16;
    						stCANObjTXDaqContent.canID |= SET_CAN_J1939_PRIO(CAN_J1939_PRIO_7);
    						RSM_write(dd_CAN, &stCANObjTXDaqContent, CAN_CCP);
    					} // end of for
    					// Start counting from 1
    					pstThisDAQList->usDAQRatePrescalerCtr = 1;
    				} // end of if
    				else
    				{
    					pstThisDAQList->usDAQRatePrescalerCtr++;
    				}
    			} // end of if
    			pstThisDAQList++;
    		} // end of for
    	} // end of if (0 == semaphoreCCP)
    	// Open semaphore -> free code
    	semaphoreCCP--;
    }
} // end of _DAQprocessor()



//**************************************************************************************************
// @Function      CCP_vSaveCalibrationData()
//--------------------------------------------------------------------------------------------------
// @Description   Saves one last used sector of calibration data from RAM into ECU flash.
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    forceSave:
//                  TRUE: do save right now regardless of request to save calibration data from CCP master;
//                  FALSE: save calibration data only if CCP master requested saving calibration data
//**************************************************************************************************
//void CCP_vSaveCalibrationData(const bool forceSave)
//{
//	   // Close the semaphore -> capture the program code
//    semaphoreCCP++;
//
//    // If the program code is free
//    if (0 == semaphoreCCP)
//    {
//        // If the calibration data storing is active
//        if (forceSave || bSaveCalibDataRequest)
//        {
//            static uint16_t  romCrcCalcCnt = 0U;
//            static bool  savingCalibrationDataComplete = 0;
//            static bool  currentRomCrcCalcCompleted = 0;
//
//            // If the calibration data storing was not yet completed
//            if (!savingCalibrationDataComplete)
//            {
//                // If it is impossible to store the calibration data anymore
//                // (because of all the calibration data was stored or failed to write/erase flash)
//                if (CalRAM_WriteLastUsedRAMSectorToROM() != 0)
//                {
//                    savingCalibrationDataComplete = 1;
////                    romCrcCalcCnt = osROMCRCCNT;
//                }
//            }
//            else
//            {
//                // If the current ROM checksum calculation was not yet completed
//                //if (!currentRomCrcCalcCompleted)
//                //{
//                    // If the ROM checksum calculation counter has updated the value
//                  /*  if (osROMCRCCNT != romCrcCalcCnt)
//                    {
//                        romCrcCalcCnt = osROMCRCCNT;
//                        currentRomCrcCalcCompleted = TRUE;
//                    }
//                    */
//                //}
//                //else
//                //{
//                    // If the ROM checksum calculation counter has updated the value again
//                    //if (osROMCRCCNT != romCrcCalcCnt)
//                    //{
//                        // ROM checksum was recalculated => save checksum
//                        // and stop storing the calibration data
//                        //CCP_vSaveRecalcRomChecksum();
//                        bSaveCalibDataRequest = 0;
//                        savingCalibrationDataComplete = 0;
//                        currentRomCrcCalcCompleted = 0;
//                        osCOPYWPTORP=0;
//                        //FLASHLOAD_vStop();
//                    //} // end of if ((osROMCRCCNT != romCrcCalcCnt)...
//
//                //} // end of else of if (!currentRomCrcCalcCompleted)
//            } // end of else of if (!savingCalibrationDataComplete)
//        } // end of if (forceSave || bSaveCalibDataRequest)
//    } // end of if (0 == semaphoreCCP)
//
//    // Open the semaphore -> free the program code
//    semaphoreCCP--;
//} // end of CCP_vSaveCalibrationData()



//**************************************************************************************************
//==================================================================================================
// Local (private) functions
//==================================================================================================
//**************************************************************************************************



//**************************************************************************************************
// @Function      CCP_vInitGlobalVariables()
//--------------------------------------------------------------------------------------------------
// @Description   Initializes global variables which require one-time initialization.
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//                If copying initialized data from ROM to RAM and zeroing the uninitialized data area
//  are used in startup code, this function should not be called. Otherwise must be called once.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
static void CCP_vInitGlobalVariables(void)
{
    // Enable CCP if it is set up by user
    #if (CCP_ON_INIT_ENABLED == ON)
    osCCPENABLE = 1U;
    #else
    osCCPENABLE = 0U;
    #endif // #if (CCP_ON_INIT_ENABLED == ON)

    // Initialize semaphore
    semaphoreCCP = -1;

    // Initialize stCANObjTXContent
    stCANObjTXContent.canID = 0x00000000;
    stCANObjTXContent.data32[0] = 0x00000000;
    stCANObjTXContent.data32[0] = 0x00000000;

    // Initialize stCANObjRXContent
    stCANObjRXContent.canID = 0x00000000U;
    stCANObjRXContent.data32[0] = 0x00000000;
    stCANObjRXContent.data32[1] = 0x00000000;

} // end of CCP_vInitGlobalVariables()



//**************************************************************************************************
// @Function      CCP_vResetDAQList()
//--------------------------------------------------------------------------------------------------
// @Description   Zeros variables belong to DAQ list, that will be reseted.
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    ubDAQListNum - number DAQ list, that have to be zeroed.
//**************************************************************************************************
static void CCP_vResetDAQList(const uint8_t ubDAQListNum)
{
	stDAQ_LIST_PARAM * pstThisDAQList = DAQLists + ubDAQListNum;
    stDAQ_LIST_CONST_PARAM* pstThisDAQListConsts = (stDAQ_LIST_CONST_PARAM*)(DAQListsConsts + ubDAQListNum);

    pstThisDAQList->blDAQIsRunning = 0;
    pstThisDAQList->blPrepared = 0;
    pstThisDAQList->usDAQRatePrescaler = 0;
    pstThisDAQList->usDAQRatePrescalerCtr = 0;
    pstThisDAQList->ubDAQLastODTNum = 0;
    pstThisDAQList->ubDAQEventChannel = 0;
    pstThisDAQList->uwDAQCANID = 0;
    pstThisDAQList->ubCANMO = pstThisDAQListConsts->ubCANMO;
    //pstThisDAQList->puwCANMOAR = pstThisDAQListConsts->puwCANMOAR;

    // Initialize ODTs
    for (ubDAQODTIdx = 0U; ubDAQODTIdx < CCP_DAQ_LIST_SIZE; ubDAQODTIdx++)
    {
        for (ubDAQElemIdx = 0U; ubDAQElemIdx < CCP_ODT_SIZE; ubDAQElemIdx++)
        {
            stDAQ_ODT_Element_type * pstDAQ_ODT_ThisElement =
                *(pstThisDAQList->ODTs + ubDAQODTIdx) + ubDAQElemIdx;
            pstDAQ_ODT_ThisElement->pubAddr = P_NULL;
            pstDAQ_ODT_ThisElement->ubSize = 0U;
            pstDAQ_ODT_ThisElement->ubAddrExt = 0U;
        } // end of for
   } // end of for
 } // end of CCP_vResetDAQList()



//**************************************************************************************************
// @Function      CCP_vResetDAQ()
//--------------------------------------------------------------------------------------------------
// @Description   Zeros the all variables belong to the all DAQ list.
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
static void CCP_vResetDAQ(void)
{
    // Initialize parameters of DAQ-lists
    for (ubDAQListIdx = 0U; ubDAQListIdx < CCP_DAQ_LIST_MAX_NUM; ubDAQListIdx++)
    {
        CCP_vResetDAQList(ubDAQListIdx);
    } // end of for

    ubDAQListIdx = 0U;
    ubDAQODTIdx = 0U;
    ubDAQElemIdx = 0U;
} // end of CCP_vResetDAQ()



//**************************************************************************************************
// @Function      CCP_vResetCCPMonitor()
//--------------------------------------------------------------------------------------------------
// @Description   Zeros the all variables belong to the all DAQ list.
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
static void CCP_vResetCCPMonitor(void)
{
    CCP_vResetDAQ();
    CANSessionStatus.REG = 0U;
    pubMTAPtr0 = (uint8_t*)P_NULL;
    pubMTAPtr1 = (uint8_t*)P_NULL;
    ubMTAAddressExtension = 0U;
    bSaveCalibDataRequest = 0;
    Inca_Type=0;
} // end of CCP_vResetCCPMonitor()



//**************************************************************************************************
// @Function      CCP_vFillPtrFromCANObj() and CCP_vFillCANObjFromPtr()
//--------------------------------------------------------------------------------------------------
// @Description   One function fills the pointer with address from CAN object (data bytes) and the
//                other conversely fills the CAN object from the pointer.
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    pubPtr - pointer to pointer to byte. This is a reference to the memory address.
//                  This address have a reverse (Intel) format in pointer and a direct (Motorola)
//                  format in the CAN object. So a pointer to pointer must be sent to function to
//                  fill in the program variable (pointer) byte to byte (and vice versa);
//                CANObj - contains the data structure address with data bytes, the most significant
//                  byte first;
//                ubCANLastByteOfAddr - last byte of 4 data bytes for the address in the CAN object
//                  (different in different acknowledges).
//**************************************************************************************************
static void CCP_vFillPtrFromCANObj(uint8_t** const pubPtr,
                                   can_message_t* const CANObj,
                                   const uint8_t ubCANLastByteOfAddr)
{
    for (uint8_t i = 0 ; i < 4; i++) // fill back to front
    {
        *((uint8_t*)pubPtr + i) = CANObj->data8[ubCANLastByteOfAddr - i];
    } // end of for
} // end of CCP_vFillPtrFromCANObj()

static void CCP_vFillCANObjFromPtr(can_message_t* const CANObj,
                                   uint8_t** const pubPtr,
                                   const uint8_t ubCANLastByteOfAddr)
{
    for (uint8_t i = 0; i < 4; i++) // fill back to front
    {
        CANObj->data8[ubCANLastByteOfAddr - i] = *((uint8_t*)pubPtr + i);
    } // end of for
} // end of CCP_vFillCANObjFromPtr()



//**************************************************************************************************
// @Function      CCP_AddressRangeInSlaveDevIdArea()
//--------------------------------------------------------------------------------------------------
// @Description   Checks if an address range belongs to the CCP Slave Device ID area.
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   TRUE - the address range is in the Slave Device ID area;
//                FALSE - the address range is not in the Slave Device ID area.
//--------------------------------------------------------------------------------------------------
// @Parameters    ulAddrStart - start of the address range;
//                ulAddrEnd - end of the address range.
//**************************************************************************************************
static bool CCP_AddressRangeInSlaveDevIdArea(const uint32_t ulAddrStart,
                                                const uint32_t ulAddrEnd)
{
    if (((uint32_t)&ubDeviceId <= ulAddrStart) && (ulAddrEnd <= ((uint32_t)&ubDeviceId + ubDeviceIdLen - 1U)))
    {
        return 1;
    }
    else
    {
        return 0;
    }
} // end of CCP_AddressRangeInSlaveDevIdArea()



//**************************************************************************************************
// @Function      CCP_AddressRangeInDebugArea()
//--------------------------------------------------------------------------------------------------
// @Description   Checks if an address range belongs to the CCP debug area.
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   TRUE - the address range is in the debug area;
//                FALSE - the address range is not in the debug area.
//--------------------------------------------------------------------------------------------------
// @Parameters    ulAddrStart - start of the address range;
//                ulAddrEnd - end of the address range.
//**************************************************************************************************
static bool CCP_AddressRangeInDebugArea(const uint32_t ulAddrStart,
                                           const uint32_t ulAddrEnd)
{
    if (((CCP_DBGMEM1_LOW_LIM <= ulAddrStart) && (ulAddrEnd <= CCP_DBGMEM1_UPP_LIM))
    ||  ((CCP_DBGMEM2_LOW_LIM <= ulAddrStart) && (ulAddrEnd <= CCP_DBGMEM2_UPP_LIM))
    ||  ((CCP_DBGMEM3_LOW_LIM <= ulAddrStart) && (ulAddrEnd <= CCP_DBGMEM3_UPP_LIM))
	||  ((CCP_DBGMEM4_LOW_LIM <= ulAddrStart) && (ulAddrEnd <= CCP_DBGMEM4_UPP_LIM)))
    {
        return 1;
    }
    else
    {
        return 0;
    }
} // end of CCP_AddressRangeInDebugArea()



//**************************************************************************************************
// @Function      CCP_AddressRangeInCalibrationArea()
//--------------------------------------------------------------------------------------------------
// @Description   Checks if an address range belongs to the CCP calibration area
//                (calibration ROM + calibration RAM).
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   TRUE - the address range is in the calibration area;
//                FALSE - the address range is not in the calibration area.
//--------------------------------------------------------------------------------------------------
// @Parameters    ulAddrStart - start of the address range;
//                ulAddrEnd - end of the address range.
//**************************************************************************************************
static bool CCP_AddressRangeInCalibrationArea(const uint32_t ulAddrStart,
                                                 const uint32_t ulAddrEnd)
{
//    if (((uwRPSTART <= ulAddrStart) && (ulAddrEnd <= uwRPEND))
//    ||  ((uwWPSTART <= ulAddrStart) && (ulAddrEnd <= uwWPEND)))
//    {
//        return 1;
//    }
//    else
//    {
        return 0;
//    }
} // end of CCP_AddressRangeInCalibrationArea()



//**************************************************************************************************
// @Function      CCP_vSaveRecalcRomChecksum()
//--------------------------------------------------------------------------------------------------
// @Description   Saves recalculated ROM checksum into the flash.
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
//static void CCP_vSaveRecalcRomChecksum(void)
//{
    // Calculate new flash checksum
    //uint32_t newRomCrc32 = osROMCRCCALC;

    // Get start address of the flash page where Crc32 is stored
 //   uint32_t flashPageCrc32Start = ((((uint32_t)&Crc32) / FLASH_PAGE_VAL) * FLASH_PAGE_VAL);

    // Get flash page offset address where Crc32 is stored
//    uint32_t flashPageCrc32Offset = (((uint32_t)&Crc32) % FLASH_PAGE_VAL);

    // Read flash page where Crc32 is stored into RAM and modify checksum
//    uint8_t flashPageCrc32Array[FLASH_PAGE_VAL];
//    Flash_Init((Flash_CbkFuncPtrType)0, (Flash_CbkFuncPtrType)0);
 //   Flash_Read(flashPageCrc32Start - (uint32_t)FLASH_BASE_ADDRESS, flashPageCrc32Array, FLASH_PAGE_VAL);
//    Flash_Deinit();
  //  *((uint32_t*)(flashPageCrc32Array + flashPageCrc32Offset)) = newRomCrc32;

    // Write one flash page with new checksum into flash
 //   FLASHMEM_Copy((uint8_t*)flashPageCrc32Start, flashPageCrc32Array, FLASH_PAGE_VAL);
//} // end of CCP_vSaveRecalcRomChecksum()



//**************************************************************************************************
//==================================================================================================
// Local (private) functions : CCP commands
//==================================================================================================
//**************************************************************************************************



//**************************************************************************************************
// @Function      CCP_vProcessUnknownCMD()
//--------------------------------------------------------------------------------------------------
// @Description   Sets unknown command error code in CRM. Used for reserved commands.
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
static uint8_t CCP_vProcessUnknownCMD(void)
{
    // Handle command only if connected
    if (!CCP_bConnected)
    {
        return CCP_ERR_DISCONECT;
    }

    stCANObjTXContent.data8[1] = CCP_ERR_UNKNOWN_COMMAND;
    return CCP_ERR_UNKNOWN_COMMAND;
} // end of CCP_vProcessUnknownCMD()



//**************************************************************************************************
// @Function      CCP_vProcessCMDConnect()
//--------------------------------------------------------------------------------------------------
// @Description   Just resets CCP monitor.
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
static uint8_t CCP_vProcessCMDConnect(void)
{
    if (!bSaveCalibDataRequest)
    {
    	if(254 == stCANObjRXContent.data8[2])
    	{// restart for boot loader
    	    __asm ("  movh.a 	%a15,hi:_start");
    	    __asm ("  lea  		%a15,[%a15]lo:_start");
    	    __asm ("  ji 		%a15");
    		for(;;) __nop();
		}
    	else
    	{
//    		_InitCCPMonitor();						// новое добавление 11.05.2018 для работы с интерпретатором
    		CCP_vResetCCPMonitor();
    		CCP_bConnected = 1;
    	}
    }
    else
    {
    	stCANObjTXContent.data8[1] = CCP_ERR_ACCESS_DENIED;
        return CCP_ERR_ACCESS_DENIED;
    }
    return CCP_ERR_ACKNOWLEDGE;
} // end of CCP_vProcessCmdConnect()
//**************************************************************************************************
// @Function      CCP_vProcessCMDSetMTA()
//--------------------------------------------------------------------------------------------------
// @Description
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
static uint8_t CCP_vProcessCMDSetMTA(void)
{
	    // Handle command only if connected
    if (!CCP_bConnected)
    {
    	return CCP_ERR_DISCONECT;
    }

    // For not to operate with pubMTAPtr0
    uint8_t* pubMTAPtrTmp;
    CCP_vFillPtrFromCANObj(&pubMTAPtrTmp, &stCANObjRXContent, 7u);
    // For arithmetical operations and comparisons
    uint32_t uwAddress = (uint32_t)pubMTAPtrTmp;

    // Check received address for legal address range		FIXME
    bool addrRangeInCalibrationArea = CCP_AddressRangeInCalibrationArea(uwAddress, uwAddress);
    bool addrRangeInDebugArea = CCP_AddressRangeInDebugArea(uwAddress, uwAddress);
    if (addrRangeInCalibrationArea || addrRangeInDebugArea)
    {

        // Address of the first byte to upload/download or calibration page
        if (0 == stCANObjRXContent.data8[2]) // MTA0
        {
            CCP_vFillPtrFromCANObj((uint8_t**)&pubMTAPtr0, &stCANObjRXContent, 7U);
        }
        else if (1 == stCANObjRXContent.data8[2]) // MTA1
        {
        	CCP_vFillPtrFromCANObj((uint8_t**)&pubMTAPtr1, &stCANObjRXContent, 7U);
        }
        else
        {
        	stCANObjTXContent.data8[1] = CCP_ERR_PARAM_OUT_RANGE;
            return CCP_ERR_PARAM_OUT_RANGE;
        }

        ubMTAAddressExtension = stCANObjRXContent.data8[3];
    } // end of if
//    else // Address is illegal
//    {
//    	stCANObjTXContent->data8[1] = CCP_ERR_ACCESS_DENIED;
//    }
    return CCP_ERR_ACKNOWLEDGE;
} // end of CCP_vProcessCMDSetMTA()
//**************************************************************************************************
// @Function      CCP_vProcessCMDDnload()
//--------------------------------------------------------------------------------------------------
// @Description
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
static uint8_t CCP_vProcessCMDDnload(void)
{
	    // Handle command only if connected
    if (!CCP_bConnected)
    {
    	return CCP_ERR_DISCONECT;
    }

    if ((CCP_CMD_DNLOAD == stCANObjRXContent.data8[0])
    &&  (CCP_MAX_SENT_BYTES <= stCANObjRXContent.data8[2]))
    {
    	stCANObjTXContent.data8[1] = CCP_ERR_PARAM_OUT_RANGE;
        return CCP_ERR_PARAM_OUT_RANGE;
    } // end of if

    uint8_t ubDataSize = stCANObjRXContent.data8[2]; // for DNLOAD
    uint8_t ubFirstBytePos = 3U; // for DNLOAD

    if (CCP_CMD_DNLOAD_6 == stCANObjRXContent.data8[0])
    {
        ubDataSize = CCP_MAX_SENT_BYTES;
        ubFirstBytePos = 2U;
    } // end of if

    // For not to operate with pubMTAPtr0
    uint8_t* pubMTAPtrTmp = (uint8_t*)P_NULL;

    // For arithmetical operations and comparisons
    uint32_t uwAddress = (uint32_t)pubMTAPtr0;

//    if ((uwRPSTART <= uwAddress) && ((uwAddress + ubDataSize - 1U) <= uwRPEND)) // in calibration ROM
//    {
//        uint32_t CurrSect = CalRAM_GetSectorNumber((uint8_t*)uwAddress);
//        uint32_t NextSect = CalRAM_GetSectorNumber((uint8_t*)(uwAddress + ubDataSize - 1U));
//
//        // Copy sector which contains received address into RAM if it hadn't been copied before
//        if (!SectID[CurrSect])
//        {
//            if (nCurSectCalRAM <= CR_MAX_SECT_RAM)
//            {
//                CalRAM_ReadSectorToRAM(CurrSect);
//            }
//            else
//            {
//            	stCANObjTXContent.data8[1] = CCP_ERR_ACCESS_DENIED;
//            }
//        } // end of if
//
//        // Copy sector which contains end of address of data block into RAM if it has not been copied before
//        if (!SectID[NextSect])
//        {
//            if (nCurSectCalRAM <= CR_MAX_SECT_RAM)
//            {
//                CalRAM_ReadSectorToRAM(NextSect);
//            }
//            else
//            {
//            	stCANObjTXContent.data8[1] = CCP_ERR_ACCESS_DENIED;
//            }
//        } // end of if
//
//        if (stCANObjTXContent.data8[1] != CCP_ERR_ACCESS_DENIED)
//        {
//            // Switch pointer into RAM
//            uwAddress = uwWPSTART + (uwAddress - uwRPSTART) +(uint32_t)((uint32_t)SectID[CurrSect] << CR_BIN_LOG) - (uint32_t)((uint32_t)CurrSect << CR_BIN_LOG);
//            pubMTAPtrTmp = (uint8_t*)uwAddress;
//            //pubMTAPtrTmp = (uint8_t*)pubMTAPtr0;
//            uint8_t ubI = 0U;
//            for ( ; ubI < ubDataSize; ubI++) // write bytes that have been sent
//            {
//                *((uint8_t*)pubMTAPtrTmp) = stCANObjRXContent.data8[ubI + ubFirstBytePos];
//                pubMTAPtrTmp++;
//
//            }
//        } // end of if
//
//        pubMTAPtr0 += ubDataSize;
//
//        // Return imaginary address, in flash-WP
//        CCP_vFillCANObjFromPtr(&stCANObjTXContent, &pubMTAPtr0, 7U); // address of the last downloaded byte
//
//        stCANObjTXContent.data8[3] = ubMTAAddressExtension;
//    } // end of if
//    else // not in calibration ROM, error: address invalid; received address in RAM is also assumed as invalid
    {
    	stCANObjTXContent.data8[1] = CCP_ERR_ACCESS_DENIED;
        return CCP_ERR_ACCESS_DENIED;
    }
    return CCP_ERR_ACKNOWLEDGE;
} // end of CCP_vProcessCMDDnload()



//**************************************************************************************************
// @Function      CCP_vProcessCMDUpload()
//--------------------------------------------------------------------------------------------------
// @Description
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
static uint8_t CCP_vProcessCMDUpload(void)
{
    // Handle command only if connected
    if (!CCP_bConnected)
    {
        return CCP_ERR_DISCONECT;
    }

    // Check for correct parameter
    if (CCP_MAX_SENT_BYTES <= stCANObjRXContent.data8[2])
    {
    	stCANObjTXContent.data8[1] = CCP_ERR_PARAM_OUT_RANGE;
        return CCP_ERR_PARAM_OUT_RANGE;
    }

    // For arithmetical operations and comparisons
    uint32_t uwAddress = (uint32_t)pubMTAPtr0;

    // Check received addresses for legal address range
    bool addrRangeInCalibrationArea = CCP_AddressRangeInCalibrationArea(uwAddress, uwAddress + stCANObjRXContent.data8[2] - 1U);
    bool addrRangeInDebugArea = CCP_AddressRangeInDebugArea(uwAddress, uwAddress + stCANObjRXContent.data8[2] - 1U);
    bool addrRangeInSlaveDevIdArea = CCP_AddressRangeInSlaveDevIdArea(uwAddress, uwAddress + stCANObjRXContent.data8[2] - 1U);
    if (addrRangeInCalibrationArea || addrRangeInDebugArea || addrRangeInSlaveDevIdArea)
    {
        if (!CCP_bWrkPage) // Reference page active
        {
            //#ifdef ELCAR_USB
//            if ((uwWPSTART <= uwAddress) && (uwAddress <= uwWPEND)) // In calibration RAM => upload with cheating
//            {
//                // Upload memory byte to byte into CAN object
//                uint8_t ubI = 0U;
//                for ( ; ubI < stCANObjRXContent.data8[2]; ubI++)
//                {
//                    // Switch into ROM
//                    uwAddress = (uint32_t)pubMTAPtr0;//((uint32_t)pubMTAPtr0 - uwWPSTART) + uwRPSTART;
//
//                    // Get sector number
//                    uint8_t CurrSect = CalRAM_GetSectorNumber((uint8_t*)uwAddress);
//
//                    // Switch pointer into RAM if sector was read into RAM
//                    /*if (SectID[CurrSect])
//                    {
//                        uwAddress = uwWPSTART + (uwAddress - uwRPSTART) +
//                            (uint32_t)((uint32_t)SectID[CurrSect] << CR_BIN_LOG) - (uint32_t)((uint32_t)CurrSect << CR_BIN_LOG);
//                    }*/
//
//                    stCANObjTXContent.data8[ubI + 3U] = *((uint8_t*)uwAddress);
//                    pubMTAPtr0++;
//                } // end of for
//            } // end of if
//            else // Not in calibration RAM
            {
            //#endif // ELCAR_USB
                // Upload memory byte to byte into CAN object
            	uint8_t ubI=0;
                for (ubI = 0; ubI < stCANObjRXContent.data8[2]; ubI++)
                {
                    stCANObjTXContent.data8[ubI + 3U] = *((uint8_t*)pubMTAPtr0);
                    pubMTAPtr0++; // MTA0 must be incremented
                }
            //#ifdef ELCAR_USB
            }
            //#endif // ELCAR_USB
        } // end of if
        else // Work page active
        {
            //#ifndef ELCAR_USB // Not ELCAR USB
//            if ((uwRPSTART <= uwAddress) && (uwAddress <= uwRPEND)) // In calibration ROM => upload with cheating
//            {
//                // Upload memory byte to byte into CAN object
//                uint8_t ubI = 0U;
//                for ( ; ubI < stCANObjRXContent.data8[2]; ubI++)
//                {
//                    uwAddress = (uint32_t)pubMTAPtr0;
//
//                    // Get sector number
//                    uint8_t CurrSect = CalRAM_GetSectorNumber((uint8_t*)uwAddress);
//
//                    // Switch pointer into RAM if sector was read into RAM
//                    if (SectID[CurrSect])
//                    {
//                        uwAddress = uwWPSTART + (uwAddress - uwRPSTART) +
//                            (uint32_t)((uint32_t)SectID[CurrSect] << CR_BIN_LOG) - (uint32_t)((uint32_t)CurrSect << CR_BIN_LOG);
//                    }
//
//                    stCANObjTXContent.data8[ubI + 3] = *((uint8_t*)uwAddress);
//                    pubMTAPtr0++;
//                } // end of for
//            } // end of if
//            else
            {
            //#endif // #ifndef ELCAR_USB
                // Upload memory byte to byte into CAN object
            	uint8_t ubI=0;
                for (ubI = 0; ubI < stCANObjRXContent.data8[2]; ubI++)
                {
                    stCANObjTXContent.data8[ubI + 3U] = *((uint8_t*)pubMTAPtr0);
                    pubMTAPtr0++; // MTA0 must be incremented
                }
            //#ifndef ELCAR_USB // Not ELCAR USB
            }
            //#endif // #ifndef ELCAR_USB
        } // end of else*/
    } // end of if
//    else // Address is illegal	//FIXME
//    {
//         stCANObjTXContent.data8[1] = CCP_ERR_ACCESS_DENIED;
//         return CCP_ERR_ACCESS_DENIED;
//    }
    return CCP_ERR_ACKNOWLEDGE;
} // end of CCP_vProcessCMDUpload()



//**************************************************************************************************
// @Function      CCP_vProcessCMDTest()
//--------------------------------------------------------------------------------------------------
// @Description   Command Test is reserved. Sets unknown command error code in CRM.
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
//static uint8_t CCP_vProcessCMDTest(void)
//{
//    // Handle command only if connected
//    if (!CCP_bConnected)
//    {
//        return CCP_ERR_DISCONECT;
//    }
//    if(stCANObjRXContent->data[2]!=0)
//    {
//        out_data[1] = CCP_ERR_ACCESS_DENIED;
//        return CCP_ERR_ACCESS_DENIED;
//    }
//
////    DFlash(0,0,0);
////    Software_reset();
////    out_data[1] = CCP_ERR_UNKNOWN_COMMAND;
//    return CCP_ERR_ACKNOWLEDGE;
//} // end of CCP_vProcessCMDTest()



//**************************************************************************************************
// @Function      CCP_vProcessCMDStartStop()
//--------------------------------------------------------------------------------------------------
// @Description
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
static uint8_t CCP_vProcessCMDStartStop(void)
{
	   // Handle command only if connected
    if (!CCP_bConnected)
    {
        return CCP_ERR_DISCONECT;
    }

    if ((stCANObjRXContent.data8[2] < 3) // can be 0, 1 or 2
    ||  (stCANObjRXContent.data8[3] < CCP_DAQ_LIST_MAX_NUM)
    ||  (stCANObjRXContent.data8[4] < CCP_DAQ_LIST_SIZE))
    {
        stDAQ_LIST_PARAM * pstThisDAQList = DAQLists + stCANObjRXContent.data8[3];

        pstThisDAQList->ubDAQLastODTNum = stCANObjRXContent.data8[4];
        pstThisDAQList->ubDAQEventChannel = stCANObjRXContent.data8[5];
        pstThisDAQList->usDAQRatePrescaler = stCANObjRXContent.data8[6]; // most byte
        pstThisDAQList->usDAQRatePrescaler = (uint16_t)(pstThisDAQList->usDAQRatePrescaler << 8) + stCANObjRXContent.data8[7]; // least byte
        pstThisDAQList->usDAQRatePrescalerCtr = 1U; // Start counting from 1

        switch (stCANObjRXContent.data8[2])
        {
            case 2: // prepare
                pstThisDAQList->blPrepared = 1;
                break;

            case 1: // start
            	if (pstThisDAQList->ODTs[0][0].pubAddr!=NULL)
                {pstThisDAQList->blDAQIsRunning = 1;}
                break;

            case 0: // stop
                pstThisDAQList->blDAQIsRunning = 0;
                break;

            default: // it does not need, the checking has already been
                stCANObjTXContent.data8[1] = CCP_ERR_PARAM_OUT_RANGE;
                return CCP_ERR_PARAM_OUT_RANGE;
                break;
        } // end of switch
    }
    else // error
    {
        stCANObjTXContent.data8[1] = CCP_ERR_PARAM_OUT_RANGE;
        return CCP_ERR_PARAM_OUT_RANGE;
    }
    return CCP_ERR_ACKNOWLEDGE;
} // end of CCP_vProcessCMDStartStop()



//**************************************************************************************************
// @Function      CCP_vProcessCMDDisconnect()
//--------------------------------------------------------------------------------------------------
// @Description   Resets CCP Monitor.
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
static uint8_t CCP_vProcessCMDDisconnect(void)
{
    // Handle command only if connected
    if (!CCP_bConnected)
    {
        return CCP_ERR_DISCONECT;
    }

    if (!bSaveCalibDataRequest)
    {
        CCP_vResetCCPMonitor();
        CCP_bDisconnectRequest = 1;
    }
    else
    {
        stCANObjTXContent.data8[1] = CCP_ERR_ACCESS_DENIED;
        return CCP_ERR_ACCESS_DENIED;
    }
    return CCP_ERR_ACKNOWLEDGE;
} // end of CCP_vProcessCMDDisconnect()



//**************************************************************************************************
// @Function      CCP_vProcessCMDStartStopAll()
//--------------------------------------------------------------------------------------------------
// @Description
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
//static uint8_t CCP_vProcessCMDStartStopAll(void)
//{
//	    // Handle command only if connected
//    if (!CCP_bConnected)
//    {
//        return CCP_ERR_DISCONECT;
//    }
//
//    uint8_t ubListIdx = 0U;
//    stDAQ_LIST_PARAM * pstThisDAQList = DAQLists + ubListIdx;
//
//    switch (stCANObjRXContent->data[2])
//    {
//        case 0: // Stop all
//            for ( ; ubListIdx < CCP_DAQ_LIST_MAX_NUM; ubListIdx++)
//            {
//                if (pstThisDAQList->blDAQIsRunning)          // If the list is started,
//                {
//                    pstThisDAQList->blDAQIsRunning = 0;  // stop it
//                }
//                pstThisDAQList++;
//            }
//            break;
//
//        case 1: // start prepared
//            for ( ; ubListIdx < CCP_DAQ_LIST_MAX_NUM; ubListIdx++)
//            {
//                if (pstThisDAQList->blPrepared) // If the list is prepared,
//                {
//                    pstThisDAQList->blDAQIsRunning = 1;  // start it
//                    pstThisDAQList->blPrepared = 0;     // switch flag off
//                } // end of if
//                pstThisDAQList++;
//            }
//            break;
//
//        default: // other - error
//            out_data[1] = CCP_ERR_PARAM_OUT_RANGE;
//            return CCP_ERR_PARAM_OUT_RANGE;
//            break;
//    } // end of switch
//    return CCP_ERR_ACKNOWLEDGE;
//} // end of CCP_vProcessCMDStartStopAll()



//**************************************************************************************************
// @Function      CCP_vProcessCMDGetActiveCalPage()
//--------------------------------------------------------------------------------------------------
// @Description
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
//static uint8_t CCP_vProcessCMDGetActiveCalPage(void)
//{
//	   // Handle command only if connected
//    if (!CCP_bConnected)
//    {
//        return CCP_ERR_DISCONECT;
//    }
//
//	CCP_vFillCANObjFromPtr(&out_data/*stCANObjTXContent*/, &pubCalPageAddr, 7U);
//    out_data[3] = ubMTAAddressExtension;
//    return CCP_ERR_ACKNOWLEDGE;
//
//} // end of CCP_vProcessCMDGetActiveCalPage()



//**************************************************************************************************
// @Function      CCP_vProcessCMDSetSStatus()
//--------------------------------------------------------------------------------------------------
// @Description
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
//static uint8_t CCP_vProcessCMDSetSStatus(void)
//{
//    // Handle command only if connected
//    if (!CCP_bConnected)
//    {
//        return CCP_ERR_DISCONECT;
//    }
//
//    CANSessionStatus.REG = stCANObjRXContent->data[2];
//
//    if (CANSessionStatus.B.bRESUME)
//    {
//        CANSessionStatus.B.bRESUME = 0;
//        out_data[1] = CCP_ERR_PARAM_OUT_RANGE;
//        return CCP_ERR_PARAM_OUT_RANGE;
//    } // end of if
//
//    if (CANSessionStatus.B.bSTORE)
//    {
//        bSaveCalibDataRequest = 1;
//        osCOPYWPTORP=1;
////        FLASHLOAD_vStart();
//    } // end of if
//    return CCP_ERR_ACKNOWLEDGE;
//} // end of CCP_vProcessCMDSetSStatus()



//**************************************************************************************************
// @Function      CCP_vProcessCMDGetSStatus()
//--------------------------------------------------------------------------------------------------
// @Description
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
//static uint8_t CCP_vProcessCMDGetSStatus(void)
//{
//    // Handle command only if connected
//    if (!CCP_bConnected)
//    {
//        return CCP_ERR_DISCONECT;
//    }
//
//    out_data[3] = CANSessionStatus.REG;
//    // data bytes in CAN object are already = 0 at the start of the switch
//    return CCP_ERR_ACKNOWLEDGE;
//} // end of CCP_vProcessCMDGetSStatus()



//**************************************************************************************************
// @Function      CCP_vProcessCMDBuildChksum()
//--------------------------------------------------------------------------------------------------
// @Description
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
//static uint8_t CCP_vProcessCMDBuildChksum(void)
//{
//	   // Handle command only if connected
//    if (!CCP_bConnected)
//    {
//        return CCP_ERR_DISCONECT;
//    }
//
//    uint32_t uwCheckSum32 = 0U; // Stores result of checksum
//    uint32_t uwCheckSumBytesNum = 0U; // Size (number of bytes) of memory block for which checksum
//                                 // must be calculated
//
//    // For not to operate with pubMTAPtr0
//    uint8_t* pubMTAPtrTmp = (uint8_t*)P_NULL;
//
//    uint32_t uwAddress = 0U; // For arithmetical operations and comparisons
//    CCP_vFillPtrFromCANObj((uint8_t**)&uwCheckSumBytesNum,
//    					   &stCANObjRXContent->data,
////                           &stCANObjRXContent,
//                           CCP_LAST_BYTE_OF_SIZE_MOVE);
//
//    if (CCP_bWrkPage) // Work page active
//    {
//        uint32_t uwI = 0U;
//        for( ; uwI < uwCheckSumBytesNum; uwI++)
//        {
//            uwAddress = (uint32_t)pubMTAPtr0;
//
//            uint16_t CurrSect = CalRAM_GetSectorNumber((uint8_t*)uwAddress); // Get sector number
//
//            if (SectID[CurrSect]) // Switch pointer into RAM if sector was read into RAM
//            {
//                uwAddress = uwWPSTART + uwAddress - uwRPSTART +
//                    (uint32_t)((uint32_t)SectID[CurrSect] << CR_BIN_LOG) - (uint32_t)((uint32_t)CurrSect << CR_BIN_LOG);
//            }
//
//            pubMTAPtrTmp = (uint8_t*)uwAddress;
//
//           if(Inca_Type) // INCA v.5.4 through ETAS PCMCIA
//           {
//				uwCheckSum32 += (uint32_t)(*((uint8_t*)pubMTAPtrTmp) << 8); // 1st is a MSB, 2nd- LSB
//				pubMTAPtrTmp++;
//				pubMTAPtr0++;
//				uwI++;
//           }
//
//            uwCheckSum32 += *((uint8_t*)pubMTAPtrTmp);
//
//            pubMTAPtr0++;
//        } // end of for
//    } // end of if
//    else // Reference page active
//    {
//    	uint32_t uwI = 0;
//        for (uwI = 0; uwI < uwCheckSumBytesNum; uwI++)
//        {
//           if(Inca_Type) // INCA v.5.4 through ETAS PCMCIA
//           {
//				uwCheckSum32 += (uint32_t)(*((uint8_t*)pubMTAPtr0) << 8); // 1st is a MSB, 2nd- LSB
//				pubMTAPtr0++;
//				uwI++;
//           } // ETAS_PCMCIA_INCA54
//
//            uwCheckSum32 += *((uint8_t*)pubMTAPtr0);
//            pubMTAPtr0++;
//        } // end of for
//    } // end of else
//
//    out_data[3] = CCP_CHKSUM_SIZE;
//
//    CCP_vFillCANObjFromPtr(&out_data/*stCANObjTXContent*/, (uint8_t**)&uwCheckSum32, 7U); // fill last 4 bytes
//    // Move the last 2 bytes, witch have to be returned as check sum
//
//    out_data[4] = out_data[6]; // the next to last byte
//    out_data[5] = out_data[7]; // the last byte
//    return CCP_ERR_ACKNOWLEDGE;
//} // end of CCP_vProcessCMDBuildChksum()





//**************************************************************************************************
// @Function      CCP_vProcessCMDShortUp()
//--------------------------------------------------------------------------------------------------
// @Description
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
//static uint8_t CCP_vProcessCMDShortUp(void)
//{
//	   // Handle command only if connected
//    if (!CCP_bConnected)
//    {
//        return CCP_ERR_DISCONECT;
//    }
//
//    // Check for correct parameter
//    if (CCP_MAX_SENT_BYTES <= stCANObjRXContent->data[2])
//    {
//        out_data[1] = CCP_ERR_PARAM_OUT_RANGE;
//        return CCP_ERR_PARAM_OUT_RANGE;
//    }
//
//    // For not to operate with pubMTAPtr0
//    uint8_t* pubMTAPtrTmp;
//    CCP_vFillPtrFromCANObj(&pubMTAPtrTmp, &stCANObjRXContent->data/*stCANObjRXContent*/, 7U); // Address of the first byte to upload
//
//    // For arithmetical operations and comparisons
//    uint32_t uwAddress = (uint32_t)pubMTAPtrTmp;
//
//    // Check received addresses for legal address range
//    bool addrRangeInCalibrationArea = CCP_AddressRangeInCalibrationArea(uwAddress, uwAddress + stCANObjRXContent->data[2] - 1U);
//    bool addrRangeInDebugArea = CCP_AddressRangeInDebugArea(uwAddress, uwAddress + stCANObjRXContent->data[2] - 1U);
//    bool addrRangeInSlaveDevIdArea = CCP_AddressRangeInSlaveDevIdArea(uwAddress, uwAddress + stCANObjRXContent->data[2] - 1U);
//    if (addrRangeInCalibrationArea || addrRangeInDebugArea || addrRangeInSlaveDevIdArea)
//    {
//        if (!CCP_bWrkPage) // Reference page active
//        {
//            #ifdef ELCAR_USB
//            if ((uwWPSTART <= uwAddress) && (uwAddress <= uwWPEND)) // In calibration RAM => upload with cheating
//            {
//                // Upload memory byte to byte into CAN object
//                uint8_t ubI = 0U;
//                for ( ; ubI < stCANObjRXContent->data[2]; ubI++)
//                {
//                    // Switch into ROM
//                    uwAddress = ((uint32_t)pubMTAPtrTmp - uwWPSTART) + uwRPSTART;
//
//                    // Get sector number
//                    uint8_t CurrSect = CalRAM_GetSectorNumber((uint8_t*)uwAddress);
//
//                    // Switch pointer into RAM if sector was read into RAM
//                    if (SectID[CurrSect])
//                    {
//                        uwAddress = uwWPSTART + (uwAddress - uwRPSTART) +
//                            (uint32_t)((uint32_t)SectID[CurrSect] << CR_BIN_LOG) - (uint32_t)((uint32_t)CurrSect << CR_BIN_LOG);
//                    }
//
//                    pubMTAPtrTmp = (uint8_t*)uwAddress;
//                    out_data[ubI + 3U] = *((uint8_t*)(pubMTAPtrTmp + ubI));
//                } // end of for
//            } // end of if
//            else // Not in calibration RAM
//            {
//            #endif // ELCAR_USB
//                // Upload memory byte to byte into CAN object
//            	uint8_t ubI=0;
//                for (ubI = 0; ubI < stCANObjRXContent->data[2]; ubI++)
//                {
//                    out_data[ubI + 3U] = *((uint8_t*)(pubMTAPtrTmp + ubI));
//                }
//            #ifdef ELCAR_USB
//            }
//            #endif // ELCAR_USB
//        } // end of if
//        else // Work page active
//        {
//            #ifndef ELCAR_USB // not ELCAR USB
//            if ((uwRPSTART <= uwAddress) && (uwAddress <= uwRPEND)) // In calibration ROM => upload with cheating
//            {
//                // Upload memory byte to byte into CAN object
//                uint8_t ubI = 0U;
//                for ( ; ubI < stCANObjRXContent->data[2]; ubI++)
//                {
//                    uwAddress = (uint32_t)pubMTAPtrTmp;
//
//                    // Get sector number
//                    uint8_t CurrSect = CalRAM_GetSectorNumber((uint8_t*)uwAddress);
//
//                    // Switch pointer into RAM if sector was read into RAM
//                    if (SectID[CurrSect])
//                    {
//                        uwAddress = uwWPSTART + (uwAddress - uwRPSTART) +
//                            (uint32_t)((uint32_t)SectID[CurrSect] << CR_BIN_LOG) - (uint32_t)((uint32_t)CurrSect << CR_BIN_LOG);
//                    }
//
//                    pubMTAPtrTmp = (uint8_t*)uwAddress;
//                    out_data[ubI + 3U] = *((uint8_t*)(pubMTAPtrTmp + ubI));
//                } // end of for
//            } // end of if
//            else // Not in calibration ROM
//            {
//            #endif // #ifndef ELCAR_USB
//                // Upload memory byte to byte into CAN object
//            	uint8_t ubI=0;
//                for (ubI = 0; ubI < stCANObjRXContent->data[2]; ubI++)
//                {
//                    out_data[ubI + 3U] = *((uint8_t*)(pubMTAPtrTmp + ubI));
//                }
//            #ifndef ELCAR_USB // not ELCAR USB
//            }
//            #endif // #ifndef ELCAR_USB
//        }
//    } // end of if
//    else // Address is illegal
//    {
//         out_data[1] = CCP_ERR_ACCESS_DENIED;
//         return CCP_ERR_ACCESS_DENIED;
//    } // end of else
//    return CCP_ERR_ACKNOWLEDGE;
//} // end of CCP_vProcessCMDShortUp()



//**************************************************************************************************
// @Function      CCP_vProcessCMDClearMemory()
//--------------------------------------------------------------------------------------------------
// @Description   Command ClearMemory is reserved. Sets unknown command error code in CRM.
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
//static uint8_t CCP_vProcessCMDClearMemory(void)
//{
//    // Handle command only if connected
//    if (!CCP_bConnected)
//    {
//        return CCP_ERR_DISCONECT;
//    }
//
//    out_data[1] = CCP_ERR_UNKNOWN_COMMAND;
//    return CCP_ERR_UNKNOWN_COMMAND;
//} // end of CCP_vProcessCMDClearMemory()



//**************************************************************************************************
// @Function      CCP_vProcessCMDSelectCalPage()
//--------------------------------------------------------------------------------------------------
// @Description
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
//static uint8_t CCP_vProcessCMDSelectCalPage(void)
//{
//	   // Handle command only if connected
//    if (!CCP_bConnected)
//    {
//        return CCP_ERR_DISCONECT;
//    }
//
//    if (stCANObjRXContent->data[2]==1)
//    {
//    	CCP_bWrkPage = 1;
//    	pubMTAPtr0 = (uint8_t*)uwWPSTART;
//    	// Change the global active page flag only if the calibration is active
//    	if (CCP_bCalibration)
//    	{
//    	    bWrkPage = 1;
//    	}
//    }
//    else
//    {
//		if (pubMTAPtr0 == (uint8_t*)uwRPSTART) // ROM start address
//		{
//			CCP_bWrkPage = 0;
//
//			// Change the global active page flag only if the calibration is active
//			if (CCP_bCalibration)
//			{
//				bWrkPage = 0;
//			}
//		}
//		else // no ROM start address
//		{
//			if (pubMTAPtr0 == (uint8_t*)uwWPSTART) // RAM start address
//			{
//				CCP_bWrkPage = 1;
//
//				// Change the global active page flag only if the calibration is active
//				if (CCP_bCalibration)
//				{
//					bWrkPage = 1;
//				}
//			} // end of if
//			else // Error address
//			{
//				out_data[1] = CCP_ERR_PARAM_OUT_RANGE;
//				return CCP_ERR_PARAM_OUT_RANGE;
//			} // end of else
//		} // end of else
//    }
//    pubCalPageAddr = pubMTAPtr0;
//    return CCP_ERR_ACKNOWLEDGE;
//} // end of CCP_vProcessCMDSelectCalPage()



//**************************************************************************************************
// @Function      CCP_vProcessCMDGetSeed()
//--------------------------------------------------------------------------------------------------
// @Description   Command GetSeed is reserved. Sets unknown command error code in CRM.
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
//static uint8_t CCP_vProcessCMDGetSeed(void)
//{
//    // Handle command only if connected
//    if (!CCP_bConnected)
//    {
//        return CCP_ERR_DISCONECT;
//    }
//    if(stCANObjRXContent->data[2]!=0)
//    {
//        out_data[1] = CCP_ERR_ACCESS_DENIED;
//        return CCP_ERR_ACCESS_DENIED;
//    }
//
//    out_data[1] = 0x02;		//USER CODE
//    return CCP_ERR_ACKNOWLEDGE;
////    out_data[1] = CCP_ERR_UNKNOWN_COMMAND;
//} // end of CCP_vProcessCMDGetSeed()



//**************************************************************************************************
// @Function      CCP_vProcessCMDUnlock()
//--------------------------------------------------------------------------------------------------
// @Description   Command Unlock is reserved. Sets unknown command error code in CRM.
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
//static uint8_t CCP_vProcessCMDUnlock(void)
//{
//    // Handle command only if connected
//    if (!CCP_bConnected)
//    {
//        return CCP_ERR_DISCONECT;
//    }
//
//    out_data[1] = CCP_ERR_UNKNOWN_COMMAND;
//    return CCP_ERR_UNKNOWN_COMMAND;
//} // end of CCP_vProcessCMDUnlock()



//void CAN_vSetTransmitMsgObjStdID(const uint8 objNum,
//                                 const uint16 canId)
//{
//    // Set Standard Identifier
//     /* Source Message object  */
//         {
//             /* create message object config */
//             IfxMultican_Can_MsgObjConfig canMsgObjConfig;
//
//             IfxMultican_Can_MsgObj_initConfig(&canMsgObjConfig, &g_MulticanBasic.drivers.canSrcNode[CAN_NODE_FOR_CCP]);
//             canMsgObjConfig.msgObjId              = objNum;
//             canMsgObjConfig.messageId             = canId;
//             canMsgObjConfig.acceptanceMask        = 0x3FFFFFFFUL;
//             canMsgObjConfig.frame                 = IfxMultican_Frame_transmit;
//             canMsgObjConfig.control.messageLen    = IfxMultican_DataLengthCode_8;
//             canMsgObjConfig.control.extendedFrame = 0;
//             canMsgObjConfig.control.matchingId    = 1;
//             canMsgObjConfig.txInterrupt.srcId=IfxMultican_SrcId_0;
//             canMsgObjConfig.txInterrupt.enabled=1;
//             canMsgObjConfig.priority=11;
//
//             g_MulticanBasic.drivers.MO_ID[objNum]=canId;
//             /* initialize message object */
//             IfxMultican_Can_MsgObj_init(&g_MulticanBasic.drivers.canSrcMsgObj[objNum], &canMsgObjConfig);
//         }
//} // end of CAN_vSetTransmitMsgObjStdID()
//**************************************************************************************************
// @Function      CCP_vProcessCMDGetDAQSize()
//--------------------------------------------------------------------------------------------------
// @Description
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
static uint8_t CCP_vProcessCMDGetDAQSize(void)
{
	    // Handle command only if connected
    if (!CCP_bConnected)
    {
        return CCP_ERR_DISCONECT;
    }

    if (stCANObjRXContent.data8[2] < CCP_DAQ_LIST_MAX_NUM)
    {
        stDAQ_LIST_PARAM * pstThisDAQList = DAQLists + stCANObjRXContent.data8[2];
        stCANObjTXContent.data8[3] = CCP_DAQ_LIST_SIZE;  // number of ODTs in the list
        CCP_vFillPtrFromCANObj((uint8_t**)&(pstThisDAQList->uwDAQCANID), &stCANObjRXContent, 7U); // take ID to global var
        stCANObjTXContent.data8[4] = stCANObjRXContent.data8[2] * CCP_DAQ_LIST_SIZE;  // 1st ODT PID of the list

        // Prepare the new process resetting the list and the MO
        pstThisDAQList->blDAQIsRunning = 0; // stop current DAQ process

        // Assign a new CAN Identifier to the requested DAQ list
        pstThisDAQList->ubCANMO = DAQListsConsts[stCANObjRXContent.data8[2]].ubCANMO;
//        CAN_vSetTransmitMsgObjStdID(pstThisDAQList->ubCANMO, pstThisDAQList->uwDAQCANID);	//FIXME
        // Reset all DAQ list parameters
        //CCP_vResetDAQList(stCANObjRXContent.data8[2]);
    } // end of if
    else // other DAQ lists not available
    {
        stCANObjTXContent.data8[1] = CCP_ERR_PARAM_OUT_RANGE;
        return CCP_ERR_PARAM_OUT_RANGE;
    } // end of else
    return CCP_ERR_ACKNOWLEDGE;
} // end of CCP_vProcessCMDGetDAQSize()



//**************************************************************************************************
// @Function      CCP_vProcessCMDSetDAQPtr()
//--------------------------------------------------------------------------------------------------
// @Description
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
static uint8_t CCP_vProcessCMDSetDAQPtr(void)
{
    // Handle command only if connected
    if (!CCP_bConnected)
    {
        return CCP_ERR_DISCONECT;
    }

    if ((stCANObjRXContent.data8[2] < CCP_DAQ_LIST_MAX_NUM)
    ||  (stCANObjRXContent.data8[3] < CCP_DAQ_LIST_SIZE)
    ||  (stCANObjRXContent.data8[4] < CCP_ODT_SIZE))
    {
        ubDAQListIdx = stCANObjRXContent.data8[2];
        ubDAQODTIdx  = stCANObjRXContent.data8[3];
        ubDAQElemIdx = stCANObjRXContent.data8[4];
    } // end of if
    else
    {
        stCANObjTXContent.data8[1] = CCP_ERR_PARAM_OUT_RANGE;
        return CCP_ERR_PARAM_OUT_RANGE;
    } // end of else
    return CCP_ERR_ACKNOWLEDGE;
} // end of CCP_vProcessCMDSetDAQPtr()



//**************************************************************************************************
// @Function      CCP_vProcessCMDWriteDAQ()
//--------------------------------------------------------------------------------------------------
// @Description
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
static uint8_t CCP_vProcessCMDWriteDAQ(void)
{
	  // Handle command only if connected
    if (!CCP_bConnected)
    {
    	return CCP_ERR_DISCONECT;
    }

    if (4 < stCANObjRXContent.data8[2]) // can be 1, 2 or 4
    {
        stCANObjTXContent.data8[1] = CCP_ERR_PARAM_OUT_RANGE;
        return CCP_ERR_PARAM_OUT_RANGE;
    }

    // Get address of DAQ element
    uint8_t* pubDAQElemPtrTmp;
    CCP_vFillPtrFromCANObj(&pubDAQElemPtrTmp, &stCANObjRXContent, 7U);
    uint32_t ulAddress = (uint32_t)pubDAQElemPtrTmp; // For arithmetical operations and comparisons

    // Check received addresses for legal address range
    bool addrRangeInCalibrationArea = CCP_AddressRangeInCalibrationArea(ulAddress, ulAddress + stCANObjRXContent.data8[2] - 1U);	//FIXME
    bool addrRangeInDebugArea = CCP_AddressRangeInDebugArea(ulAddress, ulAddress + stCANObjRXContent.data8[2] - 1U);
    if (addrRangeInCalibrationArea || addrRangeInDebugArea)
    {
        stDAQ_ODT_Element_type * pstDAQ_ODT_ThisElement =
        *((DAQLists + ubDAQListIdx)->ODTs + ubDAQODTIdx) + ubDAQElemIdx;
        CCP_vFillPtrFromCANObj((uint8_t**)&(pstDAQ_ODT_ThisElement->pubAddr), &stCANObjRXContent, 7U);
        pstDAQ_ODT_ThisElement->ubSize = stCANObjRXContent.data8[2];
        pstDAQ_ODT_ThisElement->ubAddrExt = stCANObjRXContent.data8[3];
    }
//    else // Address is illegal
//    {
//         stCANObjTXContent->data8[1] = CCP_ERR_ACCESS_DENIED;
//         return CCP_ERR_ACCESS_DENIED;
//    }
    return CCP_ERR_ACKNOWLEDGE;
} // end of CCP_vProcessCMDWriteDAQ()



//**************************************************************************************************
// @Function      CCP_vProcessCMDExchangeID()
//--------------------------------------------------------------------------------------------------
// @Description
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
static uint8_t CCP_vProcessCMDExchangeID(void)
{
    // Handle command only if connected
    if (!CCP_bConnected)
    {
        return CCP_ERR_DISCONECT;
    }

    stCANObjTXContent.data8[3] = ubDeviceIdLen;
    stCANObjTXContent.data8[4] = CCP_SLAVE_DEV_ID_TYPE;
    stCANObjTXContent.data8[5] = ubResAvMsk;
    stCANObjTXContent.data8[6] = CCP_RES_PROT_MSK_VAL;

	Inca_Type=1; //set inca type =7.2
    // Set the MTA0 to the location from which the CCP master may
    // subsequently upload the requested ID using UPLOAD
    pubMTAPtr0 = (uint8_t*)ubDeviceId;
    return CCP_ERR_ACKNOWLEDGE;
} // end of CCP_vProcessCMDExchangeID()



//**************************************************************************************************
// @Function      CCP_vProcessCMDProgram()
//--------------------------------------------------------------------------------------------------
// @Description   Command Program is reserved. Sets unknown command error code in CRM.
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
//static uint8_t CCP_vProcessCMDProgram(void)
//{
//    // Handle command only if connected
//    if (!CCP_bConnected)
//    {
//        return CCP_ERR_DISCONECT;
//    }
//
//    out_data[1] = CCP_ERR_UNKNOWN_COMMAND;
//    return CCP_ERR_UNKNOWN_COMMAND;
//} // end of CCP_vProcessCMDProgram()



//**************************************************************************************************
// @Function      CCP_vProcessCMDMove()
//--------------------------------------------------------------------------------------------------
// @Description
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
//static uint8_t CCP_vProcessCMDMove(void)
//{
//	   // Handle command only if connected
//    if (!CCP_bConnected)
//    {
//        return CCP_ERR_DISCONECT;
//    }
//
//    if ((pubMTAPtr0 == (uint8_t*)uwRPSTART) && (pubMTAPtr1 == (uint8_t*)uwWPSTART))
//    {
//        CalRAM_Init(); // Clean array without writing into RAM
//    }
//    else // It's not allowed to do other variants of copying except copy whole RP into WP
//    {
//        out_data[1] = CCP_ERR_ACCESS_DENIED;
//        return CCP_ERR_ACCESS_DENIED;
//    }
//    return CCP_ERR_ACKNOWLEDGE;
//} // end of CCP_vProcessCMDMove()



//**************************************************************************************************
// @Function      CCP_vProcessCMDGetCCPVersion()
//--------------------------------------------------------------------------------------------------
// @Description
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
static uint8_t CCP_vProcessCMDGetCCPVersion(void)
{
    // Handle command only if connected
    if (!CCP_bConnected)
    {
        return CCP_ERR_DISCONECT;
    }

    stCANObjTXContent.data8[3] = CCP_MAIN_VER_IMPL;
    stCANObjTXContent.data8[4] = CCP_RELEASE_VER_IMPL;
    return CCP_ERR_ACKNOWLEDGE;
} // end of CCP_vProcessCMDGetCCPVersion()



//**************************************************************************************************
// @Function      CCP_vProcessCMDDiagService()
//--------------------------------------------------------------------------------------------------
// @Description   Command DiagService is reserved. Sets unknown command error code in CRM.
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
//static uint8_t CCP_vProcessCMDDiagService(void)
//{
//    // Handle command only if connected
//    if (!CCP_bConnected)
//    {
//        return CCP_ERR_DISCONECT;
//    }
//    if(stCANObjRXContent->data[2]!=0)
//    {
//        out_data[1] = CCP_ERR_ACCESS_DENIED;
//        return CCP_ERR_ACCESS_DENIED;
//    }
////    DFlash(0,0x5588,0);	//
//    return CCP_ERR_ACKNOWLEDGE;
////    out_data[1] = CCP_ERR_UNKNOWN_COMMAND;
//} // end of CCP_vProcessCMDDiagService()



//**************************************************************************************************
// @Function      CCP_vProcessCMDActionService()
//--------------------------------------------------------------------------------------------------
// @Description
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
//static uint8_t CCP_vProcessCMDActionService(void)
//{
//    // Handle command only if connected
//    if (!CCP_bConnected)
//    {
//        return CCP_ERR_DISCONECT;
//    }
//
//    uint16_t serviceNum = (uint16_t)((uint16_t)stCANObjRXContent->data[3] << 8) |
//                      stCANObjRXContent->data[2];
//    if (CCP_ACT_SRV_CALIBRATION == serviceNum)
//    {
//        uint8_t calibration = stCANObjRXContent->data[4];
//        switch (calibration)
//        {
//            case ON:
//                CCP_bCalibration = 1;
//                break;
//
//            case OFF:
//                CCP_bCalibration = 0;
//                break;
//
//
//            default:
//                // Unsupported parameter value
//                out_data[1] = CCP_ERR_PARAM_OUT_RANGE;
//                return CCP_ERR_PARAM_OUT_RANGE;
//                break;
//        } // end of switch
//    }
//    else // unsupported action service
//    {
//        out_data[1] = CCP_ERR_PARAM_OUT_RANGE;
//        return CCP_ERR_PARAM_OUT_RANGE;
//    }
//    return CCP_ERR_ACKNOWLEDGE;
//} // end of CCP_vProcessCMDActionService()



//**************************************************************************************************
// @Function      CCP_vProcessCMDProgram6()
//--------------------------------------------------------------------------------------------------
// @Description   Command Program6 is reserved. Sets unknown command error code in CRM.
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
//static uint8_t CCP_vProcessCMDProgram6(void)
//{
//    // Handle command only if connected
//    if (!CCP_bConnected)
//    {
//        return CCP_ERR_DISCONECT;
//    }
//
//    out_data[1] = CCP_ERR_UNKNOWN_COMMAND;
//    return CCP_ERR_ACKNOWLEDGE;
//} // end of CCP_vProcessCMDProgram6()



//**************************************************************************************************
// @Function      CCP_vProcessCMDDnload6()
//--------------------------------------------------------------------------------------------------
// @Description
//--------------------------------------------------------------------------------------------------
// @Notes         This function is processor-independent.
//--------------------------------------------------------------------------------------------------
// @ReturnValue   None.
//--------------------------------------------------------------------------------------------------
// @Parameters    None.
//**************************************************************************************************
//static uint8_t CCP_vProcessCMDDnload6(void)
//{
//    // Handle command only if connected
//    if (!CCP_bConnected)
//    {
//        return CCP_ERR_DISCONECT;
//    }
//
//    CCP_vProcessCMDDnload(stCANObjRXContent->data, out_data);
//    return CCP_ERR_ACKNOWLEDGE;
//} // end of CCP_vProcessCMDDnload6()



//****************************************** end of file *******************************************
