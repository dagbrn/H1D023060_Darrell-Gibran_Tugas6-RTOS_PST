#include <Arduino_FreeRTOS.h>
#include <queue.h>

QueueHandle_t dataQueue;

// read sensor LDR
void TaskSensor(void *pvParameters) {
  int ldrValue;

  while (1) {
    ldrValue = analogRead(A0);

    xQueueSend(dataQueue, &ldrValue, portMAX_DELAY);

    Serial.print("LDR: ");
    Serial.println(ldrValue);

    vTaskDelay(500 / portTICK_PERIOD_MS);
  }
}

// kontrol LED
void TaskOutput(void *pvParameters) {
  int receivedValue;

  while (1) {
    if (xQueueReceive(dataQueue, &receivedValue, portMAX_DELAY)) {
      Serial.print("Diterima: ");
      Serial.println(receivedValue);

      if (receivedValue < 500) { // gelap
        digitalWrite(13, HIGH);
      } else {
        digitalWrite(13, LOW);
      }
    }
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(13, OUTPUT);

  dataQueue = xQueueCreate(5, sizeof(int));

  xTaskCreate(TaskSensor, "Sensor", 128, NULL, 1, NULL);
  xTaskCreate(TaskOutput, "Output", 128, NULL, 1, NULL);
}

void loop() {}