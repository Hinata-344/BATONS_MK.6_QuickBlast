/*

81DBC936↓   0らいのバイク
81DB0EF1↓　　1シップ
81DBD926↓   2クイックブラスト

*/
#include <IRremote.h>  // ライブラリのインクルード
#include <Servo.h>
Servo servo_2;  //L右  180のばす 90 初期
Servo servo_3;  //R左  90 のばす 180初期

const int receiverPin = 11;    // 赤外線受信モジュール接続ピンをD2に
IRrecv receiver(receiverPin);  // IR受信オブジェクトの生成(使用ピンを指定)
decode_results results;        // 受信情報の格納先(メーカー名/受信したデータ&ビット数など)

const int IN1 = 4;
const int IN2 = 5;
const int IN3 = 6;
const int IN4 = 7;
const int ENA = 9;   // PWM制御で使うENAピンをD9に(モーター1のPWM制御ピン)
const int ENB = 10;  // PWM制御で使うENBピンをD10に(モーター2のPWM制御ピン)
const int MAX_A = 255;
const int MAX_B = 255;  //右に曲がる傾向があり、減速
int spead = 0;          // 0:high 1:low 2:h/l
bool punL = 0;
bool punR = 0;
bool Gatling = 0;
bool GatLR = 0;
int signal = 2;

void setup() {

  Serial.begin(115200);
  receiver.enableIRIn();  // 赤外線(IR)受信モジュールを有効に

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  servo_2.attach(2, 500, 2500);
  servo_3.attach(3, 500, 2500);

  pinMode(13, OUTPUT);

  delay(500);
  Serial.println("リモコンのキーを押して下さい！");

  analogWrite(ENA, MAX_A);
  analogWrite(ENB, MAX_B);

  servo_2.write(90);
  servo_3.write(180);
}

void (*resetFunc)(void) = 0;  //リセットするメソッド

void loop() {
  if (receiver.decode(&results)) {  // 赤外線受信モジュールからデータを受信したかの確認
    if (results.value == 0x81DBC936) {
      Serial.print("signalEvery");
      signal = 0;
    } else if (results.value == 0x81DB0EF1) {
      Serial.print("signalThis");
      signal = 1;
    } else if (results.value == 0x81DB0EF1) {
      Serial.print("signal???");
      signal = 2;
    }
    if (signal == 2) {
      if (results.value == 0xAA344 || results.value == 0x81DB40BF) {
        Serial.println("UP:ON");
        digitalWrite(IN1, LOW);
        digitalWrite(IN2, HIGH);
        digitalWrite(IN3, LOW);
        digitalWrite(IN4, HIGH);
        Spead(0);
      } else if (results.value == 0xBA344 || results.value == 0x81DB609F) {
        Serial.println("RIGHT:ON");
        digitalWrite(IN1, HIGH);
        digitalWrite(IN2, LOW);
        digitalWrite(IN3, LOW);
        digitalWrite(IN4, HIGH);
        Spead(0);
      } else if (results.value == 0xCA344 || results.value == 0x81DB10EF) {
        Serial.println("DOWN:ON");
        digitalWrite(IN1, HIGH);
        digitalWrite(IN2, LOW);
        digitalWrite(IN3, HIGH);
        digitalWrite(IN4, LOW);
        Spead(0);
      } else if (results.value == 0xDA344 || results.value == 0x81DB20DF) {
        Serial.println("LEFT:ON");
        digitalWrite(IN1, LOW);
        digitalWrite(IN2, HIGH);
        digitalWrite(IN3, HIGH);
        digitalWrite(IN4, LOW);
        Spead(0);
      } else if (results.value == 0xAB344 || results.value == 0x81DB28D7) {
        Serial.println("Spead:Up");
        spead = 0;
      } else if (results.value == 0xCB344 || results.value == 0x81DBA857) {
        Serial.println("Spead:Down");
        spead = 1;
      } else if (results.value == 0xBB344 || results.value == 0x81DB906F) {
        Serial.println("miniR");
        digitalWrite(IN1, HIGH);
        digitalWrite(IN2, LOW);
        digitalWrite(IN3, LOW);
        digitalWrite(IN4, HIGH);
        spead = 2;
        Spead(1);
      } else if (results.value == 0xDB344 || results.value == 0x81DBE01F) {
        Serial.println("miniL");
        digitalWrite(IN1, LOW);
        digitalWrite(IN2, HIGH);
        digitalWrite(IN3, HIGH);
        digitalWrite(IN4, LOW);
        spead = 2;
        Spead(1);
      } else if (results.value == 0xEA344 || results.value == 0x81DBA05F) {
        Serial.println("STOP:ON");
        digitalWrite(IN1, LOW);
        digitalWrite(IN2, LOW);
        digitalWrite(IN3, LOW);
        digitalWrite(IN4, LOW);
      } else if (results.value == 0x81DB6996) {
        Serial.println("PunchR:ON");  //12key
        if (punR) {
          servo_2.write(180);
        } else {
          servo_2.write(90);
        }
        punR = !punR;
        delay(150);
      } else if (results.value == 0x81DB31CE) {
        Serial.println("PunchL:ON");  //10key
        if (punL) {
          servo_3.write(90);
        } else {
          servo_3.write(180);
        }
        punL = !punL;
        delay(150);
      } else if (results.value == 0x81DBCE31) {
        Serial.print("Gatling:ON");  //11key
        Gatling = !Gatling;
      } else if (results.value == 0x81DB48B7) {
        Serial.println("KangarooGun:Right");
        servo_2.write(90);
        delay(80);
        servo_2.write(180);
        delay(80);
        servo_2.write(90);
        delay(100);
        servo_2.write(180);
        delay(80);
        servo_2.write(90);
        delay(150);
        servo_2.write(180);
        delay(200);
        servo_2.write(90);
      } else if (results.value == 0x81DBC837) {
        Serial.println("KangarooGun:Left");
        servo_3.write(180);
        delay(80);
        servo_3.write(90);
        delay(80);
        servo_3.write(180);
        delay(100);
        servo_3.write(90);
        delay(80);
        servo_3.write(180);
        delay(150);
        servo_3.write(90);
        delay(200);
        servo_3.write(180);
      } else if (results.value == 0x81DB807F) {
        Serial.println("bazooka");  //1key
        servo_2.write(90);
        servo_3.write(180);
        delay(100);
        servo_2.write(180);
        servo_3.write(90);
        delay(200);
        servo_2.write(90);
        servo_3.write(180);
      } else if (results.value == 0x81DBC936) {
        Serial.println("放送1_カンガルーバズーカガン");  //放送1key

        servo_2.write(90);
        servo_3.write(180);
        delay(80);
        servo_2.write(180);
        servo_3.write(90);
        delay(80);
        servo_2.write(90);
        servo_3.write(180);
        delay(100);
        servo_2.write(180);
        servo_3.write(900);
        delay(80);
        servo_2.write(90);
        servo_3.write(180);
        delay(150);
        servo_2.write(180);
        servo_3.write(90);
        delay(200);
        servo_2.write(90);
        servo_3.write(180);

      } else if (results.value == 0x81DB0EF1) {
        Serial.println("放送2");  //放送2key
        digitalWrite(IN1, HIGH);
        digitalWrite(IN2, LOW);
        digitalWrite(IN3, HIGH);
        digitalWrite(IN4, LOW);
        Spead(0);
        delay(1000);
        digitalWrite(IN1, LOW);
        digitalWrite(IN2, HIGH);
        digitalWrite(IN3, LOW);
        digitalWrite(IN4, HIGH);
        Spead(0);
        delay(1000);
        digitalWrite(IN1, LOW);
        digitalWrite(IN2, LOW);
        digitalWrite(IN3, LOW);
        digitalWrite(IN4, LOW);
      } else if (results.value == 0x81DBD926) {
        Serial.println("放送3");  //放送3key
        servo_2.write(90);
        servo_3.write(180);
        delay(100);
        servo_2.write(180);
        servo_3.write(90);
        delay(200);
        servo_2.write(90);
        servo_3.write(180);
      } else if (results.value == 0x81DBC03F) {
        Serial.println("jet〜");  //3key
        digitalWrite(IN1, HIGH);
        digitalWrite(IN2, LOW);
        digitalWrite(IN3, LOW);
        digitalWrite(IN4, HIGH);
        delay(500);
        digitalWrite(IN1, LOW);
        digitalWrite(IN2, LOW);
        digitalWrite(IN3, LOW);
        digitalWrite(IN4, LOW);
        delay(100);
        digitalWrite(IN1, LOW);
        digitalWrite(IN2, HIGH);
        digitalWrite(IN3, HIGH);
        digitalWrite(IN4, LOW);
        delay(500);
        digitalWrite(IN1, LOW);
        digitalWrite(IN2, LOW);
        digitalWrite(IN3, LOW);
        digitalWrite(IN4, LOW);
      } else if (results.value == 0x81DB30CF) {
        Serial.println("reset");  //ONkey
        resetFunc();
      }
    }
    //else Serial.println("未割り当てのキー");   // 未割り当てのキーが押された時
    Serial.print("IRコード: ");
    Serial.print(results.value, HEX);  // 16進数で受信値を出力
    Serial.print(",  ビット: ");
    Serial.println(results.bits);  // ビット数(受信値長)を出力
    Serial.println("");
    receiver.resume();
    digitalWrite(13, HIGH);
    delay(50);
    digitalWrite(13, LOW);
  }
  Gat();
  delay(10);
}
void Spead(int GLR) {
  if (spead == 0) {
    analogWrite(ENA, MAX_A);
    analogWrite(ENB, MAX_B);
  } else if (spead == 1) {
    analogWrite(ENA, MAX_A - 70);
    analogWrite(ENB, MAX_B - 70);
  } else if (spead == 2) {
    if (GLR == 0) {
      analogWrite(ENA, MAX_A);
      analogWrite(ENB, MAX_B);
    } else if (GLR == 1) {
      analogWrite(ENA, MAX_A - 70);
      analogWrite(ENB, MAX_B - 70);
    }
  }
}
void Gat() {
  if (Gatling) {
    if (GatLR) {
      servo_2.write(180);
      servo_3.write(180);
    } else {
      servo_2.write(90);
      servo_3.write(90);
    }
    delay(125);
    GatLR = !GatLR;
  }
}
