// Empty implementation translation unit for LoraConfig.
#include "LoraConfig.h"
#include "LittleFS.h"
#include "Utils.h"

JsonDocument doc;

void LoraConfigClass::loadConfig()
{
    File f = LittleFS.open("/config-lora.json", "r", false);
    Utils::skipBom(f);


    // Deserialize the JSON document
    const DeserializationError error = deserializeJson(doc, f);
    if (error) {
        ESP_LOGW(TAG, "Failed to read file, using default configuration");
    }

    if (!Utils::checkJsonAlloc(doc, __FUNCTION__, __LINE__)) {
        return;
    }

    _loraParams = doc["loraParams"];
};

long LoraConfigClass::getFrequency() const
{
    return _loraParams["frequency"] | _frequency;
}

bool LoraConfigClass::getSpreadingFactor(int& sf) const
{
    if (_loraParams["spreadingFactor"]) {
        sf = _loraParams["spreadingFactor"].as<int>();
        return true;
    }
    return false;
}

bool LoraConfigClass::getSignalBandwidth(int& bw) const
{
    if (_loraParams["signalBandwidth"]) {
        bw = _loraParams["signalBandwidth"].as<int>();
        return true;
    }
    return false;
}

bool LoraConfigClass::getCodingRate(int& cr) const
{
    if (_loraParams["codingRate"]) {
        cr = _loraParams["codingRate"].as<int>();
        return true;
    }
    return false;
}

bool LoraConfigClass::getPreambleLength(int& pl) const
{
    if (_loraParams["preambleLength"]) {
        pl = _loraParams["preambleLength"].as<int>();
        return true;
    }
    return false;
}

bool LoraConfigClass::getEnableCrc(bool& enableCrc) const
{
    if (_loraParams["enableCrc"]) {
        enableCrc = _loraParams["enableCrc"].as<bool>();
        return true;
    }
    return false;
}

bool LoraConfigClass::getTxPower(int& txPower) const
{
    if (_loraParams["txPower"]) {
        txPower = _loraParams["txPower"].as<int>();
        return true;
    }
    return false;
}

bool LoraConfigClass::getSyncWord(int& syncWord) const
{
    if (_loraParams["syncWord"]) {
        syncWord = _loraParams["syncWord"].as<int>();
        return true;
    }
    return false;
}

LoraConfigClass LoraConfig;
