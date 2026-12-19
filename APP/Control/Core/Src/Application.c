#include "Application.h"
#include "stdio.h"
#include "string.h"
#include "math.h"

//**************************** 485IO定义 ***********************************//
#define RE_DE_H()  	HAL_GPIO_WritePin(DE_GPIO_Port,DE_Pin,GPIO_PIN_SET)
#define RE_DE_L()  	HAL_GPIO_WritePin(DE_GPIO_Port,DE_Pin,GPIO_PIN_RESET)

#define Check_Code_Size 6
#define ReadCode1_Code_Size 10
#define Release_Code_Size 11
#define SetAlarm_Code_Size 10
#define ClearAlarm_Code_Size 14
const uint8_t Check_Code[Check_Code_Size]={0xAC,0x04,0x00,0x4F,0x13,0x10};
const uint8_t Readcode1_Code[ReadCode1_Code_Size]={0x4B,0x54,0x43,0x47,0x45,0x54,0x53,0x4E,0x13,0x10};
const uint8_t Release_Code[Release_Code_Size]={0x4B,0x54,0x43,0x54,0x45,0x53,0x54,0x4F,0x52,0x13,0x10};
const uint8_t SetAlarm_Code[SetAlarm_Code_Size]={0x4B,0x54,0x43,0x45,0x52,0x52,0x4F,0x52,0x13,0x10};
const uint8_t ClearAlarm_Code[ClearAlarm_Code_Size]={0x4B,0x54,0x43,0x45,0x52,0x52,0x4F,0x52,0x54,0x4F,0x4F,0x4B,0x13,0x10};

uint8_t System_Uart_RxBuffer[64];
bool    System_Uart_CmdState;									     //命令空闲
bool		Recive_Flag;															//应答接收标志位
bool		Readcode_Flag;														//条码标志位
bool 		Release_Flag;															//放行标志位
bool		Alarm_Flag;																//报警和解除报警
bool 		SetAlarm_Flag;															//报警标志位
bool 		ClearAlarm_Flag;															//解除报警标志位
char	      ModuleDescriptor[]="NTI-ZCSW-V1 (%s %s)";//版本信息号
uint8_t     TempBuffer[30];
static uint8_t Step = 0;

uint16_t DelayCount = 0;	//动作延时

//uint8_t CX00_COM = 0;

typedef enum
{
  Wait       	= 0x00U,
  Start    		= 0x01U,
  ReadCode1   = 0x02U,
  Test  			= 0x03U,
	Release1 		= 0x04U,//放行模式1无产品的情况下
	Release2 		= 0x05U,//放行模式2有产品测试完的情况下
	SetAlarm		=	0x06U,
	ClearAlarm 	= 0x07U,
		
} WorkStatus;				//工作状态


void Release(void)//放行函数
{
	
	Reset_Y03;//红灯
	Reset_Y06;//蜂鸣器
	Set_Y13;//放行信号
	HAL_Delay(500);//
	Set_Y05;//绿灯
	Reset_Y13;
}


void KEY3(void)//KEY 3放行脚踏按键
{
	if(Get_X05==0)//退出对接
	{	
		if(Get_X06==0)
		{
			Release();//放行信号
		}
		else
		{
			Reset_Y01;//放下我们的阻挡器
			HAL_Delay(200);
			Release();
		}
	}
	else//未退出对接
	{
		Reset_Y00;
		HAL_Delay(500);
		if(Get_X06==0)
		{
			Release();//放行信号
		}
		else
		{
			Reset_Y01;//放下我们的阻挡器
			HAL_Delay(500);
			
		//解除声光报警						
			Release();
		}
	}
}

// 输出状态变量（0：复位状态，1：置位状态）
//Y00,Y01,Y13
uint8_t outputStates[3] = {0};  // 初始状态都为复位状态
/**
 * @brief  检测具体按下的按键
 * @retval 0：无按键按下；1~3：分别对应X01,X02,X07按键
 */

uint8_t Key(void)
{
	// 检测按键（低电平为按下），带简单优先级（先检测的优先）
	if (Get_X01 == 0) return 1;//对接控制按钮
	if (Get_X02 == 0) return 2;//阻挡器控制按钮
	if (Get_X07 == 0) return 3;//放行脚踏
	return 0;
}


void UpdateOutput(uint8_t index)
{
	// 根据状态数组的值设置输出（1：置位，0：复位）
	switch(index)
	{
		case 0:  outputStates[0] ? Set_Y00 : Reset_Y00; break;
		case 1:  outputStates[1] ? Set_Y01 : Reset_Y01; break;
		default: break; // 无效索引
	}
			
}
/**
 * @brief  按键处理函数：检测按键并控制对应输出取反
 */
void ManualMode(void)
{
	static uint32_t pressTime[2] = {0};  // 记录每个按键的按下时间
	static uint8_t keyState[2] = {0};    // 记录每个按键的状态（0：未按下，1：已按下）
	//按键3不用翻转
	uint8_t currentKey = Key();          // 获取当前按键,1,2,3
	uint32_t currentTick = uwTick;
    
    // 处理按键按下
	if(currentKey==3)//放行按键按下
	{	
		KEY3();
		outputStates[0]=0;
		outputStates[1]=0;
	}		
	else
	{
		if (currentKey != 0)//1,2,3
		{
			uint8_t keyIndex = currentKey - 1;  // 转换为数组索引（0~7）//0,1,2
			
			// 只在按键首次按下时记录时间
			if (keyState[keyIndex] == 0)
			{
				keyState[keyIndex] = 1;
				pressTime[keyIndex] = currentTick;
			}
		}
		// 处理按键释放（判断按键是否有效按下）
		else
		{
			// 遍历所有按键，检查是否有释放的按键
			for (uint8_t i = 0; i < 2; i++)
			{
				if (keyState[i] == 1)
				{
					// 按键按下时间在10ms~1000ms之间（有效按键，过滤抖动和长按）
					if ((currentTick - pressTime[i] > 10) && 
							(currentTick - pressTime[i] < 1000))
					{
						// 对应输出状态取反
						outputStates[i] = !outputStates[i];
						// 更新硬件输出
						UpdateOutput(i);
					}		
					// 无论是否有效，都重置按键状态
					keyState[i] = 0;
				}
			}
		}
	}
}

void InputScan(void)//自动测试
{	
//	static  uint8_t Results[10] = {0};
//	static 	 uint8_t Result=0;
	static uint8_t i=0;
	static uint8_t	cnt=0;
	const uint8_t Start_frame[] = {0x4B, 0x54, 0x43, 0x5A, 0x44,0x44,0x43,0x13,0x10};
	static uint32_t Timeout=0;	 
	switch(Step)
	{
		case Wait:			
		Reset_Y01;//阻挡器默认状态升起阻挡器
		if(Get_X03 == 0)	//检测到位信号Get_X03 == 0有工装板Get_X03 == 1无工装板
		{
			if(Get_X04 == 0)	//检测是否有产品Get_X04 == 0有产品Get_X04 == 1无产品
			{
				Step = Start;		//跳转到开始测试
			}
			else
				Step = Release1;		//跳转到无产品放行模式
							
		}				
		break;
/***********************************************************************************************/							
		case Start:
			switch(i)
			{
				case 0:
					Set_Y00;//对接电磁阀
					i=1;
				break;
				case 1:
					SendFrame((uint8_t*)Start_frame, sizeof(Start_frame));
					i=2;
					Timeout=uwTick;
				break;			
				case 2:
//先判断是否有应答即应答接收标志位是否为1
					if(Recive_Flag )
					{
//接收到了数据
						Step =  ReadCode1;//开始测试计算机应答了进入读码方式1
//					Recive_Flag=0;//清除应答标志位
					}
					else//未接收到应答
					{
						if((uwTick-1000)>=Timeout)//判断是否超时1S
						{//如果超时	
							if(cnt>10)
							{
							//报警
								i=3;
								cnt=0;
							}
							else 
							{
							//重新发送
								i=1;
								cnt++;
							}
						}
					}
				break;
				case 3:
					Step = SetAlarm;
					i=0;
					break;
									
			}
		break;
/***********************************************************************************************/							
		case ReadCode1:	
			if(Readcode_Flag)
			{
				SendFrame((uint8_t *)Check_Code, sizeof(Check_Code));//读码设备应答
				Set_Y03;//控制条码枪
				HAL_Delay(2000);//延时2S
				Reset_Y03;
				Readcode_Flag=FALSE;//读码标志位清0
				Step = Test;
			}
		break;		
		case Test:
			if(Release_Flag)
			{
				Step=Release2;
			}
			else
			{
				Step=Test;
			}
		break;
/***********************************************************************************************/												
		case Release1://无产品放行模式
			Set_Y13;//放行信号
			Reset_Y00;//退出对接
			HAL_Delay(1000);//延时1S
			while(Get_X03==0)//当无到位信号时表明工装板已经走完，当无工装板
			{
				Set_Y01;//阻挡气缸电池阀，放下阻挡器让工装板流走
			}
			Reset_Y01;//升起阻挡器	
			Reset_Y13;//清除对接信号
			Step=Wait;
		break;
/***********************************************************************************************/									
		case Release2://测试完成放行模式
			if(Release_Flag)
				{
					SendFrame((uint8_t *)Check_Code, sizeof(Check_Code));//放行设备应答
					Set_Y13;//放行信号
					Reset_Y03;//红灯
					Reset_Y06;//蜂鸣器
					HAL_Delay(100);//
					Set_Y05;//绿灯
					Reset_Y00;//退出对接
					HAL_Delay(1000);//延时2S
					Set_Y01;//阻挡气缸电池阀，放下阻挡器
					while(Get_X03)//放行后无工装板
					{
						Set_Y01;//阻挡气缸电池阀，放下阻挡器让工装板流走
					}
					Reset_Y01;//升起阻挡器	
					Reset_Y13;//清除对接信号
					Release_Flag=FALSE;//读码标志位清0
					Step = Wait;
				}
		break;
/***********************************************************************************************/							
		case SetAlarm://报警
				Reset_Y05;//绿灯
				HAL_Delay(100);//
				Set_Y03;//红灯
				Set_Y06;//蜂鸣器
				while(!ClearAlarm_Flag)
				{
				 HAL_Delay(10);
				}
				Step=ClearAlarm;
				ClearAlarm_Flag=FALSE;
		break;
/***********************************************************************************************/							
		case ClearAlarm:
				Reset_Y03;//红灯
				Reset_Y06;//蜂鸣器
				HAL_Delay(100);//
				Set_Y05;//绿灯
				Reset_Y00;//退出对接
				HAL_Delay(1000);//延时2S
				Set_Y00;//重新对接
				Step=Wait;
		break;
		default:
		break;
		}		//		delayCount(500);
}
/////***********************************************************************************************
//// * 名    称: CheckReadcodeIn1s()
//// * 功    能: 基础检测函数，在 1 秒内实时监测标志位状态
//// * 入口参数: 无
//// * 出口参数: 无
////***********************************************************************************************/	
//	uint8_t CheckReadcodeIn1s(bool *Flag) {
//    uint32_t start_time = HAL_GetTick();  // 获取开始时间（毫秒）
//    
//    // 1秒内持续检查标志位
//    while (HAL_GetTick() - start_time < 1000) {
//        if (*Flag == 1) {
//            return 1;  // 检测到标志位为1，立即返回
//        }
//        HAL_Delay(1);  // 短暂延时，降低CPU占用
//    }
//    return 0;  // 1秒内未检测到标志位为1
//}
//	
/////***********************************************************************************************
//// * 名    称: ProcessReadcodeCheck()
//// * 功    能: 主控制函数，实现 10 次循环检测逻辑
//// * 入口参数: 无
//// * 出口参数: 无
////***********************************************************************************************/
//	uint8_t ProcessReadcodeCheck(bool *Flag) {
//    for (uint8_t i = 0; i < 10; i++) {
//        // 每次循环执行1秒检测
//        if (CheckReadcodeIn1s(Flag) == 1) {
//            return 1;     // 立即退出，停止后续检测
//        }
//        // 可选：两次检测之间添加间隔（根据需求调整）
//        // HAL_Delay(200);  // 例如：间隔200ms再进行下一次检测
//    }
//    // 10次检测均未成功，设置Y02
//    return 0;
//}


///***********************************************************************************************
// * 名    称: System_UART_Receiver()
// * 功    能: 
// * 入口参数: 无
// * 出口参数: 无
//***********************************************************************************************/
//void delayCount(int ms)
//{
//	int count=ms*10000;
//	for(int i=0;i<count;i++)
//	{
//	}
//}


/***********************************************************************************************
 * 名    称: System_UART_Receiver()
 * 功    能: 
 * 入口参数: 无
 * 出口参数: 无
***********************************************************************************************/
void System_UART_Receiver(void)
{
	static 	 uint8_t CheckSum;
	static 	 uint16_t  RxIndx;
	static 	 uint16_t  PacketLength;
	uint8_t i=0;
	uint8_t Clear = Clear;

	uint8_t  RecTemp;
		
	if(__HAL_UART_GET_FLAG(&System_UART,UART_FLAG_RXNE))
	{
		__HAL_UART_CLEAR_FLAG(&System_UART,UART_FLAG_RXNE);
		RecTemp = (uint8_t)(System_UART.Instance->DR & (uint8_t)0x00FF);		
		System_Uart_RxBuffer[RxIndx++] = RecTemp;
	}
	else if(__HAL_UART_GET_FLAG(&System_UART,UART_FLAG_IDLE))
	{
		Clear = System_UART.Instance->SR;
		Clear = System_UART.Instance->DR;
		PacketLength = RxIndx;
		switch (System_Uart_RxBuffer[0])
		{
			case 0xAA:
				for(i=0;i<PacketLength-1;i++)
				{
					CheckSum += System_Uart_RxBuffer[i];
				}
				if(CheckSum == System_Uart_RxBuffer[PacketLength-1])
					System_Uart_CmdState = TRUE;
					CheckSum = 0;
					RxIndx = 0;
				break;
				
			case 0xAC://应答
				if(PacketLength==Check_Code_Size)//判断接受到的字节长度是否等于应答字节长度
				{
					for(i=0;i<PacketLength;i++)
					{
						if(System_Uart_RxBuffer[i]!=Check_Code[i]){
						Recive_Flag =FALSE;
						}
					}	
				Recive_Flag =TRUE;//应答接收标志位				
				}
				else
				{
					Recive_Flag =FALSE;
				}
				RxIndx = 0;
				break;	
				
			case 0x4B://读码方式1+放行+报警+解除报警
				//读码方式1
				switch(System_Uart_RxBuffer[3])
				{
				case 0x47://读码方式1
					if(PacketLength==ReadCode1_Code_Size)//判断接受到的字节长度是否等于应答字节长度
							{
							for( i=0;i<PacketLength;i++)
								{
									if(System_Uart_RxBuffer[i]==Readcode1_Code[i])
									{
									
										Readcode_Flag =TRUE;//条码判断

									}	
									else
									{
										
										Readcode_Flag =FALSE;	//报警
									
									}
								}

							}
				break;
				case 0x54://放行
					if(PacketLength==Release_Code_Size)//判断接受到的字节长度是否等于应答字节长度
							{
							for( i=0;i<PacketLength;i++)
								{
									if(System_Uart_RxBuffer[i]==Release_Code[i])
									{

										Release_Flag =TRUE;//放行判断

									}	
									else
									{
										Release_Flag =FALSE;	//报警
									
									}
								}

							}	
				break;
				case 0x45://报警+解除报警
					Alarm_Flag=TRUE;
					switch(System_Uart_RxBuffer[8])
					{
						case 0x13://报警
							if(PacketLength==SetAlarm_Code_Size)//判断接受到的字节长度是否等于应答字节长度
									{
									for( i=0;i<PacketLength;i++)
										{
											if(System_Uart_RxBuffer[i]==SetAlarm_Code[i])
											{
												
												SetAlarm_Flag =TRUE;//报警判断

											}	
											else
											{
												SetAlarm_Flag =FALSE;	//报警
											
											}
										}

									}
						break;
						case 0x54://解除报警
						if(PacketLength==ClearAlarm_Code_Size)//判断接受到的字节长度是否等于应答字节长度
									{
									for( i=0;i<PacketLength;i++)
										{
											if(System_Uart_RxBuffer[i]==ClearAlarm_Code[i])
											{
												 
												ClearAlarm_Flag =TRUE;//解除报警判断

											}	
											else
											{
												ClearAlarm_Flag =FALSE;	//报警
											
											}
										}

									}
						break;
					}					
				break;				
				}
				RxIndx = 0;
				break;		
		}
	}	
}
/***********************************************************************************************
 * 名    称: Alarm()
 * 功    能: 
 * 入口参数: 无
 * 出口参数: 无
***********************************************************************************************/
void Alarm(void)
{
	if(SetAlarm_Flag)//设置报警
	{					
		SendFrame((uint8_t *)Check_Code, sizeof(Check_Code));//读码设备应答
		Reset_Y05;//绿灯
		HAL_Delay(100);//
		Set_Y03;//红灯
		Set_Y06;//蜂鸣器	
		SetAlarm_Flag=FALSE;
	}
	if(ClearAlarm_Flag)//解除报警
	{						
		SendFrame((uint8_t *)Check_Code, sizeof(Check_Code));//读码设备应答
		Reset_Y03;//红灯
		Reset_Y06;//蜂鸣器
		HAL_Delay(100);//
		Set_Y05;//绿灯
		ClearAlarm_Flag=FALSE;
		Reset_Y00;//退出对接
		HAL_Delay(1000);//延时2S
		Set_Y00;//重新对接
		Step=Wait;
	}
}
/***********************************************************************************************
 * 名    称: System_UART_COMDDisposal()
 * 功    能: 
 * 入口参数: 无
 * 出口参数: 无
***********************************************************************************************/
void System_UART_COMDDisposal(void)
{		
	char      *StrBuff     = (char *)TempBuffer;

//	static float Temp;
//	static uint8_t TxData[4];

	switch(System_COMMAND_Code)
	{		
		case COMMAND_Info_Query	:	
					sprintf(StrBuff,ModuleDescriptor,__DATE__,__TIME__);				 
					Send_DataFrame(System_UART.Instance,(uint8_t *)StrBuff,strlen(StrBuff));	 //发送请求模块版本
		break;					 
		case CmdSetOutput:					//设置输出
					switch(System_Uart_RxBuffer[5])
					{
						case 1:						//
						if(System_Uart_RxBuffer[6])
							Set_Y00;
						else
							Reset_Y00;
						 Return_OperateState(System_UART.Instance,RESPONSE_OperationSuccess);
						break;
						case 2:						//
						if(System_Uart_RxBuffer[6])
							Set_Y01;
						else
							Reset_Y01;
						 Return_OperateState(System_UART.Instance,RESPONSE_OperationSuccess);
						break;
						case 3:						
						if(System_Uart_RxBuffer[6])
							Set_Y02;
						else
							Reset_Y02;
						 Return_OperateState(System_UART.Instance,RESPONSE_OperationSuccess);
						break;
							case 4:						//
						if(System_Uart_RxBuffer[6])
							Set_Y03;
						else
							Reset_Y03;
						 Return_OperateState(System_UART.Instance,RESPONSE_OperationSuccess);
						break;
						case 5:						//
						if(System_Uart_RxBuffer[6])
							Set_Y04;
						else
							Reset_Y04;
						 Return_OperateState(System_UART.Instance,RESPONSE_OperationSuccess);
						break;
						case 6:						
						if(System_Uart_RxBuffer[6])
							Set_Y05;
						else
							Reset_Y05;
							Return_OperateState(System_UART.Instance,RESPONSE_OperationSuccess);
						break;
						case 7:						//
						if(System_Uart_RxBuffer[6])
							Set_Y06;
						else
							Reset_Y06;
							Return_OperateState(System_UART.Instance,RESPONSE_OperationSuccess);
						break;				
						case 8:						//
						if(System_Uart_RxBuffer[6])
							Set_Y07;
						else
							Reset_Y07;
							Return_OperateState(System_UART.Instance,RESPONSE_OperationSuccess);
						break;	
						case 9:						
						if(System_Uart_RxBuffer[6])
							Set_Y10;
						else
							Reset_Y10;
							Return_OperateState(System_UART.Instance,RESPONSE_OperationSuccess);
						break;
						case 10:						//
						if(System_Uart_RxBuffer[6])
							Set_Y11;
						else
							Reset_Y11;
							Return_OperateState(System_UART.Instance,RESPONSE_OperationSuccess);
						break;
						case 11:						//
						if(System_Uart_RxBuffer[6])
							Set_Y12;
						else
							Reset_Y12;
							Return_OperateState(System_UART.Instance,RESPONSE_OperationSuccess);
						break;
						case 12:						
						if(System_Uart_RxBuffer[6])
							Set_Y13;
						else
							Reset_Y13;
							Return_OperateState(System_UART.Instance,RESPONSE_OperationSuccess);
						break;	
						case 13:						//
						if(System_Uart_RxBuffer[6])
							Set_Y14;
						else
							Reset_Y14;
							Return_OperateState(System_UART.Instance,RESPONSE_OperationSuccess);
						break;
						case 14:						//
						if(System_Uart_RxBuffer[6])
							Set_Y15;
						else
							Reset_Y15;
							Return_OperateState(System_UART.Instance,RESPONSE_OperationSuccess);
						break;		
						case 15:						//
						if(System_Uart_RxBuffer[6])
							Set_Y16;
						else
							Reset_Y16;
							Return_OperateState(System_UART.Instance,RESPONSE_OperationSuccess);
						break;	
						case 16:						//
						if(System_Uart_RxBuffer[6])
							Set_Y17;
						else
							Reset_Y17;
							Return_OperateState(System_UART.Instance,RESPONSE_OperationSuccess);
						break;
						default:
						break;
					}
		break;
					
		 default :
					 Return_OperateState(System_UART.Instance,RESPONSE_VoidCommand);
		break;
	}
}
/***********************************************************************************************
 * 名    称: Send_String()
 * 功    能: 返回字符串
 * 入口参数: uint8_t* SourceBuffer
 *					 uint8_t DataLength
 *					 USART_TypeDef* USARTx
 * 出口参数: 无
***********************************************************************************************/
void Send_String(USART_TypeDef* USARTx, const char* str) {
    while (*str) {
        SerialPutChar(USARTx, (uint8_t)*str);
        str++;
    }

}
/***********************************************************************************************
 * 名    称: SendFrame()
 * 功    能: 发送一帧指令数据
 * 入口参数: uint8_t* frame
 *					 uint16_t length
 * 出口参数: 无
***********************************************************************************************/

void SendFrame(uint8_t *frame, uint16_t length) {
    HAL_UART_Transmit(&huart3, frame, length, HAL_MAX_DELAY);
}

/***********************************************************************************************
 * 名    称: Send_DataFrame()
 * 功    能: 返回数据信息
 * 入口参数: uint8_t* SourceBuffer
 *					 uint8_t DataLength
 *					 USART_TypeDef* USARTx
 * 出口参数: 无
***********************************************************************************************/
void Send_DataFrame(USART_TypeDef* USARTx,uint8_t* SourceBuffer,uint8_t DataLength)
{		 
		 uint8_t	TempLength,CheckSum=0;

		 uint16_t  i,TempDataLength;
		 
		 SerialPutChar(USARTx,0xAB);				 //HEAD
		 TempDataLength = DataLength+5;
		 TempLength = (TempDataLength>>8)&0xFF; 
		 CheckSum += TempLength;
		 SerialPutChar(USARTx,TempLength);							//高位
		 
		 TempLength = TempDataLength&0xFF; 
		 CheckSum += TempLength;
		 SerialPutChar(USARTx,TempLength);					 //低位
		 
		 CheckSum += RESPONSE_OperationSuccess;
		 SerialPutChar(USARTx,RESPONSE_OperationSuccess);
		 
		 for(i=0;i<DataLength;i++)
		 {		 
			 SerialPutChar(USARTx,*SourceBuffer);
			 CheckSum += *SourceBuffer;
			 SourceBuffer++;
		 }
		 SerialPutChar(USARTx,CheckSum);
}

/***********************************************************************************************
 * 名    称: Return_OperateState()
 * 功    能: 返回操作状态
 * 入口参数: uint8_t RetComd
 *					 USART_TypeDef* USARTx	
 * 出口参数: 无
***********************************************************************************************/
void Return_OperateState(USART_TypeDef* USARTx,uint8_t RetComd)
{		 
     uint8_t	CheckSum=0;

		SerialPutChar(USARTx,0xAB); 					//HEAD
		SerialPutChar(USARTx,0x00); 					 //长度为两个字节
		SerialPutChar(USARTx,0x05); 						
		SerialPutChar(USARTx,RetComd);
		CheckSum = RetComd+0x05;	
		SerialPutChar(USARTx,CheckSum);


}

static HAL_StatusTypeDef USART_WaitOnFlagUntilTimeout(USART_TypeDef* USARTx, uint32_t Flag, FlagStatus Status,  uint32_t Timeout)
{
	uint32_t Tickstart;
	
	Tickstart = HAL_GetTick();
	
  /* Wait until flag is set */
  while(((READ_BIT(USARTx->SR, Flag) == (Flag)) ? SET : RESET) == Status) 
  {		
    /* Check for the Timeout */
    if(Timeout != HAL_MAX_DELAY)
    {
      if((Timeout == 0U)||((HAL_GetTick() - Tickstart ) > Timeout))
      {
        /* Disable TXE, RXNE, PE and ERR (Frame error, noise error, overrun error) interrupts for the interrupt process */
        CLEAR_BIT(USARTx->CR1, (USART_CR1_RXNEIE | USART_CR1_PEIE | USART_CR1_TXEIE));
        CLEAR_BIT(USARTx->CR3,  USART_CR3_EIE);
				
        return HAL_TIMEOUT;
      }
    }
  }  
  return HAL_OK;
}

/***********************************************************************************************
 * 名    称: SerialPutChar()
 * 功    能: 输出数据到串口
 * 入口参数: 输出数据
 * 出口参数: 无
***********************************************************************************************/
void SerialPutChar(USART_TypeDef* USARTx,uint8_t c)
{		
	   USART_WaitOnFlagUntilTimeout(USARTx, UART_FLAG_TXE, RESET, 200);   //等待超时200秒

		 USARTx->DR = (uint8_t)(c & 0xFFU);   //发送

}

int fputc(int ch, FILE *f)
{
	
	  USART_WaitOnFlagUntilTimeout(System_UART.Instance, UART_FLAG_TXE, RESET, 200);   //等待超时200秒
	
		System_UART.Instance->DR = (uint8_t)(ch & 0xFFU);   //发送	
    return ch;
}

/***********************************************************************************************
 * 名    称: Compare_With_Check_Code()
 * 功    能: 比较串口返回的数据与校验码
 * 入口参数: 串口接收数据
 * 出口参数: 比较结果
***********************************************************************************************/


/********************************************************************/

