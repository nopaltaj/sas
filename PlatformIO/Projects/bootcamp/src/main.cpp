// #include <Arduino.h>
// #include <Wire.h>>
// #include <LiquidCrystal_I2C.h>
// #include <DHT.h>

// const int pinDHT = 4;
// LiquidCrystal_I2C lcd(0x27, 16, 2);

// #define DHTTYPE DHT11
// DHT dht(pinDHT, DHTTYPE);



// // put function declarations here:
// int myFunction(int, int);

// void setup() {
//   Serial.begin(9600);
//   lcd.init();
//   lcd.backlight();

//   lcd.setCursor(0,0);
//   lcd.print("LCD Siap");

//   Serial.print("Sistem siap");
//   delay(3000);
//   // put your setup code here, to run once:
//   int result = myFunction(2, 3);
// }

// void loop() {

//   float hum = dht.readHumidity();
//   float cel = dht.readTemperature();

//   lcd.clear();
//   lcd.setCursor(0,0);
//   lcd.print("Hum: ");
//   lcd.print(hum);

//   lcd.setCursor(0,1);
//   lcd.print("cel ");
//   lcd. print(cel);

//   delay(1000);
//   // put your main code here, to run repeatedly:
// }

// // put function definitions here:
// int myFunction(int x, int y) {
//   return x + y;
// }

#include <Arduino.h>
#include <micro_ros_platformio.h>
#include <rcl/rcl.h>
#include <rclc/rclc.h>
#include <rclc/executor.h>
#include <std_msgs/msg/string.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

rcl_publisher_t publisher;
std_msgs__msg__String msg;

rclc_executor_t executor;
rclc_support_t support;
rcl_allocator_t allocator;
rcl_node_t node;
rcl_timer_t timer;

LiquidCrystal_I2C lcd(0x27, 16, 2);
char message_buffer[100];

unsigned long previous_time = 0;
int counter = 0;




void setupMicroROS(){
  allocator = rcl_get_default_allocator();
  rclc_support_init(&support, 0, NULL, &allocator);
  rclc_node_init_default(&node, "esp32_node", "", &support);
  rclc_publisher_init_default(
    &publisher,
    &node,
    ROSIDL_GET_MSG_TYPE_SUPPORT(std_msgs, msg, String),
    "JOKO"
  );

  msg.data.data = message_buffer;
  msg.data.size = 0;
  msg.data.capacity = sizeof(message_buffer);
  message_buffer[0] = '\0';
}

void setup(){
  Serial.begin(115000);
  set_microros_serial_transports(Serial);
  Wire.begin(25,26);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 1);
  lcd.print("Publisher: JOKO");
  lcd.setCursor(0, 0);
  lcd.print("Subscriber: JOKO");
  delay(2000);

  setupMicroROS();
  lcd.clear();
  lcd.print("Connected to micro-ROS agent");
  delay(1000);

}

void loop() {
  if(millis() - previous_time > 1000){
    previous_time = millis();
    counter++;
    snprintf(message_buffer, sizeof(message_buffer), "Hello from ESP32! %d", counter);
    msg.data.size = strlen(message_buffer);
    rcl_publish(&publisher, &msg, NULL);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Published!");
    lcd.setCursor(0, 1);
    lcd.print("Counter: ");
    lcd.print(counter);
    counter++;
  }

  delay(10);
}
