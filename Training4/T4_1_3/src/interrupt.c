/*************************************************************************************************************
 *
 * DPT Inc. New Employee Training
 * T4-1-3 : Parallel processing
 * (1) Display the number of times pressing the pushSW0 to LED0:LED1
 * (2) Control sequential lighting of LED to LED2:LED3
 *
 *************************************************************************************************************/

#include "misc.h"
#include "interrupt.h"

// ==== declare file static variable
static uint16_t pushSw;              // valid data of pushSWs
static unsigned int counter1ms;      // standard 1ms timer


/*************************************************************************************************************
 *
 * Name:        InterruptInit
 *
 * Synopsis:    void InterruptInit(void)
 *
 * Function:    Initialize interrupt of SysTick as a 1ms interval timer
 *
 *************************************************************************************************************/

void InterruptInit(void)
{
    if (SysTick_Config(SystemCoreClock / 1000))
    {
        while (1)
        {
            ;
        }
    }
}


/*************************************************************************************************************
 *
 * Name:        SysTick_Handler
 *
 * Synopsis:    void SysTick_Handler(void)
 *
 * Function:    Take measures against bouncing
 *
 *************************************************************************************************************/

void SysTick_Handler(void)
{
    static uint16_t bufCurrent;       // current status data
    static uint16_t bufPrev;          // previous status data
    static int counterGet = 0;        // counter for counting match times

    // 1. Increment the standard 1ms timer
    counter1ms++;

    // 2. Input SW port every 1ms
    bufCurrent = inp(SW);

    // 3. Wait TIMES_GET times match
    if (bufCurrent == bufPrev)
    {
        counterGet++;

        if (counterGet >= TIMES_GET)
        {
            // Reset counterGet
            counterGet = 0;

            // Update valid data of pushSWs
            pushSw = bufCurrent;
        }
    }
    else
    {
        // Reset counterGet
        counterGet = 0;
    }

    // Update bufPrev by bufCurrent
    bufPrev = bufCurrent;
}


/*************************************************************************************************************
 *
 * Name:        InterruptGetCounter1ms
 *
 * Synopsis:    unsigned int InterruptGetCounter1ms(void)
 *
 * Return:      standard 1ms timer value
 *
 *************************************************************************************************************/

unsigned int InterruptGetCounter1ms(void)
{
    return counter1ms;
}


/*************************************************************************************************************
 *
 * Name:        InterruptGetSw
 *
 * Synopsis:    uint16_t InterruptGetSw(void)
 *
 * Return:      pushSWs value
 *
 *************************************************************************************************************/

uint16_t InterruptGetSw(void)
{
    return pushSw;
}
