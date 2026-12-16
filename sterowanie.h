#pragma once

struct StanWejscia {
    bool lewo = false;
    bool prawo = false;
};

class Sterowanie {
public:
    StanWejscia odczytaj() const;
};