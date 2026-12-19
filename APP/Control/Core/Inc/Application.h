#ifndef __APPLICATION_H__
#define __APPLICATION_H__
#include "usart.h"
#include "gpio.h"

typedef enum {FALSE = 0, TRUE = !FALSE} bool;

static void SerialPutChar(USART_TypeDef* USARTx,uint8_t c);

extern bool    System_Uart_CmdState;									     //命令空闲
extern bool 		Recive_Flag;
extern bool		Readcode_Flag;														//条码标志位
extern bool 		Release_Flag;															//放行标志位
extern bool		Alarm_Flag;																//报警和解除报警
extern bool 		SetAlarm_Flag;															//报警标志位
extern bool 		ClearAlarm_Flag;															//解除报警标志位

/*****************************IO类型******************************************************/
#define Set_Y00  		HAL_GPIO_WritePin(C_IN1_GPIO_Port,C_IN1_Pin,GPIO_PIN_SET)
#define Reset_Y00 	HAL_GPIO_WritePin(C_IN1_GPIO_Port,C_IN1_Pin,GPIO_PIN_RESET)
#define Set_Y01  		HAL_GPIO_WritePin(C_IN2_GPIO_Port,C_IN2_Pin,GPIO_PIN_SET)
#define Reset_Y01 	HAL_GPIO_WritePin(C_IN2_GPIO_Port,C_IN2_Pin,GPIO_PIN_RESET)
#define Set_Y02  		HAL_GPIO_WritePin(C_IN3_GPIO_Port,C_IN3_Pin,GPIO_PIN_SET)
#define Reset_Y02 	HAL_GPIO_WritePin(C_IN3_GPIO_Port,C_IN3_Pin,GPIO_PIN_RESET)
#define Set_Y03  		HAL_GPIO_WritePin(C_IN4_GPIO_Port,C_IN4_Pin,GPIO_PIN_SET)
#define Reset_Y03 	HAL_GPIO_WritePin(C_IN4_GPIO_Port,C_IN4_Pin,GPIO_PIN_RESET)
#define Set_Y04  		HAL_GPIO_WritePin(C_IN5_GPIO_Port,C_IN5_Pin,GPIO_PIN_SET)
#define Reset_Y04 	HAL_GPIO_WritePin(C_IN5_GPIO_Port,C_IN5_Pin,GPIO_PIN_RESET)
#define Set_Y05  		HAL_GPIO_WritePin(C_IN6_GPIO_Port,C_IN6_Pin,GPIO_PIN_SET)
#define Reset_Y05 	HAL_GPIO_WritePin(C_IN6_GPIO_Port,C_IN6_Pin,GPIO_PIN_RESET)
#define Set_Y06  		HAL_GPIO_WritePin(C_IN7_GPIO_Port,C_IN7_Pin,GPIO_PIN_SET)
#define Reset_Y06 	HAL_GPIO_WritePin(C_IN7_GPIO_Port,C_IN7_Pin,GPIO_PIN_RESET)
#define Set_Y07  		HAL_GPIO_WritePin(C_IN8_GPIO_Port,C_IN8_Pin,GPIO_PIN_SET)
#define Reset_Y07 	HAL_GPIO_WritePin(C_IN8_GPIO_Port,C_IN8_Pin,GPIO_PIN_RESET)

#define Set_Y10  		HAL_GPIO_WritePin(C_IN9_GPIO_Port,C_IN9_Pin,GPIO_PIN_SET)
#define Reset_Y10 	HAL_GPIO_WritePin(C_IN9_GPIO_Port,C_IN9_Pin,GPIO_PIN_RESET)
#define Set_Y11  		HAL_GPIO_WritePin(C_IN10_GPIO_Port,C_IN10_Pin,GPIO_PIN_SET)
#define Reset_Y11 	HAL_GPIO_WritePin(C_IN10_GPIO_Port,C_IN10_Pin,GPIO_PIN_RESET)
#define Set_Y12  		HAL_GPIO_WritePin(C_IN11_GPIO_Port,C_IN11_Pin,GPIO_PIN_SET)
#define Reset_Y12 	HAL_GPIO_WritePin(C_IN11_GPIO_Port,C_IN11_Pin,GPIO_PIN_RESET)
#define Set_Y13  		HAL_GPIO_WritePin(C_IN12_GPIO_Port,C_IN12_Pin,GPIO_PIN_SET)
#define Reset_Y13 	HAL_GPIO_WritePin(C_IN12_GPIO_Port,C_IN12_Pin,GPIO_PIN_RESET)
#define Set_Y14  		HAL_GPIO_WritePin(C_IN13_GPIO_Port,C_IN13_Pin,GPIO_PIN_SET)
#define Reset_Y14 	HAL_GPIO_WritePin(C_IN13_GPIO_Port,C_IN13_Pin,GPIO_PIN_RESET)
#define Set_Y15  		HAL_GPIO_WritePin(C_IN14_GPIO_Port,C_IN14_Pin,GPIO_PIN_SET)
#define Reset_Y15 	HAL_GPIO_WritePin(C_IN14_GPIO_Port,C_IN14_Pin,GPIO_PIN_RESET)
#define Set_Y16  		HAL_GPIO_WritePin(C_IN15_GPIO_Port,C_IN15_Pin,GPIO_PIN_SET)
#define Reset_Y16 	HAL_GPIO_WritePin(C_IN15_GPIO_Port,C_IN15_Pin,GPIO_PIN_RESET)
#define Set_Y17  		HAL_GPIO_WritePin(C_IN16_GPIO_Port,C_IN16_Pin,GPIO_PIN_SET)
#define Reset_Y17 	HAL_GPIO_WritePin(C_IN16_GPIO_Port,C_IN16_Pin,GPIO_PIN_RESET)

#define Get_X00			HAL_GPIO_ReadPin(C_X00_GPIO_Port,C_X00_Pin)
#define Get_X01			HAL_GPIO_ReadPin(C_X01_GPIO_Port,C_X01_Pin)
#define Get_X02			HAL_GPIO_ReadPin(C_X02_GPIO_Port,C_X02_Pin)
#define Get_X03			HAL_GPIO_ReadPin(C_X03_GPIO_Port,C_X03_Pin)
#define Get_X04			HAL_GPIO_ReadPin(C_X04_GPIO_Port,C_X04_Pin)
#define Get_X05			HAL_GPIO_ReadPin(C_X05_GPIO_Port,C_X05_Pin)
#define Get_X06			HAL_GPIO_ReadPin(C_X06_GPIO_Port,C_X06_Pin)
#define Get_X07			HAL_GPIO_ReadPin(C_X07_GPIO_Port,C_X07_Pin)
/*****************************命令类型******************************************************/

#define System_COMMAND_Code								System_Uart_RxBuffer[4]

/*****************************BUS 命令码********************************************************/

#define COMMAND_Info_Query				  0xFF					 //FCT模块信息查询
#define CmdReadUID                  0xF1           //读取芯片用户ID 
#define CmdSetSystemReset           0xF2           //系统复位

#define CmdSetOutput              0xC1           //设置输出
#define CmdReadInput							0xC2					//读取输入

/*****************************应答类型********************************************************/

#define RESPONSE_Correct						0x01		//命令正确
#define RESPONSE_Error							0x02    //命令错误
#define RESPONSE_VoidCom						0x03    //命令无效


#define RESPONSE_Void								0x55 				 //空应答
#define RESPONSE_VoidCommand				0xFF				//无效命令
#define RESPONSE_VerifyError				0xAA			 //校验出错
#define RESPONSE_OperationSuccess		0x11		  //操作成功
#define RESPONSE_OperationFail			0x22		 //操作失败
#define RESPONSE_Busy								0x33		//应答忙

#define RESPONSE_TransmitError			RESPONSE_VerifyError



void System_UART_Receiver(void);
void System_UART_COMDDisposal(void);
void Return_OperateState(USART_TypeDef* USARTx,uint8_t RetComd);
void Send_DataFrame(USART_TypeDef* USARTx,uint8_t* SourceBuffer,uint8_t DataLength);
void Send_String(USART_TypeDef* USARTx, const char* str);
void Send_Star_Data(USART_TypeDef* USARTx);
void SendFrame(uint8_t *frame, uint16_t length);
void InputScan(void);
void delayCount(int ms);
void Alarm(void);
void ManualMode(void);
void Release(void);
void KEY3(void);
//uint8_t CheckReadcodeIn1s(bool *Flag);
//uint8_t ProcessReadcodeCheck(bool *Flag);
#define System_UART huart3



#endif
