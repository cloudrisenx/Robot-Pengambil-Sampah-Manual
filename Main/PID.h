#ifndef PID_H
#define PID_H
// Kode asli milik 622022003 Daya Sjahpoetro (https://github.com/anno2003), yang juga mengajari saya
class PID{
	private:
	float kp=0,ki=0,kd=0;
	float setpoint=0;
	float error_sebelum=0;
	float total_error=0;
	float hasil=0;
	
	public:
	PID();
	PID(float,float,float);
	void set_gain(float,float,float);
	void set_setpoint(float);
	float get_setpoint();
	float update(float nilai_bacaan);
	float update(float nilai_bacaan,float dt);
	float get_hasil();
};

PID::PID(){
	kp=0;ki=0;kd=0;
	setpoint=0;
	error_sebelum=0;
	total_error=0;
}
PID::PID(float p,float i,float d){
	kp=p;ki=i;kd=d;
	setpoint=0;
	error_sebelum=0;
	total_error=0;
}

void PID::set_gain(float p,float i,float d){
	kp=p;ki=i;kd=d;
}

void PID::set_setpoint(float s){
	setpoint = s;
}

float PID::get_setpoint(){
	return setpoint;
}

float PID::update(float n){
	float error = setpoint - n;
	total_error += error;
	
	float P = kp*error;
	float I = ki*total_error;
	float D = kd*(error-error_sebelum);

	hasil = P+I+D;

	error_sebelum = error;
	total_error = I;//anti windup
	return hasil;
}

float PID::get_hasil(){
	return hasil;
}
#endif
