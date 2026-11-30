// Библиотека для управления компонентами в составе программно-аппаратного комплекса TEXHOUM
// Library for managing components within the TEXHOUM hardware-software platform

// Авторы библиотеки: Коркин Максим, Пятов Антон

#ifndef TEXHOUM_ALPHABOT_h
#define TEXHOUM_ALPHABOT_h
#include <Arduino.h>

class ENCODER {
public:
  ENCODER(byte pin_DIG);
  long getCount();
  void reset();
  void tick();
  long _count;
  byte _state;
  byte _lastState;

private:
  byte _pin_ENCODER;
};

class MOTOR {
public:
  MOTOR(byte in1, byte in2, byte en, ENCODER *encoder); // Инициализация
  void start(int speed);                                // Запуск мотора (скорость от -100 до 100)
  void stop();                                          // Остановка мотора
  void move(int degree, int speed);                     // Поворот мотора на заданное количество градусов
private:
  byte _in1;
  byte _in2;
  byte _en;
  int _speed; //  Текущая заданная скорость
  ENCODER *_encoder;
};

class US {
public:
  US(byte trig, byte echo);           //	Инициализация (pin TRIG, pin ECHO)
  long get();                         //	Определение расстояния
  void limit(uint16_t maxDistanceCm); // Порог дальности действия в см, по умолчанию 150
private:
  long returnDelay(); //	Время ECHO
  byte _pin_TRIG;     //	Номер вывода подключённого к TRIG
  byte _pin_ECHO;     //	Номер вывода подключённого к ECHO
  uint16_t _pulseinTimeout;
};

class SERVO {
public:
  SERVO(byte pin_DIG);               //  инициализация (pin dig)
  void rotate(int degree);           //  поворот сервомотора (угол от 0 до 180)
  void hold(int degree, float time); //  угол поворота в градусах от 0 до 180 и время в секундах
private:
  byte _pin_SERVO; //  номер пина
};

void encUpdate();
void encReset();

void drive(int degree, int speed);
void rotate(int degree, int speed);

extern MOTOR motor1;
extern MOTOR motor2;
extern US USS;
extern SERVO servo;
extern ENCODER encoder1;
extern ENCODER encoder2;

#endif
