// 使用Blinker蓝牙控制ESP32小车（增加停止按钮）
#define BLINKER_BLE
#include <Blinker.h>
#include <ESP32Servo.h>


// ==================== 引脚定义 ====================
const int leftMotorIn1 = 23;    // 左电机方向1
const int leftMotorIn2 = 32;    // 左电机方向2
const int leftMotorPwm  = 26;   // 左电机PWM

const int rightMotorIn1 = 27;   // 右电机方向1
const int rightMotorIn2 = 25;   // 右电机方向2
const int rightMotorPwm = 33;   // 右电机PWM

const int servoPin = 18;        // 舵机信号引脚

// ==================== 全局变量 ====================
int currentSpeed = 0;            // 当前速度(0-255)
const int maxSpeed = 255;
const int minSpeed = 0;

bool isMovingForward = false;
bool isMovingBackward = false;
bool isTurningLeft = false;
bool isTurningRight = false;

Servo myServo;

// ==================== Blinker组件 ====================
BlinkerButton ButtonForward("btn-forward");
BlinkerButton ButtonBackward("btn-backward");
BlinkerButton ButtonLeft("btn-left");
BlinkerButton ButtonRight("btn-right");
BlinkerButton ButtonStop("btn-stop");           // 新增停止按钮
BlinkerButton ButtonServo0("btn-servo0");
BlinkerButton ButtonServo120("btn-servo120");
BlinkerSlider SliderSpeed("slider-speed");
BlinkerNumber NumberSpeed("num-speed");

// ==================== 电机底层函数 ====================
void setMotor(int in1, int in2, int pwmChannel, int speed, bool dir) {
  digitalWrite(in1, dir ? HIGH : LOW);
  digitalWrite(in2, dir ? LOW : HIGH);
  ledcWrite(pwmChannel, speed);
}

void stopCar() {
  digitalWrite(leftMotorIn1, LOW);
  digitalWrite(leftMotorIn2, LOW);
  digitalWrite(rightMotorIn1, LOW);
  digitalWrite(rightMotorIn2, LOW);
  ledcWrite(8, 0);   // 左电机通道8
  ledcWrite(9, 0);   // 右电机通道9

  isMovingForward = false;
  isMovingBackward = false;
  isTurningLeft = false;
  isTurningRight = false;

  Serial.println("小车停止");
}

void moveForward(int speed) {
  setMotor(leftMotorIn1, leftMotorIn2, 8, speed, true);
  setMotor(rightMotorIn1, rightMotorIn2, 9, speed, true);
  isMovingForward = true;
  Serial.print("前进，速度："); Serial.println(speed);
}

void moveBackward(int speed) {
  setMotor(leftMotorIn1, leftMotorIn2, 8, speed, false);
  setMotor(rightMotorIn1, rightMotorIn2, 9, speed, false);
  isMovingBackward = true;
  Serial.print("后退，速度："); Serial.println(speed);
}

void turnLeft(int speed) {
  int leftSpeed = speed * 0.4;
  int rightSpeed = speed;
  setMotor(leftMotorIn1, leftMotorIn2, 8, leftSpeed, true);
  setMotor(rightMotorIn1, rightMotorIn2, 9, rightSpeed, true);
  isTurningLeft = true;
  Serial.print("左转，左速："); Serial.print(leftSpeed); Serial.print("，右速："); Serial.println(rightSpeed);
}

void turnRight(int speed) {
  int leftSpeed = speed;
  int rightSpeed = speed * 0.4;
  setMotor(leftMotorIn1, leftMotorIn2, 8, leftSpeed, true);
  setMotor(rightMotorIn1, rightMotorIn2, 9, rightSpeed, true);
  isTurningRight = true;
  Serial.print("右转，左速："); Serial.print(leftSpeed); Serial.print("，右速："); Serial.println(rightSpeed);
}

// ==================== Blinker回调 ====================
void buttonForwardCallback(const String &state) {
  if (state == "press") moveForward(currentSpeed);
  else if (state == "release") isMovingForward = false;
}

void buttonBackwardCallback(const String &state) {
  if (state == "press") moveBackward(currentSpeed);
  else if (state == "release") isMovingBackward = false;
}

void buttonLeftCallback(const String &state) {
  if (state == "press") turnLeft(currentSpeed);
  else if (state == "release") isTurningLeft = false;
}

void buttonRightCallback(const String &state) {
  if (state == "press") turnRight(currentSpeed);
  else if (state == "release") isTurningRight = false;
}

// 新增停止按钮回调：按下立即停止
void buttonStopCallback(const String &state) {
  if (state == "press") {
    stopCar();
    Serial.println("停止按钮按下，强制停止");
  }
  // 释放时不做任何操作
}

void buttonServo0Callback(const String &state) {
  if (state == "press") {
    myServo.write(0);
    Serial.println("舵机转到0度");
  }
}

void buttonServo120Callback(const String &state) {
  if (state == "press") {
    myServo.write(60);
    Serial.println("舵机转到60度");
  }
}

void sliderSpeedCallback(int32_t value) {
  currentSpeed = map(value, 0, 100, minSpeed, maxSpeed);
  NumberSpeed.print(value);
  if (isMovingForward) moveForward(currentSpeed);
  else if (isMovingBackward) moveBackward(currentSpeed);
  else if (isTurningLeft) turnLeft(currentSpeed);
  else if (isTurningRight) turnRight(currentSpeed);
}

// ==================== 初始化 ====================
void setup() {
  Serial.begin(115200);

  // 电机方向引脚
  pinMode(leftMotorIn1, OUTPUT);
  pinMode(leftMotorIn2, OUTPUT);
  pinMode(rightMotorIn1, OUTPUT);
  pinMode(rightMotorIn2, OUTPUT);

  // 1. 先初始化舵机（让它占用低通道，如0）
  myServo.attach(servoPin);
  myServo.write(0);
  delay(200);

  // 2. 再初始化电机PWM（使用高位通道8、9）
  ledcSetup(8, 5000, 8);
  ledcAttachPin(leftMotorPwm, 8);
  ledcSetup(9, 5000, 8);
  ledcAttachPin(rightMotorPwm, 9);

  // 3. 停止电机
  stopCar();

  // 4. 初始化Blinker
  Blinker.begin();

  // 5. 注册回调（增加停止按钮）
  ButtonForward.attach(buttonForwardCallback);
  ButtonBackward.attach(buttonBackwardCallback);
  ButtonLeft.attach(buttonLeftCallback);
  ButtonRight.attach(buttonRightCallback);
  ButtonStop.attach(buttonStopCallback);       // 新增
  ButtonServo0.attach(buttonServo0Callback);
  ButtonServo120.attach(buttonServo120Callback);
  SliderSpeed.attach(sliderSpeedCallback);

  Serial.println("初始化完成");
}

// ==================== 主循环 ====================
void loop() {
  Blinker.run();
  // 自动停止逻辑（如果没有方向按钮被按下）
  if (!isMovingForward && !isMovingBackward && !isTurningLeft && !isTurningRight) {
    stopCar();
  }
  delay(20);
}