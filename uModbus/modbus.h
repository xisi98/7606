#ifndef __MODBUS_H_
#define __MODBUS_H_
#include "main.h"
#pragma pack(1)
int getModbusDataLen(int num) ;
void modbus_getDeviceDatas(void);
void modbus_setDeviceDatas(void);

typedef struct{
	u8 Dout[10];

	u32 back;
}MODBUS_READ_COILS;

typedef struct{
	u8 din[10];
	u32 back;
}MODBUS_READ_DISCRETE_INPUT;

typedef struct{
	int16 adc_mV_Data16[8];
	u32 adcData24[8];
	int32 adc_uV_Data24[8];
	int32 adc_calibData[8];
	int16 adc_uA_Data16[8];

	u32 back;
}MODBUS_INPUT_REG;

typedef struct{
	u16 dacWaveMode1;
	u16 dacVolt1;
	u16 dacFreq1;
	u16 dacDuty1;
	u16 dacBias1;
	u16 dacGain1;

	u16 dacWaveMode2;
	u16 dacVolt2;
	u16 dacFreq2;
	u16 dacDuty2;
	u16 dacBias2;
	u16 dacGain2;

	u16 dacWaveMode3;
	u16 dacVolt3;
	u16 dacFreq3;
	u16 dacDuty3;
	u16 dacBias3;
	u16 dacGain3;

	u16 dacWaveMode4;
	u16 dacVolt4;
	u16 dacFreq4;
	u16 dacDuty4;
	u16 dacBias4;
	u16 dacGain4;
	
	u16 pwmFreq1;
	u16 pwmDuty1;
	u16 pwmPulseNum1;
	u16 pwmAccUnit1;
	
	u16 pwmFreq2;
	u16 pwmDuty2;
	u16 pwmPulseNum2;
	u16 pwmAccUnit2;
	
	u16 pwmFreq3;
	u16 pwmDuty3;
	u16 pwmPulseNum3;
	u16 pwmAccUnit3;
	
	u16 pwmFreq4;
	u16 pwmDuty4;
	u16 pwmPulseNum4;
	u16 pwmAccUnit4;

	int32 correctFactor[8];
	int32 calibZero[8];
	
	u32 back;
}MODBUS_HOLD_REG;
	

#define MODBUS_READ_COILS_LEN		(sizeof(MODBUS_READ_COILS)*8)

#define MODBUS_READ_DISCRETE_INPUT_LEN		(sizeof(MODBUS_READ_DISCRETE_INPUT)*8)

#define MODBUS_INPUT_REG_LEN		sizeof(MODBUS_INPUT_REG)

#define MODBUS_HOLD_REG_LEN		sizeof(MODBUS_HOLD_REG)


#define MODBUS_TX_BUF_LEN	256
typedef struct{

u8 MODBUS_TX_BUF[MODBUS_TX_BUF_LEN];	//串口发送数据缓冲区

MODBUS_READ_COILS _CoilsOutPut;
MODBUS_READ_DISCRETE_INPUT _discreteInput;
MODBUS_HOLD_REG _holdReg;
MODBUS_INPUT_REG _inputReg;

}MODBUS;

extern MODBUS _modbus;

enum _ModBusCmdId
{
		cmd_ReadCoils01 = 1,
		cmd_ReadDiscreteInputs02 = 2,
		cmd_ReadHoldingRegisters03 = 3,
		cmd_ReadInputRegisters04 = 4,
		cmd_WriteSingleCoil05 = 5,
		cmd_WriteSingleRegister06 = 6,
		cmd_WriteMultipleCoils15 = 15,
		cmd_WriteMultipleRegisters16 = 16,
};

enum _ModBusRegister
{
//ReadCoils01 
		reg_doutCh1 = 0,
		reg_doutCh2,
		reg_doutCh3,
		reg_doutCh4,
		reg_pwmEnable1,
		reg_pwmEnable2,
		reg_pwmEnable3,
		reg_pwmEnable4,

    reg_adcChEnable1,
    reg_adcChEnable2,
    reg_adcChEnable3,
    reg_adcChEnable4,
    reg_adcChEnable5,
    reg_adcChEnable6,
    reg_adcChEnable7,
    reg_adcChEnable8,
	
		reg_adcRange,

	
//DiscreteInputs02
		reg_dinCh1 = 0,
		reg_dinCh2,
		reg_dinCh3,
		reg_dinCh4,
		reg_dinCh5,
		reg_dinCh6,
		reg_dinCh7,
		reg_dinCh8,
	
	//InputRegisters04
		reg_getVolt_mV_Ch1 = 0,
		reg_getVolt_mV_Ch2,
		reg_getVolt_mV_Ch3,
		reg_getVolt_mV_Ch4,
		reg_getVolt_mV_Ch5,
		reg_getVolt_mV_Ch6,
		reg_getVolt_mV_Ch7,
		reg_getVolt_mV_Ch8,
		
		reg_getAdc24Ch1_L,//8
		reg_getAdc24Ch1_H,
		reg_getAdc24Ch2_L,
		reg_getAdc24Ch2_H,
		reg_getAdc24Ch3_L,
		reg_getAdc24Ch3_H,
		reg_getAdc24Ch4_L,
		reg_getAdc24Ch4_H,
		reg_getAdc24Ch5_L,
		reg_getAdc24Ch5_H,
		reg_getAdc24Ch6_L,
		reg_getAdc24Ch6_H,
		reg_getAdc24Ch7_L,
		reg_getAdc24Ch7_H,
		reg_getAdc24Ch8_L,
		reg_getAdc24Ch8_H,
				
		reg_getAdc24_uV_Ch1_L,//24
		reg_getAdc24_uV_Ch1_H,
		reg_getAdc24_uV_Ch2_L,
		reg_getAdc24_uV_Ch2_H,
		reg_getAdc24_uV_Ch3_L,
		reg_getAdc24_uV_Ch3_H,
		reg_getAdc24_uV_Ch4_L,
		reg_getAdc24_uV_Ch4_H,
		reg_getAdc24_uV_Ch5_L,
		reg_getAdc24_uV_Ch5_H,
		reg_getAdc24_uV_Ch6_L,
		reg_getAdc24_uV_Ch6_H,
		reg_getAdc24_uV_Ch7_L,
		reg_getAdc24_uV_Ch7_H,
		reg_getAdc24_uV_Ch8_L,
		reg_getAdc24_uV_Ch8_H,			
	
		reg_getCalibData_Ch1_L,//40
		reg_getCalibData_Ch1_H,
		reg_getCalibData_Ch2_L,
		reg_getCalibData_Ch2_H,
		reg_getCalibData_Ch3_L,
		reg_getCalibData_Ch3_H,
		reg_getCalibData_Ch4_L,
		reg_getCalibData_Ch4_H,
		reg_getCalibData_Ch5_L,
		reg_getCalibData_Ch5_H,
		reg_getCalibData_Ch6_L,
		reg_getCalibData_Ch6_H,
		reg_getCalibData_Ch7_L,
		reg_getCalibData_Ch7_H,
		reg_getCalibData_Ch8_L,
		reg_getCalibData_Ch8_H,
		
		reg_getVolt_uA_Ch1,//56
		reg_getVolt_uA_Ch2,
		reg_getVolt_uA_Ch3,
		reg_getVolt_uA_Ch4,
		reg_getVolt_uA_Ch5,
		reg_getVolt_uA_Ch6,
		reg_getVolt_uA_Ch7,
		reg_getVolt_uA_Ch8,

	
		
	//HoldingRegisters03					
		reg_dacWaveMode1 = 0,
		reg_dacVolt1,
		reg_dacFreq1,
		reg_dacDuty1,
		reg_dacBias1,
		reg_dacGain1,

		
		reg_dacWaveMode2,//6
		reg_dacVolt2,
		reg_dacFreq2,
		reg_dacDuty2,
		reg_dacBias2,
		reg_dacGain2,

		reg_dacWaveMode3,//12
		reg_dacVolt3,
		reg_dacFreq3,
		reg_dacDuty3,
		reg_dacBias3,
		reg_dacGain3,

		reg_dacWaveMode4,//18
		reg_dacVolt4,
		reg_dacFreq4,
		reg_dacDuty4,
		reg_dacBias4,
		reg_dacGain4,
		
		reg_pwmFreq1,//24
		reg_pwmDuty1,
		reg_pwmPulseNum1,
		reg_pwmAccUnit1,
		
		reg_pwmFreq2,//28
		reg_pwmDuty2,
		reg_pwmPulseNum2,
		reg_pwmAccUnit2,
		
		reg_pwmFreq3,//32
		reg_pwmDuty3,
		reg_pwmPulseNum3,
		reg_pwmAccUnit3,
		
		reg_pwmFreq4,//36
		reg_pwmDuty4,
		reg_pwmPulseNum4,
		reg_pwmAccUnit4,
	
	 reg_setCorrectFactor_Ch1_L,
	 reg_setCorrectFactor_Ch1_H,
	 reg_setCorrectFactor_Ch2_L,
	 reg_setCorrectFactor_Ch2_H,
	 reg_setCorrectFactor_Ch3_L,
	 reg_setCorrectFactor_Ch3_H,
	 reg_setCorrectFactor_Ch4_L,
	 reg_setCorrectFactor_Ch4_H,
	 reg_setCorrectFactor_Ch5_L,
	 reg_setCorrectFactor_Ch5_H,
	 reg_setCorrectFactor_Ch6_L,
	 reg_setCorrectFactor_Ch6_H,
	 reg_setCorrectFactor_Ch7_L,
	 reg_setCorrectFactor_Ch7_H,
	 reg_setCorrectFactor_Ch8_L,
	 reg_setCorrectFactor_Ch8_H,

	 reg_setCalibZero_Ch1_L,
	 reg_setCalibZero_Ch1_H,
	 reg_setCalibZero_Ch2_L,
	 reg_setCalibZero_Ch2_H,
	 reg_setCalibZero_Ch3_L,
	 reg_setCalibZero_Ch3_H,
	 reg_setCalibZero_Ch4_L,
	 reg_setCalibZero_Ch4_H,
	 reg_setCalibZero_Ch5_L,
	 reg_setCalibZero_Ch5_H,
	 reg_setCalibZero_Ch6_L,
	 reg_setCalibZero_Ch6_H,
	 reg_setCalibZero_Ch7_L,
	 reg_setCalibZero_Ch7_H,
	 reg_setCalibZero_Ch8_L,
	 reg_setCalibZero_Ch8_H,
};

#endif



