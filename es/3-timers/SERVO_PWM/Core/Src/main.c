#include "stm32f3xx.h"

void SystemClock_Config(void);
//void TIM4_PWM_Init(void);
void led_init();
void TIM3_init_PWM();



int main(void) {

    HAL_Init();
    SystemClock_Config();

    led_init();
    TIM3_init_PWM();

    TIM3->CR1 |= TIM_CR1_CEN;

    while (1) {

        TIM3->CCR1 = 47;
        HAL_Delay(1000);

       TIM3->CCR1 = 161;
        HAL_Delay(1000);

       TIM3->CCR1 = 280;
        HAL_Delay(1000);

        TIM3->CCR1 = 161;
        HAL_Delay(1000);
    }
}

void SystemClock_Config(void) {
    // Configure system clock
    // This function is specific to your system and is not included here
}
void led_init()
{
    //enable peripheral
    RCC->AHBENR |= RCC_AHBENR_GPIOBEN;
    //set mode to alternate function (0b10)
    GPIOB->MODER &= ~(0b11 << GPIO_MODER_MODER4_Pos);
    GPIOB->MODER |= (0b10 << GPIO_MODER_MODER4_Pos);
    //clear register to select push pull
    GPIOA->OTYPER &= ~(GPIO_OTYPER_OT_3);
    //set alternate function AF1 connected to pin PA3
    GPIOB->AFR[0] &=  ~GPIO_AFRL_AFRL4;
    GPIOB->AFR[0] |= (0b0010 << GPIO_AFRL_AFRL4_Pos);
}

void TIM3_init_PWM()
{
    // Enable TIM2 clock
    RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;

    TIM3->CCMR1 &= ~(TIM_CCMR1_OC1M); // Clear OC1M bits
    TIM3->CCMR1 |= (TIM_CCMR1_OC1M_1 | TIM_CCMR1_OC1M_2); // PWM mode 1
    TIM3->CCER |= TIM_CCER_CC1E; // Enable output for TIM4 Channel 1

    // Set prescaler and auto-reload value for desired PWM frequency
    TIM3->PSC = 3999; // Prescaler value
    TIM3->ARR = 17999; // Auto-reload value
   // TIM2->CCR4 = 3000;
        //reset counter
    TIM2->CNT = 0;
    TIM2->EGR |= TIM_EGR_UG;
        //enable timer
        TIM2->CR1 = 0x1;

}


