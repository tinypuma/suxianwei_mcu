////////////////////////////////////////////////////////////////////////////////
// Company:
// Engineer:     AHMI Team
//
// Create Date:   2018/11/15
// File Name:     protocol_uart.h
// Project Name:  ahmi_eb
//
// Revision: 1.00 - File Create 2018/11/15 by Chengbingbing
//
////////////////////////////////////////////////////////////////////////////////
#ifndef __PROTOCOL_UART_H__
#define __PROTOCOL_UART_H__

#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************
* Include Files
******************************************************************************/
#include "stdint.h"

	
/******************************************************************************
* Macros
******************************************************************************/
#define PROTOCOL_UART_VERSION                   1           /*< General uart protocol version */

#define PROTOCOL_UART_REG_ID_SEGMENT            10000       /*< IDE REG_ID and module REG_ID value segmentation*/

#define PROTOCOL_UART_REG_ID_SIZE               2           /*< The size of register id region */
#define PROTOCOL_UART_REG_VALUE_SIZE            4           /*< The size of register value region */
#define PROTOCOL_UART_STR_LEN_SIZE              1
#define PROTOCOL_UART_LONG_STR_LEN_SIZE         2
#define PROTOCOL_UART_FRAME_ERR_SIZE            1           /*< The size of frame error region */
#define PROTOCOL_UART_STATE_SIZE                1           /*, The size of frame state code region */
#define PROTOCOL_UART_REG_SET_SIZE              (PROTOCOL_UART_REG_ID_SIZE + PROTOCOL_UART_REG_VALUE_SIZE)  /*< The size of each set register command */
#define PROTOCOL_UART_REG_GET_SIZE              (PROTOCOL_UART_REG_ID_SIZE)                                 /*< The size of each get register command */
#define PROTOCOL_UART_REG_SET_STR_SIZE          (PROTOCOL_UART_REG_ID_SIZE + PROTOCOL_UART_STR_LEN_SIZE)    /*< The size of each set string register command */
#define PROTOCOL_UART_REG_GET_STR_SIZE          (PROTOCOL_UART_REG_ID_SIZE + PROTOCOL_UART_STR_LEN_SIZE)    /*< The size of each set string register command */
#define PROTOCOL_UART_REG_SET_LONG_STR_SIZE     (PROTOCOL_UART_REG_ID_SIZE + PROTOCOL_UART_LONG_STR_LEN_SIZE)    /*< The size of each set long string register command */
#define PROTOCOL_UART_REG_GET_LONG_STR_SIZE     (PROTOCOL_UART_REG_ID_SIZE + PROTOCOL_UART_LONG_STR_LEN_SIZE)    /*< The size of each set long string register command */
#define PROTOCOL_UART_REG_RESP_SIZE             (PROTOCOL_UART_REG_ID_SIZE + PROTOCOL_UART_REG_VALUE_SIZE)  /*< The size of each register response of state */
#define PROTOCOL_UART_REG_RESP_WITH_ID_SIZE     (PROTOCOL_UART_REG_ID_SIZE + PROTOCOL_UART_FRAME_ERR_SIZE) 
#define PROTOCOL_UART_STATE_RESP_SIZE(REG_NUM)  (REG_NUM + PROTOCOL_UART_STATE_SIZE + PROTOCOL_UART_FRAME_ERR_SIZE) /*< The size of all register response of state */
#define PROTOCOL_UART_STR_REG_GET_SIZE          3
#define PROTOCOL_UART_LONG_STR_REG_GET_SIZE     4

#define PROTOCOL_UART_M2S_FUNC_MASK             0x70
#define PROTOCOL_UART_S2M_FUNC_MASK             0x40

#define PROTOCOL_UART_M2S_FUNC_SET_REG          0x00
#define PROTOCOL_UART_M2S_FUNC_SET_STR_REG      0x10
#define PROTOCOL_UART_M2S_FUNC_GET_STR_REG      0x20
#define PROTOCOL_UART_M2S_FUNC_SET_REG_FORCE_RESP 0x30
#define PROTOCOL_UART_M2S_FUNC_GET_REG          0x40
#define PROTOCOL_UART_M2S_FUNC_SET_LONG_STR_REG 0x50
#define PROTOCOL_UART_M2S_FUNC_GET_LONG_STR_REG 0x60
#define PROTOCOL_UART_M2S_FUNC_TBD5             0x70

#define PROTOCOL_UART_S2M_FUNC_RESP_REG         0x00
#define PROTOCOL_UART_S2M_FUNC_RESP_STR_REG     0x10
#define PROTOCOL_UART_S2M_FUNC_RESP_STATE_WITH_ID 0x20
#define PROTOCOL_UART_S2M_FUNC_RESP_LONG_STR_REG  0x30
#define PROTOCOL_UART_S2M_FUNC_RESP_STATE       (PROTOCOL_UART_S2M_FUNC_MASK)
#define PROTOCOL_UART_M2S_FUNC_RESP_TBD3        0x50
#define PROTOCOL_UART_M2S_FUNC_RESP_TBD4        0x60
#define PROTOCOL_UART_M2S_FUNC_RESP_TBD5        0x70

#define PROTOCOL_UART_M2S_RESP_FLAG             0x80

#define PROTOCOL_UART_REG_NUM_MAX               16          /*< The maximum number of register with one frame */
#define PROTOCOL_UART_DATA_SIZE_MIN             2
#define PROTOCOL_UART_DATA_SIZE_MAX             480
#define PROTOCOL_UART_FRAME_SIZE_MIN            7           /*< The minimum size of one frame */
#define PROTOCOL_UART_FRAME_SIZE_MAX            480         /*< The maximum size of one frame */
#define PROTOCOL_UART_SET_STR_REG_MAX           32          /*< Maximum size of once set string register */
#define PROTOCOL_UART_VERIFY_SIZE_MAX           2
#define PROTOCOL_UART_NUM_OF_STR_IN_FRAME_MAX   (PROTOCOL_UART_REG_NUM_MAX*PROTOCOL_UART_SET_STR_REG_MAX)
#define PROTOCOL_UART_LONG_STR_SIZE_MAX         480

#define PROTOCOL_UART_M2S_FRAME_HEAD            0xA5        /*< The head byte of from master to slave */
#define PROTOCOL_UART_S2M_FRAME_HEAD            0x5A        /*< The head byte of from salve to master */
#define PROTOCOL_UART_FRAME_TAIL                0xC3        /*< The tail byte */

// Frame error define
#define PROTOCOL_UART_FRAME_ERR_CRC             0x80        /*< CRC verify error */
#define PROTOCOL_UART_FRAME_ERR_LEN             0x40        /*< Frame length error */
#define PROTOCOL_UART_FRAME_ERR_CMD_UNSUPPORT	0x20		/*< Cmd not support error */

// Register setting error define
#define PROTOCOL_UART_REG_ERR_OUT_OF_RANGE      0x40        /*< Out of range */
#define PROTOCOL_UART_REG_ERR_CANNOT_SET        0x80        /*< Not support settings */

/******************************************************************************
* Types
******************************************************************************/
typedef void (*SlaveUartTransmitFunc)(uint8_t* dat, uint16_t len);

typedef enum
{
    PROT_UART_RESP_TYPE_NONE,                               /*< No need to reply */
    PROT_UART_RESP_TYPE_REG,                                /*< Need to reply to the register value */
    PROT_UART_RESP_TYPE_STATE,                              /*< Need to reply to status information */
} ProtUartRespType_t;

typedef struct
{
    uint8_t     mState;
    uint8_t     mFrameErr;
    uint8_t     mRegErr[PROTOCOL_UART_REG_NUM_MAX];
} StateInfo_t;

typedef struct
{
    ProtUartRespType_t  mType;
    StateInfo_t         mState;
    uint8_t             mRegNum;
    uint16_t            mRegID[PROTOCOL_UART_REG_NUM_MAX];
    uint32_t            mRegValue[PROTOCOL_UART_REG_NUM_MAX];
} ProtUartMasterResp_t;

typedef struct
{
    int8_t  mIndex;
    uint8_t mSize;
} RegionInfo_t;

typedef struct
{
    RegionInfo_t mHead;
    RegionInfo_t mVersion;
    RegionInfo_t mCmd;
    RegionInfo_t mData;
    RegionInfo_t mVerify;
    RegionInfo_t mTail;
} FrameRegion_t;

typedef enum
{
    PROT_VERSION_NOT_SUPPORT,
    PROT_VERSION_SUPPORT,

    PROT_VERSION_ERR,
} ProtVersion_enum;

typedef enum
{
    DATA_VERIFY_TYPE_NONE,
    DATA_VERIFY_TYPE_CRC16_MODBUS,
    DATA_VERIFY_TYPE_CHECKSUM16,

    DATA_VERIFY_TYPE_ERR,
} DataVerifyType_enum;

typedef enum
{
    RESP_MODE_SYNC = 0,
    RESP_MODE_DIRECT,   // direct respond when cpu0 receive command

    RESP_MODE_ERR,
} RespMode_enum;

typedef struct
{
    ProtVersion_enum mProtVersion;  // Is or not to support the protocol version for compatibility with different versions of the protocol
    DataVerifyType_enum DataVerify; // Communicate data verify type	
    RespMode_enum mRespMode;
    
} ProtUartConfig_t;

typedef enum
{
    SLAVE_DECODE_STATE_NONE,
    SLAVE_DECODE_STATE_HEAD,
    SLAVE_DECODE_STATE_VERSION,
    SLAVE_DECODE_STATE_CMD,
    SLAVE_DECODE_STATE_DATA,
    SLAVE_DECODE_STATE_VERIFY,
    SLAVE_DECODE_STATE_TAIL,

    SLAVE_DECODE_STATE_ERR,
} SlaveDecodeState_enum;

typedef enum
{
    SET_REG_DATA_ANALYSIS_STEP_INIT = 0,
    SET_REG_DATA_ANALYSIS_STEP_ID,
    SET_REG_DATA_ANALYSIS_STEP_VAL,

    SET_REG_DATA_ANALYSIS_STEP_ERR,
} SetRegDataAnalysisStep_enum;

typedef enum
{
    GET_REG_DATA_ANALYSIS_STEP_INIT = 0,
    GET_REG_DATA_ANALYSIS_STEP_ID,

    GET_REG_DATA_ANALYSIS_STEP_ERR,
} GetRegDataAnalysisStep_enum;

typedef enum
{
    SET_STR_REG_DATA_ANALYSIS_STEP_INIT = 0,
    SET_STR_REG_DATA_ANALYSIS_STEP_RESERVED,
    SET_STR_REG_DATA_ANALYSIS_STEP_ID,
    SET_STR_REG_DATA_ANALYSIS_STEP_NUM,
    SET_STR_REG_DATA_ANALYSIS_STEP_STR,

    SET_STR_REG_DATA_ANALYSIS_STEP_ERR,
} SetStrRegDataAnalysisStep_enum;

typedef enum
{
    SET_LONG_STR_REG_DATA_ANALYSIS_STEP_INIT = 0,
    SET_LONG_STR_REG_DATA_ANALYSIS_STEP_ID,
    SET_LONG_STR_REG_DATA_ANALYSIS_STEP_NUM,
    SET_LONG_STR_REG_DATA_ANALYSIS_STEP_STR,

    SET_LONG_STR_REG_DATA_ANALYSIS_STEP_ERR,
} SetLongStrRegDataAnalysisStep_enum;

typedef enum
{
    GET_STR_REG_DATA_ANALYSIS_STEP_INIT = 0,
    GET_STR_REG_DATA_ANALYSIS_STEP_ID,
    GET_STR_REG_DATA_ANALYSIS_STEP_NUM,

    GET_STR_REG_DATA_ANALYSIS_STEP_ERR,
} GetStrRegDataAnalysisStep_enum, GetLongStrRegDataAnalysisStep_enum;

typedef struct
{
    uint32_t mID;
    uint32_t mVal;
} SetReg_t;

typedef struct
{
    uint32_t mID;
} GetReg_t;

typedef struct
{
    uint32_t mID;
    uint32_t mNum;
    uint8_t* pStr;
} SetStrReg_t, SetLongStrReg_t, RespStrReg_t, RespLongStrReg_t;

typedef struct
{
    uint32_t mID;
    uint32_t mNum;
} GetStrReg_t, GetLongStrReg_t;

typedef struct
{
    //uint8_t mHead;                                          /*< Head */
    uint8_t mVersion;                                       /*< Protocol version */
    uint8_t mReqRespFlag;                                   /*< Request reply flag */
    uint8_t mFunc;                                          /*< Function code */
    uint8_t mOpRegNum;                                      /*< Number of set or get register, range: 1 - 16 */
    //uint8_t mState;                                         /*< State code */
    uint8_t mFrameErr;                                      /*< Frame error code */
    union 
    {
        SetReg_t SetReg[PROTOCOL_UART_REG_NUM_MAX];
        GetReg_t  GetReg[PROTOCOL_UART_REG_NUM_MAX];
        SetStrReg_t SetStrReg;
        GetStrReg_t GetStrReg;
    }mOpera;
    union 
    {
        SetRegDataAnalysisStep_enum mSetReg;
        GetRegDataAnalysisStep_enum mGetReg;
        SetStrRegDataAnalysisStep_enum mSetStrReg;
        GetStrRegDataAnalysisStep_enum mGetStrReg;
    }mDataAnalysisStep;
    SlaveDecodeState_enum mDecodeState;
    uint8_t  mOpRegCnt;
    uint16_t mTmpCnt;
    uint16_t mDecodePosi;
    uint8_t mVerify[PROTOCOL_UART_VERIFY_SIZE_MAX];

    uint16_t mCalcLen;                                      /*< the data length of calculate according to mOpRegCnt(set 
                                                                or get reg frame) or string length(set or get string/long
                                                                string reg)*/
    uint16_t mRecvCnt;                                      /*< the data count of real receive*/

    //uint16_t mDeocdeLen;
    //uint16_t mDataPosi;
    uint8_t pBuffer[PROTOCOL_UART_FRAME_SIZE_MAX];
} ProtUartFrameData_t;

typedef struct
{
    uint32_t mID;
    uint32_t mState;
} RespRegState_t;

typedef struct
{
    uint8_t mFrameErr;
    uint8_t mRegNum;
    RespRegState_t* pReg;
} RespState_t;

typedef struct
{
    uint8_t mRegNum;
    SetReg_t* pReg;
} RespReg_t;

typedef enum
{
    FRAME_EXTRA_STATE_NONE,

    FRAME_EXTRA_STATE_HEAD = FRAME_EXTRA_STATE_NONE,
    FRAME_EXTRA_STATE_VERSION,
    FRAME_EXTRA_STATE_CMD,
    FRAME_EXTRA_STATE_LEN,
    FRAME_EXTRA_STATE_STR_LEN,
    FRAME_EXTRA_STATE_DATA,
} FrameExtraState_t;

typedef enum
{
    PROT_UART_DECODE_UNCOMPLETE,          /*< Decode uncomplete */
    PROT_UART_DECODE_SUCCESS,             /*< Deocde compplete and success */
    PROT_UART_DEOCDE_FUNC_CODE_UNSUPPORT, /*< Decode error, unsupport this function code */
    PROT_UART_DEOCDE_OUT_RANGE,           /*< Decode error, the data out of range */
    PROT_UART_DECODE_DATA_TOO_LARGE,      /*< Decode eroor, length of the data is too long */
    PROT_UART_DECODE_VERIFY_UNSUPPORT,    /*< Decode error, unsupport this verify type */
    PROT_UART_DECODE_VERIFY_ERR,          /*< Decode error, verify error */
    PROT_UART_DECODE_OTHER_FAULT,

    PORT_UART_DECODE_ERR,
} ProtUartDecodeResult_t;

typedef struct
{
    uint8_t mReserved;
} AHMIProtDecodeExtInfo_t;

typedef void (*ProtUart_ResponseCallbackFunc)(uint8_t* buf, uint16_t len);

typedef struct
{
    ProtUart_ResponseCallbackFunc pResponseCallbackFunc;
    uint32_t mConfigParaFlashAddr;
    ProtVersion_enum mProtVersion;  // Is or not to support the protocol version for compatibility with different versions of the protocol
    DataVerifyType_enum DataVerify; // Communicate data verify type
    
} AHMIProtInitPara_t;

/******************************************************************************
* Extern Functions
******************************************************************************/
/**
  * @brief  Initialization AHMI protocol compatibility and conversion function 
  * @note
  * @param  para: initial parameter of ahmi protocol process
  * @retval None
  */
void ProtUart_Init( AHMIProtInitPara_t* para );

/**
  * @brief  uart receive data decode
  * @note
  * @param  buffer: data
  * @param  len: data lenght
  * @param  ext_info: input external information
  * @retval None
  */
void ProtUart_Decode(uint8_t* buffer, uint16_t len, AHMIProtDecodeExtInfo_t* ext_info);

/**
  * @brief  Extract frame
  * @note
  * @param  buffer: valid data buffer
  * @param  dat: input data
  * @param  buffer_size: size of buffer
  * @param  timeout_flag: frame receive timeout flag
  * @retval 0: no valid frame, other: length of valid frame.
  */
uint16_t ProtUart_SlaveFrameExtract(uint8_t *buffer, uint8_t dat, uint16_t buffer_size, uint8_t timeout_flag);

/**
  * @brief  Add register to frame
  * @note   If the frame is get register value, the value can be set freely.
  * @param  frame: frame
  * @param  reg_id: register id
  * @param  value: register value
  * @retval 0: not full, 1: frame full, add fail
  */
uint8_t ProtUart_MasterAddReg(ProtUartFrameData_t *frame, uint16_t reg_id, uint32_t value);

/**
  * @brief  Set response flag in master frame
  * @note
  * @param  frame: frame data
  * @param  resp_flag: 0: No response required, 1: Response required
  * @retval None
  */
void ProtUart_MasterSetResp(ProtUartFrameData_t *frame, uint8_t resp_flag);

/**
  * @brief  Set function flag in master frame
  * @note
  * @param  frame: frame data
  * @param  func: 0: set register, other: get register
  * @retval None
  */
void ProtUart_MasterSetFunc(ProtUartFrameData_t *frame, uint8_t func);

/**
  * @brief  Master frame data encoding
  * @note
  * @param  dat: encode data
  * @param  frame: frame data
  * @retval data lenght
  */
uint16_t ProtUart_MasterEncode(uint8_t *dat, ProtUartFrameData_t *frame);

/**
  * @brief  Extract frame
  * @note
  * @param  buffer: valid data buffer
  * @param  dat: input data
  * @retval 0: no valid frame, other: length of valid frame.
  */
uint16_t ProtUart_MasterFrameExtract(uint8_t *buffer, uint8_t dat);

/**
  * @brief  init of frame data
  * @note
  * @param  frame: frame data
  * @retval None
  */
void ProtUart_FrameDataInit(ProtUartFrameData_t* frame);

uint16_t ProtUart_RespStateEncode(uint8_t* buffer, RespState_t* resp);
uint16_t ProtUart_RespRegEncode(uint8_t* buffer, RespReg_t* resp);
uint16_t ProtUart_RespStrRegEncode(uint8_t* buffer, RespStrReg_t* resp);
uint16_t ProtUart_RespLongStrRegEncode(uint8_t* buffer, RespStrReg_t* resp);
/**
  * @brief  check gc9003 uart rx shift
  * @note
  * @param
  * @retval
  */
void ProtUart_CheckUartRxShift( void );

#ifdef __cplusplus
}
#endif

#endif
