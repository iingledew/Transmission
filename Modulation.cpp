#include "Modulation.h"

#include <cmath>

float Modulation::am(float car, float mod, float amnt)
{
    return car * (1 + (mod * amnt));
}

float Modulation::am(Oscillator* car, int channel, float mod, float amnt)
{
    float osc_val = car->step_and_get_value(channel);
    return Modulation::am(osc_val, mod, amnt);			       
}

float Modulation::fm(Oscillator* car, int channel, float mod, float amnt) // seperate funcs for carrier supressed and unsupressed
{
    float freq = car->get_frequency();
    
    float base_freq_val = car->peek_next_value(channel);
    
    car->set_frequency(std::abs(car->freq + (amnt * mod * 2000)));
    float out = car->step_and_get_value(channel);

    // float subtract = std::fabsf(out - base_freq_val);
    // float add = std::fabsf(out + base_freq_val);
    // out = (subtract < add) ? out - base_freq_val : base_freq_val + out;
    out -= base_freq_val; // this method has more carrier but less clickiness
    
    car->set_frequency(freq);
    
    return out;
}

