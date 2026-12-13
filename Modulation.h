#pragma once

#include "Oscillator.h"

namespace Modulation
{
    float am(float car, float mod, float amnt);
    float am(Oscillator* car, int channel, float mod, float amnt);
    
    float fm(Oscillator* car, int channel, float mod, float amnt);
}
