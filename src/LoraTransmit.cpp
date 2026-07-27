#include "LoRATransmit.h"
#include <LoRa.h>
#include "Hoymiles.h"
#include <esp_log.h>

#undef TAG
static const char* TAG = "hoymiles";

void LoRaTransmitClass::sendData(const uint8_t* data, size_t length) {
    // Send data using LoRa
    LoRa.beginPacket();
    LoRa.write(data, length);
    LoRa.endPacket();
}

LoRaTransmitClass::LoRaTransmitClass()
    : _loopTask(TASK_IMMEDIATE, TASK_FOREVER, std::bind(&LoRaTransmitClass::loop, this))
{
}

void LoRaTransmitClass::init(Scheduler& scheduler)
{
    scheduler.addTask(_loopTask);
    _loopTask.setInterval(5000); // Set the interval to 5 seconds
    _loopTask.enable();

}

void LoRaTransmitClass::loop()
{
    static uint32_t statisticsLastUpdate = 0;
    static uint32_t loRaSeqNr = 0;

    ESP_LOGI(TAG, "LoRaTransmitClass::loop()");

    auto inv = Hoymiles.getInverterByPos(0);
    if (inv != nullptr && inv->getRadio()->isInitialized() && inv->Statistics()->getLastUpdateFromInternal() != statisticsLastUpdate) {
        statisticsLastUpdate = inv->Statistics()->getLastUpdateFromInternal();

        // Get the updated statistics data from the inverter
        uint8_t data [128] = {0};
        *((uint32_t *) data) = ++loRaSeqNr;
        size_t length = inv->Statistics()->getPayload(data + sizeof(uint32_t), sizeof(data) - sizeof(uint32_t));

        ESP_LOGI(TAG, "LoRaTransmitClass::loop() - Sending statistics data (length: %zu, seqNr: %u)", length, loRaSeqNr);

        // Send the data via LoRa
        sendData(data, length + sizeof(uint32_t));
    }
}

LoRaTransmitClass LoRaTransmit;
