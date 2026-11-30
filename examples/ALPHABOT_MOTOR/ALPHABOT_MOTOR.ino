#include <TEXHOUM_ALPHABOT.h>

void setup() {

  // Запускаем первый мотор на 1 секунду | Run motor 1 for 1 second
  motor1.start(50);
  delay(1000);
  motor1.stop();  // Останавливаем первый мотор | Stop motor 1

  delay(500);

  // Запускаем второй мотор на 1 секунду | Run motor 2 for 1 second
  motor2.start(50);
  delay(1000);
  motor2.stop();  // Останавливаем второй мотор | Stop motor 2

  delay(500);

  // Поворачиваем первый мотор на 360° по энкодеру | Rotate motor 1 by 360° using its encoder
  motor1.move(360, 50);

  // Поворачиваем второй мотор на 360° по энкодеру | Rotate motor 2 by 360° using its encoder
  motor2.move(360, 50);

  delay(500);

  // Движение вперёд на 720° поворота колёс | Drive forward by 720° of wheel rotation
  drive(720, 50);

  delay(500);

  // Движение назад на 720° поворота колёс | Drive backward by 720° of wheel rotation
  drive(720, -50);

  delay(500);

  // Поворот робота на 90° в одну сторону | Turn the robot 90° in one direction
  turn(90, 50);

  delay(500);

  // Поворот робота на 90° в другую сторону | Turn the robot 90° in the opposite direction
  turn(-90, 50);
}

void loop() {
}
