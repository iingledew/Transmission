#include "Oscillator.h"

#include <cmath>

// ========================================================= Oscillator
void Oscillator::set_frequency(float new_freq)
{
    freq = new_freq;
    phase_inc = freq * oofs;
}

void Oscillator::set_sample_rate(float new_sample_rate)
{
    oofs = 1 / new_sample_rate;
    phase_inc = freq * oofs;
}

void Oscillator::set_phase_shift(float new_phase_shift, int channel)
{
    phase[channel] -= phase_shift[channel];
    phase[channel] += new_phase_shift;
    phase[channel] -= (phase[channel] > 1) * ((int)phase[channel]) +
	              (phase[channel] < 0) * ((int)phase[channel] - 1);		
    phase_shift[channel] = new_phase_shift;
}

float Oscillator::get_frequency()
{
    return freq;
}

float Oscillator::get_phase_shift(int channel)
{
    return phase_shift[channel];
}

void Oscillator::step(int channel)
{
    phase[channel] += phase_inc;
    phase[channel] -= (int)phase[channel];
}

// void Oscillator::step_back(int channel)
// {
//     phase[channel] -= phase_inc;
//     phase[channel] -= (int(phase[channel]) - 1) * (phase[channel] < 0);
// }

float Oscillator::step_and_get_value(int channel)
{
    step(channel);
    return get_value(channel);
}

float Oscillator::peek_next_value(int channel)
{
    float start_phase = phase[channel];
    float out = step_and_get_value(channel);
    phase[channel] = start_phase;
    return out;
}

// ========================================================= Wavetable Oscillator
float WavetableOsc::get_value(int channel)
{
    float pos = phase[channel] * (float)wavetable_size;
    int posL = (int)pos;
    int posU = (posL + 1) % wavetable_size;
    float frac = pos - (float)posL;

    float sampleL = wavetable[posL];
    float sampleU = wavetable[posU];
    
    float val = sampleL + (sampleU - sampleL) * frac;

    return val;
}

void WavetableOsc::fill_wavetable(float* table, size_t size)
{
    wavetable_size = size;
    wavetable.resize(wavetable_size);

    for (int s = 0; s < wavetable_size; s++)
    {
     	wavetable[s] = table[s];
    }
}


