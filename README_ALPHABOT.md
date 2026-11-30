# Библиотека для управления Waveshare AlphaBot v1 (Arduino)

Данная библиотека предоставляет единый интерфейс для управления основными компонентами робота Waveshare AlphaBot при использовании Arduino: моторами постоянного тока, энкодерами, ультразвуковым датчиком расстояния и сервомотором.

## Подключение библиотеки

```C++
#include <TEXHOUM_ALPHABOT.h>
```

Библиотека уже содержит объекты для компонентов AlphaBot с заданной распиновкой. Создавать их вручную для стандартной конфигурации робота не требуется.

---

## Предустановленные компоненты

При подключении библиотеки доступны следующие объекты:

| Объект | Назначение | Выводы Arduino (in1, in2, en) |
|---|---|---|
| `motor1` | Левый мотор | A0, A1, D5 |
| `motor2` | Правый мотор | A3, A2, D6 |
| `encoder1` | Энкодер первого мотора | D2 |
| `encoder2` | Энкодер второго мотора | D3 |
| `USS` | Ультразвуковой датчик | TRIG — D11, ECHO — D12 |
| `servo` | Сервомотор | D9 |

---

## Управление моторами постоянного тока

Библиотека позволяет управлять каждым мотором отдельно.

Скорость задаётся в диапазоне от **-100 до 100**:

- положительное значение — вращение в одном направлении;
- отрицательное значение — вращение в противоположном направлении;
- значение 0 — нулевая скорость.

Значения за пределами диапазона автоматически ограничиваются.

### Пример использования

```C++
motor1.start(100);   // Запуск первого мотора на максимальной скорости
motor2.start(-50);   // Запуск второго мотора в обратном направлении на половине скорости

motor1.stop();       // Остановка первого мотора
motor2.stop();       // Остановка второго мотора
```

### Поворот мотора на заданный угол

Для поворота отдельного мотора на заданный угол используется метод `move()`. Для определения угла библиотека использует связанный с мотором энкодер.

```C++
motor1.move(360, 50); // Поворот первого колеса на 360° со скоростью 50 по часовой стрелке
motor2.move(360, -50); // Поворот второго колеса на 360° со скоростью 50 против часовой стрелки
```

Метод ожидает достижения заданного количества тиков энкодера, после чего останавливает мотор. Угол задаётся положительным числом, а направление вращения определяется знаком скорости.

---

## Управление движением робота

Библиотека предоставляет две функции для управления движением всего робота. Обе функции используют показания энкодеров для коррекции движения.

### Движение по прямой

```C++
drive(360, 50);   // Движение вперёд, каждое колесо делает 1 оборот
drive(720, -50);  // Движение назад, каждое колесо делает 2 оборота
```

Первый аргумент задаёт угол вращения колёс в градусах, второй — скорость от -100 до 100.

За один оборот колеса (360°) робот проезжает 204,2 мм. За один градус - около 0,567 мм. Из-за допусков литья резины и проминания под весом робота реальный рабочий диаметр может отличаться.

### Поворот на месте

```C++
rotate(90, 50);    // Поворот робота на 90°
rotate(-90, 50);   // Поворот робота в противоположную сторону на 90°
```

Первый аргумент задаёт угол поворота корпуса робота в градусах, второй — скорость. Поворот выполняется танковым способом: колёса вращаются в противоположных направлениях.

**Важно:**

Функции `drive()` и `rotate()`, а также метод `MOTOR::move()` выполняются синхронно и блокируют выполнение остального кода до завершения движения. Для их работы необходимы сигналы от энкодеров и ненулевая скорость. Если сигналы энкодеров не поступают,  функции не смогут завершиться.

После завершения движения счётчики энкодеров автоматически сбрасываются.

---

## Работа с энкодерами

Библиотека предоставляет два объекта энкодеров: `encoder1` и `encoder2` для колёс на мотор-редукторах `motor1` и `motor2`.

Поддерживаются следующие методы:

- `getCount()` — получение текущего количества зарегистрированных изменений сигнала ("тиков");
- `reset()` — сброс счётчика;
- `tick()` — опрос входа энкодера и обновление счётчика.

Для одновременного обновления обоих энкодеров предусмотрена функция `encUpdate()`, а для сброса обоих счётчиков — `encReset()`.

### Получение показаний энкодеров

```C++
void loop() {
  encUpdate();

  long leftCount = encoder1.getCount();
  long rightCount = encoder2.getCount();
}
```

### Сброс счётчиков

```C++
encReset(); // Сброс показаний обоих энкодеров
```

### Вращение мотора на заданное количество тиков
```C++
encoder1.reset();
motor1.start(50);
while (encoder1.getCount() < 100) {
	encoder1.tick();
}
```

**Важно:**

Энкодеры данного робота считают изменения уровня сигнала, но не определяют направление вращения. При самостоятельном использовании энкодеров необходимо регулярно вызывать `encUpdate()` или `tick()`, чтобы не пропускать импульсы.

---

## Управление сервомотором

Библиотека позволяет управлять сервомотором через цифровой вывод Arduino.

### Поворот сервомотора

```C++
servo.rotate(0);    // Поворот в положение 0°
servo.rotate(90);   // Поворот в положение 90°
servo.rotate(180);  // Поворот в положение 180°
```

Значение угла автоматически ограничивается диапазоном от 0 до 180°.

### Удержание положения

```C++
servo.hold(90, 10); // Подача управляющих импульсов для удержания 90° в течение 10 секунд
```

Первый аргумент задаёт угол от 0 до 180°, второй — продолжительность в секундах. По завершении указанного времени подача управляющих импульсов прекращается.

### Добавление сервомоторов

При необходимости можно создать дополнительный объект сервомотора, указав используемый цифровой вывод.

```C++
SERVO servo2(10); // Создание дополнительного сервомотора на выводе D10
```

---

## Ультразвуковой датчик расстояния (HC-SR04)

Библиотека обеспечивает работу с ультразвуковым датчиком расстояния, подключённым к выводам TRIG и ECHO.

Алгоритм работы:

1. отправка стартового импульса;
2. ожидание ответного сигнала;
3. преобразование времени возвращения звуковой волны в расстояние.

### Получение расстояния

```C++
long distance = USS.get(); // Получение расстояния в сантиметрах
```

При отсутствии ответного сигнала после нескольких попыток функция возвращает **0**.

### Изменение максимальной дистанции

```C++
USS.limit(200); // Изменение порога ожидания эха примерно до 200 см
```

Значение по умолчанию — **150 см**.

---

# Library for controlling the Waveshare AlphaBot v1 (Arduino)

This library provides a unified interface for controlling the main components of the Waveshare AlphaBot robot when used with Arduino: DC motors, encoders, an ultrasonic distance sensor, and a servo motor.

## Connecting the library

```C++
#include <TEXHOUM_ALPHABOT.h>
```

The library already contains objects for the AlphaBot components with their pin assignments configured. You do not need to create these objects manually for the standard robot configuration.

---

## Preconfigured components

The following objects are available when the library is included:

| Object | Purpose | Arduino pins (in1, in2, en) |
|---|---|---|
| `motor1` | Left motor | A0, A1, D5 |
| `motor2` | Right motor | A3, A2, D6 |
| `encoder1` | Encoder of the first motor | D2 |
| `encoder2` | Encoder of the second motor | D3 |
| `USS` | Ultrasonic distance sensor | TRIG — D11, ECHO — D12 |
| `servo` | Servo motor | D9 |

---

## DC motor control

The library allows each motor to be controlled separately.

The speed is specified in the range from **-100 to 100**:

- a positive value — rotation in one direction;
- a negative value — rotation in the opposite direction;
- a value of 0 — zero speed.

Values outside this range are automatically limited.

### Usage example

```C++
motor1.start(100);   // Start the first motor at maximum speed
motor2.start(-50);   // Start the second motor in reverse at half speed

motor1.stop();       // Stop the first motor
motor2.stop();       // Stop the second motor
```

### Rotating a motor through a specified angle

The `move()` method is used to rotate an individual motor through a specified angle. The library uses the encoder associated with the motor to determine the angle.

```C++
motor1.move(360, 50); // Rotate the first wheel by 360° at speed 50 clockwise
motor2.move(360, -50); // Rotate the second wheel by 360° at speed 50 counterclockwise
```

The method waits until the specified number of encoder ticks has been reached, then stops the motor. The angle must be a positive number, and the direction of rotation is determined by the sign of the speed.

---

## Controlling the robot's movement

The library provides two functions for controlling the movement of the entire robot. Both functions use encoder readings to correct the movement.

### Driving straight

```C++
drive(360, 50);   // Move forward; each wheel makes 1 revolution
drive(720, -50);  // Move backward; each wheel makes 2 revolutions
```

The first argument specifies the wheel rotation angle in degrees, and the second specifies the speed from -100 to 100.

For one wheel revolution (360°), the robot travels 204.2 mm. For one degree, it travels approximately 0.567 mm. Due to rubber molding tolerances and compression under the robot's weight, the actual effective wheel diameter may differ.

### Turning in place

```C++
rotate(90, 50);    // Turn the robot by 90°
rotate(-90, 50);   // Turn the robot 90° in the opposite direction
```

The first argument specifies the robot's body rotation angle in degrees, and the second specifies the speed. The turn is performed using tank steering: the wheels rotate in opposite directions.

**Important:**

The `drive()` and `rotate()` functions, as well as the `MOTOR::move()` method, execute synchronously and block the execution of the remaining code until the movement is complete. They require encoder signals and a non-zero speed. If no encoder signals are received, the functions will not be able to finish.

The encoder counters are automatically reset after the movement is complete.

---

## Working with encoders

The library provides two encoder objects: `encoder1` and `encoder2`, for the wheels driven by the `motor1` and `motor2` gear motors.

The following methods are supported:

- `getCount()` — returns the current number of registered signal changes ("ticks");
- `reset()` — resets the counter;
- `tick()` — polls the encoder input and updates the counter.

The `encUpdate()` function is provided to update both encoders simultaneously, while `encReset()` resets both counters.

### Reading encoder values

```C++
void loop() {
  encUpdate();

  long leftCount = encoder1.getCount();
  long rightCount = encoder2.getCount();
}
```

### Resetting the counters

```C++
encReset(); // Reset the readings of both encoders
```

### Rotating a motor by a specified number of ticks
```C++
encoder1.reset();
motor1.start(50);
while (encoder1.getCount() < 100) {
	encoder1.tick();
}
```

**Important:**

The encoders on this robot count signal level changes, but do not determine the direction of rotation. When using the encoders independently, you must call `encUpdate()` or `tick()` regularly to avoid missing pulses.

---

## Servo motor control

The library allows the servo motor to be controlled through an Arduino digital pin.

### Rotating the servo motor

```C++
servo.rotate(0);    // Rotate to the 0° position
servo.rotate(90);   // Rotate to the 90° position
servo.rotate(180);  // Rotate to the 180° position
```

The angle value is automatically limited to the range from 0 to 180°.

### Holding a position

```C++
servo.hold(90, 10); // Send control pulses to hold the 90° position for 10 seconds
```

The first argument specifies an angle from 0 to 180°, and the second specifies the duration in seconds. When the specified time has elapsed, the control pulses stop.

### Adding servo motors

When necessary, you can create an additional servo motor object by specifying the digital pin it uses.

```C++
SERVO servo2(10); // Create an additional servo motor on pin D10
```

---

## Ultrasonic distance sensor (HC-SR04)

The library provides support for an ultrasonic distance sensor connected to the TRIG and ECHO pins.

Operating principle:

1. sending a trigger pulse;
2. waiting for the echo signal;
3. converting the sound wave return time into a distance.

### Reading the distance

```C++
long distance = USS.get(); // Get the distance in centimeters
```

If no response is received after several attempts, the function returns **0**.

### Changing the maximum distance

```C++
USS.limit(200); // Change the echo timeout threshold to approximately 200 cm
```

The default value is **150 cm**.
