#include "limit-switch.h"
#include "bmcu_gpio.h"
#include "bmcu_cru.h"
#include "bmcu_def.h"

LimitSwitch::LimitSwitch() = default;

void LimitSwitch::init(BoardPin pin) {
    pin_ = pin;

    GPIO_TypeDef* port = nullptr;
    switch (pin_.port) {
        case CRU_PORT_A: 
            port = GPIO0; 
            CRU_APB0_EnableClock(CRU_APB0_PERIPH_GPIO0); 
            break;
        case CRU_PORT_B: 
            port = GPIO1; 
            CRU_APB1_EnableClock(CRU_APB1_PERIPH_GPIO1); 
            break;
        case CRU_PORT_C: 
            port = GPIO2; 
            CRU_APB2_EnableClock(CRU_APB2_PERIPH_GPIO2); 
            break;
        default: 
            return;
    }
    port_ = port;

    CRU_SetPinPull(pin_.port, pin_.pin_mask, CRU_PIN_PULL_UP);

    GPIO_SetPinMode(port, pin_.pin_mask, GPIO_MODE_INPUT);

    GPIO_SetPinDebounce(port, pin_.pin_mask, GPIO_IT_DEBOUNCE_ENABLE);
}

bool LimitSwitch::isTriggered() {
    if (port_ == nullptr) return false;

    GPIO_TypeDef* port = static_cast<GPIO_TypeDef*>(port_);
    return !GPIO_IsInputPinSet(port, pin_.pin_mask);
}