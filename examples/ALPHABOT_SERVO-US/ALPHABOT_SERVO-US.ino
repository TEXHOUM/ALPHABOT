#include <TEXHOUM_ALPHABOT.h>

void setup() {
	
  Serial.begin(9600);

  for (int i = 0; i <= 180; i+=60) {
  	// Поворачиваем сервопривод на заданный угол | Rotate the servo to the specified angle
	  servo.rotate(i);
	
	  delay(1000);
	
	  // Получаем расстояние в сантиметрах | Get the distance in centimeters
	  long distance = USS.get();
	
	  // Выводим положение сервопривода | Print the servo position
	  Serial.print("Angle / Угол: ");
	  Serial.print(i);
	  Serial.print(" | ");
	
	  // Выводим результат измерения | Print the measurement result
	  Serial.print("Distance / Расстояние: ");
	  Serial.print(distance);
	  Serial.println(" cm");
  }
 
}

void loop() {
}
