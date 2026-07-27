#pragma once

#include "stddef.h"
#include <cstdint>
#include <TaskSchedulerDeclarations.h>


class LoRaTransmitClass {

public:
        LoRaTransmitClass();
        void init(Scheduler& scheduler);
        void sendData(const uint8_t* data, size_t length);

private:
        void loop();
        Task _loopTask;

};

extern LoRaTransmitClass LoRaTransmit;
