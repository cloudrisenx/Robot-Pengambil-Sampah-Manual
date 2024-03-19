#include <PS2X_lib.h>

#include <PS2X_lib.h>
#include <Servo.h>
#include "PID.h"
#include "_BOT1.h"
#define DISABLE_TIMER

// !INI PIN!
//Stik
  #define PS2_CLK        52  
  #define PS2_CMD        50  
  #define PS2_SEL        53  
  #define PS2_DAT        51      
  #define pressures   false
  #define rumble      false
//
Servo Servo1;
Servo Servo2;
Servo Servo3;

//Servo depan 6
//tengah 8
//bawah 10

//switch
// #define switch_1 34
// #define switch_2 35

const int PWM_on = 29;
//Motor 1
const int PWM1_A = 4; 
const int PWM2_A = 13;
const int enc_A  = 0;//19
const int enc_A2 = 0;//23
//Motor 2
const int PWM1_B = 9;
const int PWM2_B = 11;
// const int enc_B  = 3; //ini tidak dipasang
// const int enc_B2 = 25;
//Motor 3
const int PWM1_C = 5;
const int PWM2_C = 7;
const int enc_C  = 0;//18
const int enc_C2 = 0; //27
//Motor 4
const int PWM1_D = 3;
const int PWM2_D = 2;
//const int enc_D  = 18; // ndak di setting
//const int enc_D2 = 27; // sama
//Motor Naik turun blm fix pin
const int PWM1_F = 31; 
const int PWM2_F = 12;
// const int PWM1_F = 27;
// const int PWM2_F = 26;

// const int IN1 = 36;
// const int IN2 = 40;
// const int ENA = 38;

// const int enc_A  = 19;
// const int enc_A2 = 23;

//Global
int error = 0;
volatile int counter_A=0,counter_B=0,counter_C=0; 
float x=0,y=0,w=0;// satuan x y dan w pakai pwm
float samping=0,ab=0,lo=0;
unsigned long lastPoll=0,pollInterval=500,lastUpdate=0;
int runst = 3,ini=0; 
int timeDl=50;
//Object
PS2X ps2x;
PID  pid_motorA(0,0,0);// kanan
PID  pid_motorB(0,0,0);// kiri 
PID  pid_motorC(0,0,0);// belakang
PID  pid_motorD(0,0,0);


void setup() {
  Serial.begin(115200);
  error = ps2x.config_gamepad(PS2_CLK, PS2_CMD, PS2_SEL, PS2_DAT, pressures, rumble);
  //error = ps2x.config_gamepad(52, 50, 53, 51, false, false);
  pinMode(PWM_on, OUTPUT);

	pinMode(PWM1_A, OUTPUT);
  pinMode(PWM2_A, OUTPUT);
  pinMode(PWM1_B, OUTPUT);
  pinMode(PWM2_B, OUTPUT);
  pinMode(PWM1_C, OUTPUT);
  pinMode(PWM2_C, OUTPUT);
  pinMode(PWM1_D, OUTPUT);
  pinMode(PWM2_D, OUTPUT);
  pinMode(PWM1_F, OUTPUT);
  pinMode(PWM2_F, OUTPUT);

  // pinMode(enc_A, INPUT);
  // pinMode(enc_B, INPUT);
  // pinMode(enc_C, INPUT);

  // pinMode(enc_A2, INPUT);
  // pinMode(enc_B2, INPUT);
  // pinMode(enc_C2, INPUT);

  // pinMode(switch_1, OUTPUT);
  // pinMode(switch_2, OUTPUT);

  Servo1.attach(6);
  Servo2.attach(8);
  Servo3.attach(10);  

  // pinMode(IN1,OUTPUT);
  // pinMode(IN2,OUTPUT);
  // pinMode(ENA,OUTPUT);

  digitalWrite(PWM_on, HIGH);
  //digitalWrite(ENA,HIGH);
  //-----------------------------------------Interrupt
	attachInterrupt(digitalPinToInterrupt(enc_A), enc_a, RISING);
//	attachInterrupt(digitalPinToInterrupt(enc_B), enc_b, RISING);
	attachInterrupt(digitalPinToInterrupt(enc_C), enc_c, RISING);
  //attachInterrupt(digitalPinToInterrupt(enc_D), enc_d, RISING);
  //-----------------------------------------Servo BLM
  
}

// control remot

void remot() {
//	Serial.println(127-ps2x.Analog(PSS_LY));
//	Serial.println(ps2x.Analog(PSS_LX)-127);
	y = map(127-ps2x.Analog(PSS_LY),-128,127,200,-200);
	x = map(ps2x.Analog(PSS_LX)-127,-128,127,-150,150);
  ab = map(127-ps2x.Analog(PSS_RY),-128,127,-150,150);
	samping = map(ps2x.Analog(PSS_RX)-127,-127,127,-75,75);
  // if(ps2x.Analog(PSS_RY)==0) {}
  // if(ps2x.Analog(PSS_RY)==255) {}

  if (ps2x.Button(PSB_L1))        {w=150;   }  //putar 
  if (ps2x.Button(PSB_R1))        {w=-150;    }  //putar 
  if (ps2x.Button(PSB_PAD_UP))    {y=-300;   }  //maju
  if (ps2x.Button(PSB_PAD_RIGHT)) {x=300.0;  }  //kanan
  if (ps2x.Button(PSB_PAD_LEFT))  {x=-300.0; }  //kiri
  if (ps2x.Button(PSB_PAD_DOWN))  {y=300;  }  //mundur
	if (ps2x.Button(PSB_CROSS))     {lo=0;}
  if (ps2x.Button(PSB_SQUARE))    {lo=30;}
  if (ps2x.Button(PSB_R2))  {ini+=10;}
  if (ps2x.Button(PSB_L2))    {ini-=10;}
  
  // if (ps2x.Button(PSB_CROSS))     {capit.write(CAPIT_TUTUP);}
  // if (ps2x.Button(PSB_SQUARE))    {capit.write(CAPIT_BUKA);}
  // if (ps2x.Button(PSB_TRIANGLE))  {tengah.write(SERVO_TENGAH_HORIZONTAL);dalem.write(SERVO_DALEM_HORIZONTAL);}
  // if (ps2x.Button(PSB_CIRCLE))    {tengah.write(SERVO_TENGAH_VERTIKAL);dalem.write(SERVO_DALEM_VERTIKAL);}
}


void update_setpoint(float kanan,float kiri,float belakangka,float belakangki){
	pid_motorA.set_setpoint(kanan);
	pid_motorB.set_setpoint(kiri);
	pid_motorC.set_setpoint(belakangka);
  pid_motorD.set_setpoint(belakangki);
}

void update_PID(float A,float B,float C){
	pid_motorA.update(A);
	pid_motorB.update(B);
	pid_motorC.update(C);
}


void loop() {
  //ini=0;
	if(lastPoll - millis()>= pollInterval){
		//Serial.print(counter_A/100);Serial.print(" ");Serial.print(counter_B/100);Serial.print(" ");Serial.println(counter_C/100);
		int baca_A=map(counter_A/100,0,7,0,255);
		int baca_B=map(counter_B/100,0,7,0,255);
		int baca_C=map(counter_C/100,0,7,0,255);
		//update_PID(baca_A,baca_B,baca_C);
		counter_A=0;counter_B=0;counter_C=0;

		lastPoll = millis();
	}
  
  x=0;y=0;
  w=0,samping=0;

	ps2x.read_gamepad();
	remot();
  //Serial.print(x);Serial.println(" ");Serial.println(y);
  //Serial.print(samping);Serial.print(" ");Serial.println(ab);
  // Serial.print(ps2x.Analog(PSS_RY));Serial.print(" "); Serial.println(ps2x.Analog(PSS_RX));

	float v1=0, v2=0, v3=0, v4=0;//v1 motor belakang, v2 motor kiri, v3 motor kanan
	//inverse_kinematics3(x,y,w,&v1,&v2,&v3);
	inverse_kinematics4(x,y,w,&v1,&v2,&v3,&v4);

  Servo1.write(ini);
  Servo2.write(lo);
  //Servo3.write(ini);
  if (ini<0){
    ini=0;
  }
  if(ini>=130){
    ini=130;
  }
  Serial.println(ini);
  
	//update_setpoint(v4,v3,v2,v1);
	motor((int)v1 ,4); //Motor belakang kanan
	motor((int)v2 ,3); //Motor Kanan depan
	motor((int)v3 ,2); //Motor belakang Kiri
  motor((int)v4 ,1); //Motor Kiri Depan
  
  motorArm(ab);
  //Serial.println((int)v4);
  //Serial.println((int)v2);
  //Serial.println((int)v1);
 
  delay(50);
}

void motorArm(int spd){
  if(spd>0){
    if(spd>255){spd=255;}
    digitalWrite(PWM2_F,HIGH);
    digitalWrite(PWM1_F,LOW);
  }else if(spd<0){
			spd = abs(spd);
			if(spd>255){spd=255;}
      digitalWrite(PWM2_F,LOW);
      digitalWrite(PWM1_F,HIGH);
  	}
		else{
      digitalWrite(PWM2_F,LOW);
      digitalWrite(PWM1_F,LOW);
    }
}

void motor(int spd,int motor){
	// fungsi untuk mengatur kecepatan motor dengan satuan pwm
	// nilai negatif membuat motor berputar ke arah sebaliknya
	// kalau positif puteran searah jarum jam jadi badan bakal muter berlawanan
	// motor A = motor kanan    = 1
	// motor B = motor kiri     = 2
	// motor C = motor belakang kanan = 3
  // motor D = motor belakang kiri = 4
	if(motor ==1){
		if(spd>0){
			// analogwrite cuman bisa memberi nilai sampai 0 sampai 255, kalau lebih yang dipakai jadi selisihnya
			if(spd>255){spd=255;}// memastikan supaya yang dipakai bukan selisihnya
			analogWrite(PWM2_A,spd);
			analogWrite(PWM1_A,0);
		}else if(spd<0){
			spd = abs(spd);
			if(spd>255){spd=255;}
			analogWrite(PWM2_A,0);
			analogWrite(PWM1_A,spd);
		}
		else{
			analogWrite(PWM1_A,0);
			analogWrite(PWM2_A,0);
		}
	}
	else if(motor==2){
		if(spd>0){
			if(spd>255){spd=255;}
			analogWrite(PWM1_B,spd);
			analogWrite(PWM2_B,0);
		}else if(spd<0){
			spd = abs(spd);
			if(spd>255){spd=255;}
			analogWrite(PWM1_B,0);
			analogWrite(PWM2_B,spd);
		}
		else{
			analogWrite(PWM1_B,0);
			analogWrite(PWM2_B,0);
		}
	}
	else if(motor==3){
		if(spd>0){
			if(spd>255){spd=255;}
			analogWrite(PWM1_C,spd);
			analogWrite(PWM2_C,0);
		}else if(spd<0){
			spd = abs(spd);
			if(spd>255){spd=255;}
			analogWrite(PWM1_C,0);
			analogWrite(PWM2_C,spd);
		}
		else{
			analogWrite(PWM1_C,0);
			analogWrite(PWM2_C,0);
		}
	}
  else if(motor==4){ // motor 4
		if(spd>0){
			if(spd>255){spd=255;}
			analogWrite(PWM1_D,spd);
			analogWrite(PWM2_D,0);
		}else if(spd<0){
			spd = abs(spd);
			if(spd>255){spd=255;}
			analogWrite(PWM1_D,0);
			analogWrite(PWM2_D,spd);
		}
		else{
			analogWrite(PWM1_D,0);
			analogWrite(PWM2_D,0);
		}
	}
}

void inverse_kinematics4(float vx,float vy,float w,float* v1,float* v2,float* v3,float* v4){
  *v1 =  1/sqrt(2)*-vx +  1/sqrt(2)*-vy + w;
  *v2 =  1/sqrt(2)* vx + -1/sqrt(2)*-vy + w;
  *v3 = -1/sqrt(2)*-vx +  1/sqrt(2)*-vy + w;
  *v4 = -1/sqrt(2)* vx +  1/sqrt(2)*vy + w;
}

void inverse_kinematics3(float vx,float vy,float w,float* v1,float* v2,float* v3){
  *v1 = -2*vx + 0*vy + 1*w;
  *v2 = 1*vx + 1/sqrt(3)*vy + 1*w;
  *v3 = 1*vx + -1/sqrt(3)*vy + 1*w;
}

//encoder
void enc_a() {	
    (digitalRead(enc_A2)==LOW)?counter_A++:counter_A--;
}

void enc_b() {
    (digitalRead(enc_B2)==LOW)?counter_B++:counter_B--;
}

void enc_c() {
    (digitalRead(enc_C2)==LOW)?counter_C++:counter_C--;
}