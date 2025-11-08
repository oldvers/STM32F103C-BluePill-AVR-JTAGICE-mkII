#include <stdio.h>

#include "types.h"
#include "gpio.h"
#include "log.h"
#include "uniquedevid.h"
#include "system.h"

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

#include "usb_device.h"

#include "board.h"
#include "gpio.h"

#include "system.h"
#include "spi.h"

#include "fifo.h"

/* -------------------------------------------------------------------------- */

void vLEDTask(void * pvParameters)
{
  GPIO_Init(GPIO_C, 13, GPIO_TYPE_OUT_OD_2MHZ, 0);

  while(1)
  {
    GPIO_Lo(GPIO_C, 13);
    //DBG_SetTextColorGreen();
    //printf("LED On\r\n");
    vTaskDelay(500);
    GPIO_Hi(GPIO_C, 13);
    //DBG_SetTextColorRed();
    //printf("LED Off\r\n");
    vTaskDelay(500);
  }
  //vTaskDelete(NULL);
}

/* -------------------------------------------------------------------------- */

void vJTAGICEmkIITask(void * pvParameters)
{
  LOG("JTAG ICE mkII Task Started\r\n");

  /* Init PB2 to OD Hi-Z - Switch-off 1k5 PullUp from USB D+ */
  GPIO_Init(GPIO_B, 2, GPIO_TYPE_OUT_OD_2MHZ, 0);
  GPIO_Hi(GPIO_B, 2);

  /* Delay */
  vTaskDelay(200);

  /* Init USB. Switch-on 1k5 PullUp to USB D+ - connect USB device */
  USBD_Init();
  GPIO_Lo(GPIO_B, 2);

  while(FW_TRUE)
  {
      vTaskDelay(5000);
  }
  //vTaskDelete(NULL);
}

/* -------------------------------------------------------------------------- */

int main(void)
{
  LOG_Init();
  LOG_ClearScreen();
  LOG_SetDefaultColors();

  LOG("STM32F103C8 Started!\r\n");
  LOG("ID0         = 0x%04X\r\n", UDID_0);
  LOG("ID1         = 0x%04X\r\n", UDID_1);
  LOG("ID2         = 0x%08X\r\n", UDID_2);
  LOG("ID2         = 0x%08X\r\n", UDID_3);
  LOG("Memory Size = %d kB\r\n", FLASH_SIZE);
  LOG("CPU clock   = %d Hz\r\n", CPUClock);
  LOG("AHB clock   = %d Hz\r\n", AHBClock);
  LOG("APB1 clock  = %d Hz\r\n", APB1Clock);
  LOG("APB2 clock  = %d Hz\r\n", APB2Clock);

  xTaskCreate
  (
    vLEDTask,
    "LEDTask",
    configMINIMAL_STACK_SIZE,
    NULL,
    tskIDLE_PRIORITY + 1,
    NULL
  );

  xTaskCreate
  (
    vJTAGICEmkIITask,
    "ICEMKII",
    configMINIMAL_STACK_SIZE,
    NULL,
    tskIDLE_PRIORITY + 1,
    NULL
  );

  vTaskStartScheduler();

  while (FW_TRUE) {};
}

/* -------------------------------------------------------------------------- */

void on_error(void)
{
  while (FW_TRUE) {};
}

/* -------------------------------------------------------------------------- */
