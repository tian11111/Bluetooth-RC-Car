/*

 * 蓝牙遥控差速小车控制代码
 * 比赛实战项目，基于Arduino平台开发
 * 硬件：Arduino UNO/Nano + HC-05/HC-06蓝牙模块 + L298N电机驱动 + 直流减速电机*2
 * 功能：通过蓝牙APP发送指令，实现小车前进、后退、差速转向、停止功能
 * 作者：tian11111
   */

#include <SoftwareSerial.h>
SoftwareSerial BT(2, 3);  // 蓝牙：RX=2，TX=3
char c;                   // 存储蓝牙指令
#define EA 5              // 左电机转速引脚
#define EB 10             // 右电机转速引脚
int L1=6, L2=7;           // 左电机方向引脚
int R1=8, R2=9;           // 右电机方向引脚

// 转速定义（比赛可快速调整）
#define FAST 255   // 最快速度（前进/后退/快速侧）
#define SLOW 100   // 慢速（差速转向时用）

// 前进（双电机同速正转）
void f() {
  digitalWrite(L1, 1); digitalWrite(L2, 0);
  digitalWrite(R1, 1); digitalWrite(R2, 0);
  analogWrite(EA, FAST);
  analogWrite(EB, FAST);
}

// 后退（双电机同速反转）
void b() {
  digitalWrite(L1, 0); digitalWrite(L2, 1);
  digitalWrite(R1, 0); digitalWrite(R2, 1);
  analogWrite(EA, FAST);
  analogWrite(EB, FAST);
}

// 差速左转（左慢右快，转向更灵活）
void l() {
  digitalWrite(L1, 1); digitalWrite(L2, 0);  // 左电机正转（慢）
  digitalWrite(R1, 1); digitalWrite(R2, 0);  // 右电机正转（快）
  analogWrite(EA, SLOW);
  analogWrite(EB, FAST);
}

// 差速右转（左快右慢，转向更灵活）
void r() {
  digitalWrite(L1, 1); digitalWrite(L2, 0);  // 左电机正转（快）
  digitalWrite(R1, 1); digitalWrite(R2, 0);  // 右电机正转（慢）
  analogWrite(EA, FAST);
  analogWrite(EB, SLOW);
}

// 停止（所有电机断电）
void s() {
  digitalWrite(L1, 0); digitalWrite(L2, 0);
  digitalWrite(R1, 0); digitalWrite(R2, 0);
  analogWrite(EA, 0);
  analogWrite(EB, 0);
}

void setup() {
  // 初始化串口和引脚
  Serial.begin(9600);
  BT.begin(9600);
  pinMode(L1, OUTPUT); pinMode(L2, OUTPUT);
  pinMode(R1, OUTPUT); pinMode(R2, OUTPUT);
  pinMode(EA, OUTPUT); pinMode(EB, OUTPUT);
  s();  // 上电默认停止（符合竞赛安全要求）
}

void loop() {
  // 读取蓝牙指令并执行对应动作
  if (BT.available()) {
    c = BT.read();  // 获取指令（f/b/l/r/s）
  }
switch(c) {
    case 'f':
        f();
        break;
    case 'b':
        b();
        break;
    case 'l':
        l();
        break;
    case 'r':
        r();
        break;
    case 's':
        s();
        break;
}

}
