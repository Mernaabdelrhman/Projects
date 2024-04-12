// Include necessary libraries

// Define maximum number of scenes
#define MAX_SCENES 3

// Define maximum number of operations in a scene
#define MAX_OPERATIONS 6
#define MAX_SPRINKLERS 4

// Define mutexes for each sprinkler
SemaphoreHandle_t sprinklerMutexes[MAX_SPRINKLERS];
SemaphoreHandle_t ScenarioMutexes[MAX_SCENES];
// Define a queue for scenes
QueueHandle_t sceneQueues[MAX_SCENES];
// Define scene operations
const char* scenes[MAX_SCENES][MAX_OPERATIONS] = {
  // Scene 1
  {
    "sp2 on 1",
    "wait 5 1",
    "sp2 off 1",
    "sp1 on 1",
    "wait 5 1",
    "sp1 off 1" },
  // Scene 2 - Add more scenes as needed
  {
    "sp2 on 2",
    "wait 5 2",
    "sp2 off 2",
    "sp3 on 2",
    "wait 5 2",
    "sp3 off 2" },
  // Scene 3
  {
    "sp3 on 2",
    "wait 5 3",
    "sp3 off 3",
    "sp4 on 3",
    "wait 5 3",
    "sp4 off 3" },
};

// Function to turn on a sprinkler (simulated with an LED)
void sprinklerOn(int sprinklerNumber) 
{
  xSemaphoreTake(sprinklerMutexes[sprinklerNumber - 1], portMAX_DELAY);
}

// Function to turn off a sprinkler (simulated with an LED)
void sprinklerOff(int sprinklerNumber) 
{
  xSemaphoreGive(sprinklerMutexes[sprinklerNumber - 1]);
}

void performOperation(const char* operation) {
    
    int sprinklerNumber;
    
    if (strncmp(operation + 4, "on", 2) == 0) {
        sprinklerNumber = atoi(operation + 2);
        
           sprinklerOn(sprinklerNumber);
           Serial.println(operation);
          
           // Serial.println("HELLO FROM ON");
           vTaskDelay(2000);        
    }
    else if (strncmp(operation + 4, "off", 3) == 0) {
        sprinklerNumber = atoi(operation + 2);
        Serial.println(operation);
        sprinklerOff(sprinklerNumber);
        vTaskDelay(2000);
    }
    // Perform other operations
    else {
        Serial.println(operation);
        vTaskDelay(2000);
    }
}

// Function to execute a scene
void executeSceneONE() {
  for (int i = 0; i < MAX_OPERATIONS; i++) {
    const char* operation = scenes[0][i];
    if (operation == NULL) {
      // End of operations for this scene
      break;
    }
    xSemaphoreTake(ScenarioMutexes[0], portMAX_DELAY);
    performOperation(operation);
    xSemaphoreGive(ScenarioMutexes[0]); 
  }
}

void executeSceneTWO() {
  for (int i = 0; i < MAX_OPERATIONS; i++) {
    const char* operation = scenes[1][i];
    if (operation == NULL) {
      // End of operations for this scene
      break;
    }
    xSemaphoreTake(ScenarioMutexes[1], portMAX_DELAY);
    performOperation(operation);
    xSemaphoreGive(ScenarioMutexes[1]); 
  }
}
void executeSceneTHREE() {
  for (int i = 0; i < MAX_OPERATIONS; i++) {
    const char* operation = scenes[2][i];
    if (operation == NULL) {
      // End of operations for this scene
      break;
    }

   xSemaphoreTake(ScenarioMutexes[2], portMAX_DELAY);
    performOperation(operation);
    xSemaphoreGive(ScenarioMutexes[2]); 
  }
}

// Task to execute a scene
// Task to execute a scene
// Task to execute a scene
void executeSceneTaskONE(void* parameter) {
    const int sceneIndex = 0; // Scene 1 index
    const char* operation;
    
        if (xQueueReceive(sceneQueues[sceneIndex], &operation, portMAX_DELAY) == pdTRUE) {
            executeSceneONE();
        } else {
            // No data received from the queue, exit the task
            }
    
    vTaskDelete(NULL);
}

void executeSceneTaskTWO(void* parameter) {
    const int sceneIndex = 1; // Scene 2 index
    const char* operation;
    
        if (xQueueReceive(sceneQueues[sceneIndex], &operation, portMAX_DELAY) == pdTRUE) {
            executeSceneTWO();
        } else {
           
        }
    
    vTaskDelete(NULL);
}

void executeSceneTaskTHREE(void* parameter) {
    const int sceneIndex = 2; // Scene 3 index
    const char* operation;
   
        if (xQueueReceive(sceneQueues[sceneIndex], &operation, portMAX_DELAY) == pdTRUE) {
            executeSceneTHREE();
        } else {
            
        }
  
    vTaskDelete(NULL);
}



// Task to read UART continuously
void uartTask(void* parameter) {
  while (true) {
    if (Serial.available() > 0) {
      int sceneNumber = Serial.parseInt();
      if (sceneNumber ==1) {
        xTaskCreate(executeSceneTaskONE, "ExecuteSceneTask1", 10000, NULL, 1, NULL);
      }
      else if(sceneNumber ==2)
      {
        xTaskCreate(executeSceneTaskTWO, "ExecuteSceneTask2", 10000, NULL, 1, NULL);
      }
      else if(sceneNumber ==3)
      {
        xTaskCreate(executeSceneTaskTHREE, "ExecuteSceneTask3", 10000, NULL, 1, NULL);
      }
    }
    vTaskDelay(100);
  }
}

void SendSceneQueues()
 {
    for (int sceneIndex = 0; sceneIndex < MAX_SCENES; sceneIndex++) {
        for (int i = 0; i < MAX_OPERATIONS; i++) {
            const char* operation = scenes[sceneIndex][i];
            if (operation == NULL) {
                // End of operations for this scene
                break;
            }
            xQueueSend(sceneQueues[sceneIndex], operation, portMAX_DELAY);
        }
    }
}


void setup() {
  Serial.begin(115200);
  delay(100);  // Allow serial monitor to initialize

  // Create mutexes for each sprinkler
  for (int i = 0; i < MAX_SPRINKLERS; i++) {
    sprinklerMutexes[i] = xSemaphoreCreateMutex();
  }

  for (int i = 0; i < MAX_SCENES; i++) {
    ScenarioMutexes[i] = xSemaphoreCreateMutex();
  }
  for (int i = 0; i < MAX_SCENES; i++) {
        sceneQueues[i] = xQueueCreate(MAX_OPERATIONS, sizeof(const char*));
    }

    SendSceneQueues();

  // Create task to read UART continuously
  xTaskCreate(uartTask, "UARTTask", 10000, NULL, 1, NULL);
}

void loop() 
{ 
}