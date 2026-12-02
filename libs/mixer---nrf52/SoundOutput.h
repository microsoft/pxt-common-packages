#include "NRF52PWM.h"
#include "Synthesizer.h"
#include "Mixer.h"

namespace jacdac {
void setJackRouterOutput(int output);
}

class SoundOutput {
  public:
    NRF52PWM dac;

    SoundOutput(DataSource &data) : dac(NRF_PWM1, data, 40000) {
        dac.disable();
        dac.setDecoderMode(PWM_DECODER_LOAD_Common);
        dac.setStreamingMode(true, false);
        dac.connectPin(*LOOKUP_PIN(JACK_SND), 0);
        dac.enable();
        jacdac::setJackRouterOutput(-1);
    }

    void setOutput(int output) { jacdac::setJackRouterOutput(output); }
};
