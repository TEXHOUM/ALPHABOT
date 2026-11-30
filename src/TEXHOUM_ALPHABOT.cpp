#include "TEXHOUM_ALPHABOT.h"
#include <Arduino.h>

float k_forward = 1; // коэффициент усиления для езды прямо
float k_turn = 1;    // коэффициент для поворотов

// конструктор
MOTOR::MOTOR(byte in1, byte in2, byte en, ENCODER *encoder) {
  _in1 = in1;
  _in2 = in2;
  _en = en;
  _encoder = encoder;
  pinMode(_in1, OUTPUT);
  pinMode(_in2, OUTPUT);
  pinMode(_en, OUTPUT);
}

// Запуск мотора
void MOTOR::start(int speed) {
  _speed = constrain(speed, -100, 100); // ограничиваем скорость speed допустимым диапазоном и записываем её как параметр мотора _speed
  //_speed = -_speed;                                // Инвертируем направление для соответствия положительной скорости движению вперёд
  int voltage = map(_speed, -100, 100, -255, 255); // переводим скорость в вольтаж, пропорционально перенося значение между диапазонами

  if (voltage >= 0) {
    digitalWrite(_in1, HIGH);
    digitalWrite(_in2, LOW);
    analogWrite(_en, voltage);
  }
  if (voltage < 0) {
    digitalWrite(_in1, LOW);
    digitalWrite(_in2, HIGH);
    analogWrite(_en, -voltage);
  }
}

// Остановка мотора
void MOTOR::stop() {
  digitalWrite(_in1, LOW);
  digitalWrite(_in2, LOW);
  analogWrite(_en, 255);
} // в даташите указано, что при высоком уровне en мотор останавливается резко, если равны in

// Поворот мотора на заданное количество градусов
void MOTOR::move(int degree, int speed) {

  int ticks = round(degree / 9.0); // градусы в тики
  _encoder->reset();

  start(speed);

  while (_encoder->getCount() < ticks) {
    _encoder->tick();
  }

  stop();
  _encoder->reset();
}

US::US(byte trig, byte echo) {
  _pin_TRIG = trig;
  pinMode(_pin_TRIG, OUTPUT); // инициализация TRIG
  _pin_ECHO = echo;
  pinMode(_pin_ECHO, INPUT); // инициализация ECHO
  _pulseinTimeout = 9445;    // значение по умолчанию - 150 см ((150+12)*58.3)
  digitalWrite(_pin_TRIG, LOW);
}

// определение расстояния
long US::get() {

  long time = 0;
  byte k = 0;

  while (time <= 0 and k < 5) { // пока не получено ненулевое значение и количество проходов меньше пяти
    k += 1;
    time = returnDelay(); // Считываем длительность импульса на выводе ECHO
  }

  return (long)(time / 58.3f + 0.5f); // округление до ближайшего целого и вывод результата в см
}

// определение длительности
long US::returnDelay() {

  digitalWrite(_pin_TRIG, HIGH); // Устанавливаем высокий уровень на TRIG
  delayMicroseconds(10);         // Ждём 10 мкс
  digitalWrite(_pin_TRIG, LOW);  // Устанавливаем низкий уровень на TRIG

  return pulseIn(_pin_ECHO, HIGH, _pulseinTimeout); // Фиксируем вермя возвращения сигнала
}

void US::limit(uint16_t maxDistanceCm) {                                  // Изменение максимального времени ожидания возврата сигнала для увеличения дальности действия
  _pulseinTimeout = (unsigned long)((maxDistanceCm + 12) * 58.3f + 0.5f); // 12 - компенсация дополнительной задержки
}

// инициализация модуля
SERVO::SERVO(byte pin_DIG) {
  _pin_SERVO = pin_DIG;
  pinMode(_pin_SERVO, OUTPUT); //  инициализация сигнального пина
  digitalWrite(_pin_SERVO, LOW);
}

// поворот сервомотора на заданный угол
void SERVO::rotate(int degree) {

  degree = constrain(degree, 0, 180);

  for (int i = 0; i < 20; i++) {
    int pulse = map(degree, 0, 180, 500, 2500); // перевод граудсов в длительность импульса
    digitalWrite(_pin_SERVO, HIGH);
    delayMicroseconds(pulse);
    digitalWrite(_pin_SERVO, LOW);
    delay(20); // 50 Hz
  }
}

void SERVO::hold(int degree, float time) {

  degree = constrain(degree, 0, 180);

  if (time <= 0)
    return;

  int pulse = map(degree, 0, 180, 500, 2500);
  unsigned long startTime = millis();
  unsigned long duration = (unsigned long)(time * 1000.0f);

  while (millis() - startTime < duration) {
    digitalWrite(_pin_SERVO, HIGH);
    delayMicroseconds(pulse);
    digitalWrite(_pin_SERVO, LOW);
    delay(20);
  }
}

ENCODER::ENCODER(byte pin_DIG) {
  _pin_ENCODER = pin_DIG;
  pinMode(_pin_ENCODER, INPUT);
  _state = digitalRead(_pin_ENCODER);
  _lastState = _state;
  _count = 0;
}

long ENCODER::getCount() { return _count; }

void ENCODER::reset() { _count = 0; }

void ENCODER::tick() {

  _state = digitalRead(_pin_ENCODER);

  if (_lastState != _state) {
    _lastState = _state;
    _count++;
  }
}

void encUpdate() {
  encoder1.tick();
  encoder2.tick();
}

void encReset() {
  encoder1.reset();
  encoder2.reset();
}

void rotate(int degree, int speed) { // поворот танком

  encReset();
  int error = 0;

  if (degree < 0) { // если градусы отрицательные - меняем направление моторов
    speed = -speed;
    degree = -degree;
  }

  int ticks = round(degree * (418.0 / 360 / 5.1));
  int error_direction = 1;

  if (speed < 0) {
    error_direction = -1;
  } // если speed отрицательная и робот едет назад, ошибка инвертируется

  while (encoder2.getCount() + encoder1.getCount() < ticks * 2) {
    encUpdate();
    error = encoder1.getCount() - encoder2.getCount();
    motor1.start(speed - (error * k_turn * error_direction));
    motor2.start(-(speed + error * k_turn * error_direction));
  }

  motor1.stop();
  motor2.stop();
  encReset();
}
/*
 418мм - длина окружности с центром между колёсами, проходящей через середину покрышек
 при повороте танком 1 градус поворота это 1.221 мм пути колеса
 */
void drive(int degree, int speed) {

  encReset();
  int ticks = round(degree / 9.0); // градусы в тики
  int error = 0;
  int error_direction = 1;

  if (speed < 0) {
    error_direction = -1;
  } // если speed отрицательная и робот едет назад, ошибка инвертируется

  while ((encoder1.getCount() + encoder2.getCount()) / 2 < ticks) {
    encUpdate();
    error = encoder1.getCount() - encoder2.getCount();
    motor1.start(speed - (error * k_forward * error_direction));
    motor2.start(speed + (error * k_forward * error_direction));
  }

  motor1.stop();
  motor2.stop();
  encReset();
}
/*
 диаметр колеса - 65
 длина окружности - 204,2
 оборот - 40 тиков
 тик - 9 градусов / 5.1 мм
 градус - 0.567 мм
 */
ENCODER encoder1(2);
ENCODER encoder2(3);
MOTOR motor1(A0, A1, 5, &encoder1);
MOTOR motor2(A3, A2, 6, &encoder2);
US USS(11, 12);
SERVO servo(9);
