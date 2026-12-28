#include "api.h"
#include "main.h"
#include "robot.h"
#include "pros/motors.h"

// 2496v
#define LF_PORT 12 //updated 
#define LB_PORT 14 //updated
#define RF_PORT 16 //udpate 
#define RB_PORT 21 //updated updated again
// all ABOVE MOTORS NEED TO BE CHANGED FOR 2496S CHASSIS ----these things arent reversed make sure they actually run----
#define IMU_PORT 11 //updated
#define claw_PORT 19 //updated
#define INTAKE_PORT 13
#define lift_PORT1 18 //updated
#define lift_PORT2 17 //updated 
#define Distance_PORTL 2 // change to the smart port used by the left sensor
#define Distance_PORTR 3
#define Distance_PORTF 4 // change to the smart port used by the front sensor
#define Distance_PORTB 5 // change to the smart port used by the back sensor

//other sub

// rotation sensors
pros::Distance distanceSensorL(Distance_PORTL);
pros::Distance distanceSensorR(Distance_PORTR);
pros::Distance distanceSensorF(Distance_PORTF);
pros::Distance distanceSensorB(Distance_PORTB);

//okay man
// chassis motors
pros::Motor LF(LF_PORT, pros::E_MOTOR_GEARSET_06, false);
pros::Motor LB(LB_PORT, pros::E_MOTOR_GEARSET_06, true);
pros::Motor RF(RF_PORT, pros::E_MOTOR_GEARSET_06, true);
pros::Motor RB(RB_PORT, pros::E_MOTOR_GEARSET_06, false);

// claw motors
pros::Motor_Group lift({lift_PORT1, lift_PORT2});
pros::Motor_Group& Lift = lift;
pros::Motor claw(claw_PORT, pros::E_MOTOR_GEARSET_06, false);
pros::Motor intake(INTAKE_PORT, pros::E_MOTOR_GEARSET_06, false);

void configure_lift_brake_mode() {
    pros::c::motor_set_brake_mode(lift_PORT1, pros::E_MOTOR_BRAKE_HOLD);
    pros::c::motor_set_brake_mode(lift_PORT2, pros::E_MOTOR_BRAKE_HOLD);
}

double lift_motor1_temperature() {
    return pros::c::motor_get_temperature(lift_PORT1);
}

double lift_motor2_temperature() {
    return pros::c::motor_get_temperature(lift_PORT2);
}

// pneumatics
pros::ADIDigitalOut clawTilt('H');
pros::ADIDigitalOut Iain_kim('B');

// sensors
pros::Imu imu(IMU_PORT);
pros::Controller con(pros::E_CONTROLLER_MASTER);
