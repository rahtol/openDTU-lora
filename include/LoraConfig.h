#pragma once

#include <ArduinoJson.h>

class LoraConfigClass {
    public:
        LoraConfigClass() = default;

        void loadConfig();

        long getFrequency() const;
        bool getSpreadingFactor(int& sf) const;
        bool getSignalBandwidth(int& bw) const;
        bool getCodingRate(int& cr) const;
        bool getPreambleLength(int& pl) const;
        bool getEnableCrc(bool& enableCrc) const;
        bool getTxPower(int& txPower) const;
        bool getSyncWord(int& syncWord) const;

    private:
        JsonObject _loraParams;

        long _frequency = 433E6; // Default frequency
        int _spreadingFactor = 7; // Default spreading factor
        int _bandwidth = 125E3; // Default bandwidth
        int _codingRate = 5; // Default coding rate
        int _preambleLength = 8; // Default preamble length
        bool _enableCrc = true; // Default CRC enabled
        int _txPower = 15; // Default TX power
        int _syncWord = 0x12; // Default sync word
};

extern LoraConfigClass LoraConfig;
