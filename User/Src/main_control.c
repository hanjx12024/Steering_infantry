#include "main_control.h"
#include "board_transmit.h"
#include "comm.h"


chassis_info_t chassis_info;
gimbal_info_t receiver_from_chassis;
shoot_info_t receiver_from_gimbal;
control_mode_t key_mouse_control_mode;
kbd_spd_t kbd_state;

float v_keymouse[4],v_x,v_y,v_w;
int v_w_direction;
float ratio_ac=1.0f;
float ratio_sl=1.0f;
float ang1;


thread_status_t thread_status;
// internal, information of mode
main_control_mode_t main_control_mode;

// internal, controller of motor
motor_controller_t motor_controller;


// ****************************************** Begin of Init ******************************************//
void main_control_init() {
	main_control_mode.control_mode = OFF_MODE;
	//main_control_mode.shoot_mode = OFF;
	main_control_mode.chassis_control_mode = CHASSIS_OFF;
	main_control_mode.fric_on = 0;
	main_control_mode.direction_mode = FOWARD_MODE;
	
	key_mouse_control_mode.c_key_cd = 0;
	key_mouse_control_mode.Top_enable = 0;
	key_mouse_control_mode.z_key_cd = 0;
	key_mouse_control_mode.Top_enable_fast = 0;
	key_mouse_control_mode.x_key_pressed = 1;
	v_w_direction=-1;
	ang1=0;
	//main_control_mode.heat_spare = 1;
	//main_control_mode.gimbal_mode = KEEP_STILL;
	
	thread_status.mainctrl = THREAD_OK;
    while(!(thread_status.uartcom  && //waiting till all task threads are initialized
            thread_status.cancom   &&    
            thread_status.ui       &&
            thread_status.chassis  &&
            //thread_status.gimbal   &&
            //thread_status.shoot    &&
            thread_status.mainctrl )){
        delay(50);
    }
	// init totalAngle of motors (the initial motor angle as 0 degree)
	CanMotor_ResetTotalAngle(&CAN2_Motors[YAW_ID]);
}

// ****************************************** End of Init ******************************************//

// ****************************************** Begin of Subtask of Shoot Limitation Update ******************************************//
/**
* @breif   update heat_spare according to cur_local_heat
* @param   none
* @return  none
* @note		 
*/

/*
void muzzle_heat_judgement(){
	shoot_info_t shoot_info;
	shoot_info_get(&shoot_info);
	
	if(shoot_info.cur_local_heat > reference_power_heat.shooter_id1_17mm_cooling_heat - 3 * HEAT_PER_SHOOT){
		main_control_mode.heat_spare = 0;
	}
	else if(shoot_info.cur_local_heat < 100){
		main_control_mode.heat_spare = 1;
	}
}
*/


// ****************************************** End of Subtask of Shoot Limitation Update ******************************************//

	
// ****************************************** Begin of Mode Switch ******************************************//
void Chassis_OFF(){
	main_control_mode.start_time=time();
	main_control_mode.chassis_stop = 1;
}

void chassis_stop(){
	int chassis_stop_ddl = time() + 800;
	if(time() <= chassis_stop_ddl)
		v_w = 0;
	else
		return;
}



void control_mode_switch() {
	if(control.online) main_control_mode.control_mode = OFF_MODE;	
	else {
		switch(control.triSwitch[0]){
			case UP:
				main_control_mode.control_mode = CONTROLLER_MODE;
				break;
			
			case MID:			
			case DOWN:
				main_control_mode.control_mode = OFF_MODE;
				break;
		}		
	}
}
				



////the control of chassis start from here



///stop before here





// ****************************************** End of Mode Switch ******************************************//


// ****************************************** Begin of Target Send ******************************************//


void chassis_target_send() {

	// parameters for distinct top levels
	//static int top_speeds[10] = {80, 80, 80, 80, 80, 80, 80, 80, 80, 80};
	static float top_compensations[4] = {0.4f, 0.18f, 0.0f, 0.5f};
	static float top_vx_biases[4] = {0, 0, 0, 0};
	static float top_vy_biases[4]= {0, 0, 0, 0};
	
	// send target about vx and vy (which is relative to gimbal)
	switch(main_control_mode.control_mode) {
		case CONTROLLER_MODE:
		chassis_set_command(control.channel[1] *100,
												control.channel[0] *100,
									      0,
												FOLLOW_OFF);
		
		case MOUSE_KEY_MODE:
		case OFF_MODE:
		default:
		chassis_set_command(0,
												0,
									      0,
												FOLLOW_OFF);
			break;
	}
}
// ****************************************** End of Target Send ******************************************//

// ****************************************** Begin of Main Task ******************************************//
void main_control_task(void * args) {
	main_control_init();
	
	while(1) {
		control_mode_switch();
		

		chassis_target_send();

		delay(5);
	}
}

// ****************************************** End of Main Task ******************************************//
