/*
 * CANDriver.c
 *
 *  Created on: Sep 24, 2026
 *      Author: becca
 *
 *
 *
 */

#include "CANDriver.h"
#include "motorLoop.h"
#include "config.h"

//bring from main
extern CANDevice_t BLDC_CANDevice;
extern CANDevice_t jetson;
extern CANHandle_t CANHandle;
extern const char *fwName;
extern uint16_t revision;
extern uint32_t can_led_off_time;

//packet structure = Priority bit + (7 bit (Board + Device)) + Domain + DLC + (1 bit ACK + 7 bit command ID + 7 byte data)
//       									^ UUID                                      ^data
// more info found here: https://github.com/huskyroboticsteam/CAN26/wiki
void ProcessCAN(CANPacket_t* receivedPacket) {


	can_led_off_time = HAL_GetTick() + 20;
	HAL_GPIO_WritePin(GPIOB, CAN_LED_Pin, GPIO_PIN_RESET);
	bool failure = 1;

	//packet sending back
	CANPacket_t packetToSend;

	//check for ACK request
	uint8_t ackReq = receivedPacket->command & 0x80;

	//get data bytes
	const uint8_t* data = CANGetDataConst(receivedPacket);

	uint8_t commandID = (*data & 0x7F); //removing first bit ACK

	uint16_t  header = CANGetPacketHeader(receivedPacket);

	uint8_t UUID = (header & 0x0380)>>7; //get upper 3 bit UUID (potentially scuffed math)

	//Print("\r\n\r\nBeginning of BLDC_CAN\r\n\r\n");
        // Universal Packet
    if(ackReq){
		switch(commandID){ //check command ID
			case(CAN_COMMAND_ID__E_STOP):

					break;
			case(CAN_COMMAND_ID__ACKNOWLEDGE):

					break;
			case(CAN_COMMAND_ID__HEARTBEAT):
					break;
			case(CAN_COMMAND_ID__VERSION_GET):
	  		  	  	packetToSend = CANUniversalPacket_FirmwareVersion(BLDC_CANDevice, jetson, fwName, revision);
	  		  	  	failure = CANSend(CANHandle, &packetToSend);
					break;
			case(CAN_COMMAND_ID__BLDC_INPUT_MODE): //
				//TODO: open/closed loop?
				//CANMotorPAcket_BLDC_SetInputMode_Decoded_t inputModePacket = CANMotorPacket_BLDC_SetInputMode_Decode(receivedPacket);
				break;
			case(CAN_COMMAND_ID__BLDC_INPUT_POSITION)://
				// TODO: send failure
				break;
			case(CAN_COMMAND_ID__BLDC_INPUT_VELOCITY)://
				//TODO: set PID speed
				CANMotorPacket_BLDC_SetInputVelocity_Decoded_t velPacket = CANMotorPacket_BLDC_SetInputVelocity_Decode(receivedPacket);
				Motor_SetJointVelocityRpm((float)velPacket.velocity);
				break;
			case(CAN_COMMAND_ID__BLDC_DIRECT_WRITE):
				//TODO: what is this used for?
				break;
			case(CAN_COMMAND_ID__BLDC_DIRECT_READ):
				//TODO: same as above
				break;
			case(CAN_COMMAND_ID__BLDC_DIRECT_READ_RESULT):

				break;
			case(CAN_COMMAND_ID__BLDC_ENCODER_ESTIMATE_GET):
				//TODO: what does this do again
				break;
			case(CAN_COMMAND_ID__BLDC_ENCODER_ESTIMATE):
				//return speed

				break;
			case(CAN_COMMAND_ID__BLDC_AXIS_STATE):
				//enable/disable motor
				break;
			default:
				//Print("Default");
				//err = ERROR_INVALID_TTC;
				break;

		}
		if (ackReq) {
		  packetToSend = CANUniversalPacket_Acknowledge(BLDC_CANDevice, packetToSend.device, failure, receivedPacket->command);
		  CANSend(CANHandle, &packetToSend);
		}
    }

    //return err;
}





