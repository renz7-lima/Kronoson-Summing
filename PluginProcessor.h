#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

struct SummingPreset
{
    juce::String category;
    juce::String name;
    int topology;     // 0 = IRON CLASS-A, 1 = DISCRETE PUNCH, 2 = HYBRID AIR
    float drive;      // 0.0 .. 1.0
    float crosstalk;  // 0.0 .. 1.0
    float cable;      // 0.0 .. 1.0
    float output;     // 0.0 .. 1.5
    bool autoGain;
};

class KronosonSummingAudioProcessor : public juce::AudioProcessor
{
public:
    KronosonSummingAudioProcessor();
    ~KronosonSummingAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Kronoson Summing"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return (int) presets.size(); }
    int getCurrentProgram() override { return currentPresetIndex; }
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    const std::vector<SummingPreset>& getPresets() const { return presets; }
    void loadPreset (int index);

    // Lecturas atómicas en tiempo real para medidores LED estilo Weiss y animación de cables
    std::atomic<float> inputDbL     { -60.0f };
    std::atomic<float> inputDbR     { -60.0f };
    std::atomic<float> outputDbL    { -60.0f };
    std::atomic<float> outputDbR    { -60.0f };
    std::atomic<float> harmonicFlux { 0.0f };   // 0.0 a 1.0 (actividad de flujo magnético)

    juce::AudioProcessorValueTreeState apvts;

private:
    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    void initPresets();

    std::vector<SummingPreset> presets;
    int currentPresetIndex = 0;

    std::unique_ptr<juce::dsp::Oversampling<float>> oversampling;

    // Filtros físicos de topología y cableado
    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>> cableLowPass;
    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>> topologyToneFilter;
    juce::dsp::IIR::Filter<float> crosstalkBandPassL;
    juce::dsp::IIR::Filter<float> crosstalkBandPassR;

    // Tolerancias fijas asimétricas L vs R (Component Drift real de consola)
    float leftDriftGain  = 1.004f;
    float rightDriftGain = 0.996f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (KronosonSummingAudioProcessor)
};
