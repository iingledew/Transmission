#pragma once

#include <vector>

// ========================================================= Oscillator
class Oscillator
{
public:    
    Oscillator() : phase{},
		   phase_shift{},
		   phase_inc(0),
		   freq(0),
		   oofs(0)
	{
	}
    
    void set_frequency(float new_freq);
    void set_sample_rate(float new_sample_rate);
    void set_phase_shift(float new_phase_shift, int channel);
    float get_frequency();
    float get_phase_shift(int channel);
    
    void step(int channel);
    // void step_back(int channel);
    virtual float get_value(int channel) { return 0.f; }
    float step_and_get_value(int channel);
    float peek_next_value(int channel);

    float phase[2]; // have a look at protected stuff
    float phase_shift[2];
    float freq;
    float phase_inc;
    float oofs; // 1 / sample_rate
};

// ========================================================= Wavetable Oscillator
class WavetableOsc : public Oscillator
{
public:
    WavetableOsc()
	{
	    Oscillator::Oscillator();
	}
    
    void fill_wavetable(float* table, size_t size);
    float get_value(int channel) override;
    
private:
    std::vector<float> wavetable;
    int wavetable_size;
};

