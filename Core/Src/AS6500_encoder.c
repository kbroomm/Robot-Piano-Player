
/* 
    File for AS6500 encoder to determine motor angle and magnetic status
    Date: January 16th 2026
    Authors: Angeline and Ki :P
*/

#include "as5600.h"
#include "main.h"

static volatile uint8_t  dma_buf[2] __attribute__((aligned(4)))   = {0, 0};
static volatile uint16_t dma_old_angle   = 0xFFFF;
static volatile bool     dma_startup     = true;

volatile bool old_position_ready = false;

 volatile int16_t old_debug_delta       = 0;
 volatile uint16_t old_debug_old_angle  = 0;
 volatile uint16_t old_debug_curr_angle = 0;
 volatile int32_t old_debug_total_angle = 0;


// Starts up repeated DMA polls
void AS5600_DMA_Start(void){

    dma_startup = true;
    dma_old_angle   = 0xFFFF;

    HAL_I2C_Mem_Read_DMA(&hi2c1,
                          AS5600_SLAVE_ADDRESS,
                          AS5600_REGISTER_ANGLE_HIGH,
                          1,
                          (uint8_t *)dma_buf,
                          2);
}

void HAL_I2C_MemRxCpltCallback(I2C_HandleTypeDef *hi2c){
    if(hi2c->Instance != I2C1) return;
    uint16_t current_angle = ((uint16_t)(dma_buf[0]) << 8) | dma_buf[1];
    current_angle &= 0x0FFF;

    if(dma_startup){
        dma_old_angle = current_angle;
        dma_startup   = false;
    } 
	else {

        int16_t delta = (int16_t)(current_angle - dma_old_angle);
        if      (delta >  2048) delta -= 4096;
        else if (delta < -2048) delta += 4096;
        dma_old_angle = current_angle;

    	Sensor.total_angle += delta;

        Sensor.Raw_Data  = current_angle;
        Sensor.rotations = (int32_t)(Sensor.total_angle / 4096);
        old_position_ready   = true;
	
        old_debug_delta      = delta;
        old_debug_old_angle  = dma_old_angle;
        old_debug_curr_angle = current_angle;
        old_debug_total_angle = Sensor.total_angle;  
    }   
}

void AS5600_TriggerRead(void){
    if(HAL_I2C_GetState(&hi2c1) == HAL_I2C_STATE_READY){
        HAL_I2C_Mem_Read_DMA(&hi2c1, AS5600_SLAVE_ADDRESS,
                              AS5600_REGISTER_ANGLE_HIGH, 1,
                              (uint8_t *)dma_buf, 2);
    }
}

void AS5600_Init(){
	uint8_t Data;
	Data = AS5600_POWER_MODE_DEFAULT;
	Data = Data|(AS5600_HYSTERESIS_DEFAULT<<2);
	Data = Data|(AS5600_OUTPUT_STAGE_DEFAULT<<4);
	Data = Data|(AS5600_FAST_FILTER_10LSB<<6);
	HAL_I2C_Mem_Write(&hi2c1 , AS5600_SLAVE_ADDRESS , AS5600_REGISTER_CONF_HIGH, 1, &Data, 1, 100);
	Data = 0;
	Data = Data|(AS5600_FAST_FILTER_10LSB);
	Data = Data|(AS5600_SLOW_FILTER_16X<<2);
	Data = Data|(AS5600_WATCHDOG_DEFAULT<<4);
	HAL_I2C_Mem_Write(&hi2c1 , AS5600_SLAVE_ADDRESS , AS5600_REGISTER_CONF_LOW, 1, &Data, 1, 100);
}

void Get_Magnet_Status(AS5600_TypeDef *Sensor){
	uint8_t Data[1];
	HAL_I2C_Mem_Read(&hi2c1 , AS5600_SLAVE_ADDRESS , AS5600_REGISTER_STATUS, 1, &Data[0], 1, 100);
	Sensor->Status_Magnet = (Data[0]>>5)&(1);
}

void Get_AGC(AS5600_TypeDef *Sensor){
	uint8_t Data[1];
	HAL_I2C_Mem_Read(&hi2c1, AS5600_SLAVE_ADDRESS , AS5600_REGISTER_AGC, 1, &Data[0], 1, 100);
	Sensor->Value_AGC = Data[0];
}

void Get_Angle(AS5600_TypeDef *Sensor){
	uint8_t Data[2];
	HAL_I2C_Mem_Read(&hi2c1, AS5600_SLAVE_ADDRESS , AS5600_REGISTER_ANGLE_HIGH, 1, &Data[0], 1, 100);
	HAL_I2C_Mem_Read(&hi2c1, AS5600_SLAVE_ADDRESS , AS5600_REGISTER_ANGLE_LOW, 1, &Data[1], 1, 100);
	Sensor->Raw_Data = (int16_t)(Data[0]<<8)|(Data[1]);
	Sensor->sensor_Angle = (int)(Sensor->Raw_Data*360/4096);
}

void AS5600_Set_Angle(AS5600_Config_TypeDef *Config){
	uint8_t Data;
	Data = Config->Burn_Angle;
	HAL_I2C_Mem_Write(&hi2c1, AS5600_SLAVE_ADDRESS , AS5600_REGISTER_ZMCO, 1, &Data, 1, 100);
	Data = Config->ZPOS;
	HAL_I2C_Mem_Write(&hi2c1, AS5600_SLAVE_ADDRESS , AS5600_REGISTER_ZPOS_HIGH, 1, &Data, 2, 100);
	Data = Config->MPOS;
	HAL_I2C_Mem_Write(&hi2c1, AS5600_SLAVE_ADDRESS , AS5600_REGISTER_MPOS_HIGH, 1, &Data, 2, 100);
	Data = Config->Maximum_angle;
	HAL_I2C_Mem_Write(&hi2c1, AS5600_SLAVE_ADDRESS , AS5600_REGISTER_MANG_HIGH, 1, &Data, 2, 100);
}

void Print_Sensor_Data(AS5600_TypeDef *Sensor){
	char buffer[64];
	sprintf(buffer, "Angle: %u\r\n",Sensor->sensor_Angle);
	HAL_UART_Transmit(&huart2, (uint8_t *)buffer, strlen(buffer), 500);
	sprintf(buffer, "AGC: %u\r\n",Sensor->Value_AGC);
	HAL_UART_Transmit(&huart2, (uint8_t *)buffer, strlen(buffer), 500);
	sprintf(buffer, "Status: %u\r\n",Sensor->Status_Magnet);
	HAL_UART_Transmit(&huart2, (uint8_t *)buffer, strlen(buffer), 500);
}

void Get_position(AS5600_TypeDef *Sensor){
	Get_Angle(Sensor);
		Sensor->position = (double)((Sensor->sensor_Angle)*LEAD/360)
					 + (double)((Sensor->rotations)*LEAD);
}

void print_position(double position){

	char buffer[64];
	sprintf(buffer, "Position: %f\r\n",position);
	HAL_UART_Transmit(&huart2, (uint8_t *)buffer, strlen(buffer), 500);
	return;
}

void position_test (AS5600_TypeDef *Sensor){

	static double old_position = 0;

	double current_position = Sensor -> position;

	if (current_position != old_position)
	{
		print_position(current_position);
		old_position = current_position;
	}
	return;
}

void init_starting_position (double * starting_position, AS5600_TypeDef * Sensor){

	Get_position(Sensor);
	*starting_position = Sensor -> position;

	return;
}
