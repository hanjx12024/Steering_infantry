#include "zero_check.h"
#include "chassis.h"

ZeroCheck_Typedef ZeroCheck_Yaw_Steering[4];

float ZeroCheck(ZeroCheck_Typedef *Zero,float value,short Zerocheck_mode)
{
	Zero->ActualValue=value;
	Zero->PreError=Zero->ActualValue-Zero->LastValue;
	Zero->LastValue=Zero->ActualValue;
	
	if(Zero->PreError>0.7f*Zero->CountCycle)
	{
		Zero->PreError=Zero->PreError-Zero->CountCycle;
		Zero->Circle++;
	}
	if(Zero->PreError<-0.7f*Zero->CountCycle)
	{
		Zero->PreError=Zero->PreError+Zero->CountCycle;
		Zero->Circle--;
	}
	return Zero->ActualValue - Zero->Circle*Zero->CountCycle;
}

void ZeroCheck_cal(void)
{
	for (int i=0;i<4;i++)
	{
		float decode_angle = ZeroCheck(&(ZeroCheck_Yaw_Steering[i]),CAN1_Motors[i+5].angle,Position);
		chassis.info.steering_decode_trans_angle[i] = (decode_angle - chassis.info.steeringwheel_offset[i])/8192.0f*360.0f;
	}	

}

void ZeroCheck_Init(void)
{
	short i=0;
	for (i=0;i<4;i++)
	{
		ZeroCheck_Yaw_Steering[i].CountCycle = 8192;
		ZeroCheck_Yaw_Steering[i].LastValue = CAN1_Motors[i+5].angle;
	}	
}
