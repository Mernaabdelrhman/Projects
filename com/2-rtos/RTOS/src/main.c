#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "freertos/queue.h"
#include <string.h>
#define MAX_SCENES 4
#define MAX_OPERATIONS 7
#define MAX_SPRINKLERS 4

SemaphoreHandle_t sprinklerMutexes[MAX_SPRINKLERS];
SemaphoreHandle_t ScenarioMutexes[MAX_SCENES];
QueueHandle_t sceneQueues[MAX_SCENES];

const char *scenes[MAX_SCENES][MAX_OPERATIONS] =
    {
        {"sp2 on 1", "wait 5 1", "sp2 off 1", "sp1 on 1", "wait 5 1", "sp1 off 1", NULL},
        {"sp2 on 2", "wait 5 2", "sp2 off 2", "sp3 on 2", "wait 5 2", "sp3 off 2", NULL},
        {"sp3 on 2", "wait 5 3", "sp3 off 3", "sp4 on 3", "wait 5 3", "sp4 off 3", NULL}};

void sprinklerOn(int sprinklerNumber)
{
    xSemaphoreTake(sprinklerMutexes[sprinklerNumber - 1], portMAX_DELAY);
}

void sprinklerOff(int sprinklerNumber)
{
    xSemaphoreGive(sprinklerMutexes[sprinklerNumber - 1]);
}

void performOperation(const char *operation)
{
    int sprinklerNumber;

    if (strncmp(operation + 4, "on", 2) == 0)
    {
        sprinklerNumber = atoi(operation + 2);
        sprinklerOn(sprinklerNumber);
        printf("%s\n", operation);
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
    else if (strncmp(operation + 4, "off", 3) == 0)
    {
        sprinklerNumber = atoi(operation + 2);
        sprinklerOff(sprinklerNumber);
        printf("%s\n", operation);
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
    else
    {
        printf("%s\n", operation);
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

void executeScene(int sceneIndex)
{
    const char **operationPtr = scenes[sceneIndex];

    while (*operationPtr != NULL)
    {
        xSemaphoreTake(ScenarioMutexes[sceneIndex], portMAX_DELAY);
        performOperation(*operationPtr);
        xSemaphoreGive(ScenarioMutexes[sceneIndex]);

        operationPtr++;
    }
}

void executeSceneTask(void *parameter)
{
    int sceneIndex = *((int *)parameter);
    executeScene(sceneIndex);
    vTaskDelete(NULL);
}

void uartTask(void *parameter)
{
    for (;;)
    {
        int sceneNumber = 0 ;
        scanf("%d", &sceneNumber);

        if (sceneNumber >= 1 && sceneNumber <= MAX_SCENES)
        {
            int *sceneIndex = (int *)malloc(sizeof(int));
            *sceneIndex = sceneNumber - 1;
            xTaskCreate(executeSceneTask, "ExecuteSceneTask", 10000, sceneIndex, 1, NULL);
        }

        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

void SendSceneQueues()
{
    QueueHandle_t *sceneQueuePtr = sceneQueues;

    for (int sceneIndex = 0; sceneIndex < MAX_SCENES; sceneIndex++, sceneQueuePtr++)
    {
        const char **operationPtr = scenes[sceneIndex];

        while (*operationPtr != NULL)
        {
            const char *operation = *operationPtr;
            xQueueSend(*sceneQueuePtr, operation, portMAX_DELAY);
            operationPtr++;
        }
    }
}

void app_main()
{
    SemaphoreHandle_t *sprinklerMutexPtr = sprinklerMutexes;
    for (int i = 0; i < MAX_SPRINKLERS; i++, sprinklerMutexPtr++)
    {
        *sprinklerMutexPtr = xSemaphoreCreateMutex();
    }

    SemaphoreHandle_t *scenarioMutexPtr = ScenarioMutexes;
    QueueHandle_t *sceneQueuePtr = sceneQueues;
    for (int i = 0; i < MAX_SCENES; i++, scenarioMutexPtr++, sceneQueuePtr++)
    {
        *scenarioMutexPtr = xSemaphoreCreateMutex();
        *sceneQueuePtr = xQueueCreate(MAX_OPERATIONS, sizeof(const char *));
    }

    SendSceneQueues();

    xTaskCreate(uartTask, "UARTTask", 10000, NULL, 1, NULL);
}
