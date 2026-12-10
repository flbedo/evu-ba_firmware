#include "encoder.h"
#include "math-utils.h"
#include "bmcu_qe.h"
#include "bmcu_gpio.h"
#include "bmcu_cru.h"
#include "bmcu_def.h"

static constexpr int32_t COUNTS_PER_REV = 2500 * 4;

static const int8_t QUAD_TABLE[16] = {
     0, +1, -1,  0,
    -1,  0,  0, +1,
    +1,  0,  0, -1,
     0, -1, +1,  0
};

Encoder::Encoder() = default;

void Encoder::init(BoardPin pinA, BoardPin pinB, BoardPin pinZ, bool useHardwareQE) {
    pinA_ = pinA;
    pinB_ = pinB;
    pinZ_ = pinZ;
    hardwareMode_ = useHardwareQE;
    useIndex_ = (pinZ.pin_mask != 0);

    resetState();

    if (hardwareMode_) {
        initHardware();
        lastRawCount_ = QE_GetCounter(QE2);
    } else {
        initSoftware();
    }
}

void Encoder::resetState() {
    softPosition_ = 0;
    lastPositionForVel_ = 0;
    lastVelocityRpm_ = 0.0f;
    lastQuadState_ = 0;
    lastRawCount_ = 0;
}

void Encoder::initHardware() {
    enableHardwareClock();
    configureHardwarePins();
    configureQE();
    startQE();
}

void Encoder::enableHardwareClock() {
    // Включаем тактирование QE2 (связан с PWMA2)
    CRU_APB2_EnableClock(CRU_APB2_PERIPH_PWMA2);

    // Включаем тактирование GPIO портов энкодера
    switch (pinA_.port) {
        case CRU_PORT_A: CRU_APB0_EnableClock(CRU_APB0_PERIPH_GPIO0); break;
        case CRU_PORT_B: CRU_APB1_EnableClock(CRU_APB1_PERIPH_GPIO1); break;
        case CRU_PORT_C: CRU_APB2_EnableClock(CRU_APB2_PERIPH_GPIO2); break;
    }
}

void Encoder::configureHardwarePins() {
    CRU_PIN_InitStruct_TypeDef pinCfg;
    CRU_PIN_StructInit(&pinCfg);

    pinCfg.Pull = CRU_PIN_PULL_NO;
    pinCfg.InputCtrl = ENABLE;
    pinCfg.DriveStrength = CRU_PIN_DRIVE_STRENGTH_0;
    pinCfg.Alternate = CRU_PIN_AF_2; // AF2 = PWMA2_QA / QB / INDX для QE2

    // QA
    pinCfg.Port = pinA_.port;
    pinCfg.Pin = pinA_.pin_mask;
    CRU_PIN_Init(&pinCfg);

    // QB
    pinCfg.Port = pinB_.port;
    pinCfg.Pin = pinB_.pin_mask;
    CRU_PIN_Init(&pinCfg);

    // INDEX
    if (useIndex_) {
        pinCfg.Port = pinZ_.port;
        pinCfg.Pin = pinZ_.pin_mask;
        CRU_PIN_Init(&pinCfg);
    }
}

void Encoder::configureQE() {
    QE_InitStruct_TypeDef qeCfg;
    QE_StructInit(&qeCfg);

    qeCfg.CountMode = QE_COUNTMODE_QUADRATURE;
    qeCfg.TurnMode = QE_TURNMODE_MULTITURN;
    qeCfg.InitMode = QE_INITMODE_RESET;
    qeCfg.InitCount = 0;
    qeCfg.MaxCount = 0xFFFF;

    qeCfg.QAPolarity = QE_POLARITY_NONINVERTED;
    qeCfg.QBPolarity = QE_POLARITY_NONINVERTED;
    qeCfg.INDXPolarity = QE_POLARITY_NONINVERTED;

    qeCfg.QAFilterCtrl = ENABLE;
    qeCfg.QAFilter = QE_FILTER_FDIV1_N2;
    qeCfg.QBFilterCtrl = ENABLE;
    qeCfg.QBFilter = QE_FILTER_FDIV1_N2;
    qeCfg.INDXFilterCtrl = DISABLE;

    qeCfg.InputSwap = DISABLE;

    QE_Init(QE2, &qeCfg);
}

void Encoder::startQE() {
    QE_SetCounter(QE2, 0);
    QE_Enable(QE2);
}

void Encoder::initSoftware() {
    if (pinA_.port != pinB_.port) return;

    GPIO_TypeDef* port = nullptr;
    if (pinA_.port == CRU_PORT_A) port = GPIO0;
    else if (pinA_.port == CRU_PORT_B) port = GPIO1;
    else port = GPIO2;

    portA_ = port;
    portB_ = port;

    GPIO_SetPinMode(port, pinA_.pin_mask | pinB_.pin_mask, GPIO_MODE_INPUT);
    CRU_SetPinPull(pinA_.port, pinA_.pin_mask | pinB_.pin_mask, CRU_PIN_PULL_UP);

    // TODO: Настройка прерываний EXTI (по обоим фронтам)

    lastQuadState_ = (GPIO_IsInputPinSet(port, pinA_.pin_mask) ? 1 : 0) | (GPIO_IsInputPinSet(port, pinB_.pin_mask) ? 2 : 0);
}

void Encoder::update(float dt_ms) {
    int32_t currentPos = 0;

    if (hardwareMode_) {
        uint16_t raw = QE_GetCounter(QE2);
        int32_t delta = getDelta16(raw, lastRawCount_);
        softPosition_ += delta;
        lastRawCount_ = raw;
        currentPos = softPosition_;
    } else {
        currentPos = softPosition_;
    }

    updateVelocity(currentPos, dt_ms);
}

void Encoder::updateVelocity(int32_t currentPos, float dt_ms) {
    if (dt_ms <= 0.0f) return;

    int32_t delta_ticks = currentPos - lastPositionForVel_;
    lastVelocityRpm_ = ticksToRpm(delta_ticks, COUNTS_PER_REV, dt_ms);
    lastPositionForVel_ = currentPos;
}

int32_t Encoder::getRawPosition() {
    return softPosition_;
}

void Encoder::resetPosition() {
    softPosition_ = 0;
    lastPositionForVel_ = 0;
    lastVelocityRpm_ = 0.0f;

    if (hardwareMode_) {
        QE_SetCounter(QE2, 0);
        lastRawCount_ = 0;
    } else {
        lastQuadState_ = 0;
    }
}

float Encoder::getVelocity() {
    return lastVelocityRpm_;
}

void Encoder::onQuadEdge(uint8_t a_level, uint8_t b_level) {
    if (hardwareMode_) return;

    uint8_t curr = (a_level & 1u) | ((b_level & 1u) << 1);
    int8_t delta = QUAD_TABLE[(lastQuadState_ << 2) | curr];
    softPosition_ += delta;
    lastQuadState_ = curr;
}