#include "PluginProcessor.h"
#include "PluginEditor.h"

KronosonSummingAudioProcessor::KronosonSummingAudioProcessor()
    : AudioProcessor (BusesProperties()
                     .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                     .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "Parameters", createParameterLayout())
{
    initPresets();
}

void KronosonSummingAudioProcessor::initPresets()
{
    presets = {
        { "MASTER BUS",     "01. Init Console Bus",        0, 0.25f, 0.30f, 0.15f, 1.00f, true },
        { "MASTER BUS",     "02. Warm Iron Mastering",     0, 0.50f, 0.35f, 0.25f, 1.00f, true },
        { "MASTER BUS",     "03. Hybrid Air Wide Master",  2, 0.40f, 0.55f, 0.10f, 1.00f, true },
        { "RAP / TRAP",     "04. Heavy 808 & Trap Glue",   1, 0.65f, 0.45f, 0.20f, 1.00f, true },
        { "RAP / TRAP",     "05. Boom Bap Copper Console", 0, 0.70f, 0.50f, 0.55f, 1.00f, true },
        { "R&B / VOCAL",    "06. Silky R&B Vocal Bus",     0, 0.55f, 0.40f, 0.40f, 1.00f, true },
        { "R&B / VOCAL",    "07. Modern Crisp Pop/R&B",    2, 0.45f, 0.50f, 0.15f, 1.00f, true },
        { "DRUM & BASS",    "08. Discrete Drum Bus Punch", 1, 0.75f, 0.35f, 0.25f, 1.00f, true },
        { "DRUM & BASS",    "09. Sub & 808 Iron Weight",   0, 0.80f, 0.25f, 0.35f, 1.00f, true }
    };
}

void KronosonSummingAudioProcessor::loadPreset (int index)
{
    if (index < 0 || index >= (int) presets.size())
        return;

    currentPresetIndex = index;
    const auto& p = presets[index];

    auto setParam = [this](const juce::String& id, float normVal)
    {
        if (auto* param = apvts.getParameter (id))
            param->setValueNotifyingHost (normVal);
    };

    setParam ("TOPOLOGY",  p.topology / 2.0f);
    setParam ("DRIVE",     p.drive);
    setParam ("CROSSTALK", p.crosstalk);
    setParam ("CABLE",     p.cable);
    setParam ("OUTPUT",    p.output / 1.5f);
    setParam ("AUTO_GAIN", p.autoGain ? 1.0f : 0.0f);
    setParam ("BYPASS",    0.0f);
}

void KronosonSummingAudioProcessor::setCurrentProgram (int index) { loadPreset (index); }
const juce::String KronosonSummingAudioProcessor::getProgramName (int index)
{
    if (index >= 0 && index < (int) presets.size())
        return presets[index].category + " - " + presets[index].name;
    return {};
}

juce::AudioProcessorValueTreeState::ParameterLayout KronosonSummingAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    juce::StringArray topologies { "IRON CLASS-A", "DISCRETE PUNCH", "HYBRID AIR" };
    params.push_back (std::make_unique<juce::AudioParameterChoice> ("TOPOLOGY", "Circuit Topology", topologies, 0));

    params.push_back (std::make_unique<juce::AudioParameterFloat> ("DRIVE",     "Drive",     0.0f, 1.0f, 0.30f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> ("CROSSTALK", "Crosstalk", 0.0f, 1.0f, 0.35f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> ("CABLE",     "Cable",     0.0f, 1.0f, 0.20f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> ("OUTPUT",    "Output",    0.0f, 1.5f, 1.00f));

    params.push_back (std::make_unique<juce::AudioParameterBool> ("AUTO_GAIN",   "Auto Gain",   true));
    params.push_back (std::make_unique<juce::AudioParameterBool> ("MASTER_LINK", "Master Link", true));
    params.push_back (std::make_unique<juce::AudioParameterBool> ("BYPASS",      "Bypass",      false));

    return { params.begin(), params.end() };
}

void KronosonSummingAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = (juce::uint32) juce::jmax (samplesPerBlock, 4096);
    spec.numChannels = 2;

    cableLowPass.prepare (spec);
    cableLowPass.reset();

    topologyToneFilter.prepare (spec);
    topologyToneFilter.reset();

    auto xtalkCoeffs = juce::dsp::IIR::Coefficients<float>::makeBandPass (sampleRate, 2200.0f, 0.65f);
    crosstalkBandPassL.coefficients = xtalkCoeffs;
    crosstalkBandPassR.coefficients = xtalkCoeffs;
    crosstalkBandPassL.reset();
    crosstalkBandPassR.reset();
}

bool KronosonSummingAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void KronosonSummingAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    int numSamples  = buffer.getNumSamples();
    int numChannels = buffer.getNumChannels();

    if (numChannels < 2 || numSamples <= 0)
        return;

    float inL = buffer.getRMSLevel (0, 0, numSamples);
    float inR = buffer.getRMSLevel (1, 0, numSamples);
    inputDbL.store (juce::Decibels::gainToDecibels (inL, -60.0f));
    inputDbR.store (juce::Decibels::gainToDecibels (inR, -60.0f));

    // Si BYPASS está activo, dejar pasar el audio limpio sin alterar nada
    bool isBypassed = apvts.getRawParameterValue ("BYPASS")->load() > 0.5f;
    if (isBypassed)
    {
        outputDbL.store (inputDbL.load());
        outputDbR.store (inputDbR.load());
        harmonicFlux.store (0.0f);
        return;
    }

    int topologyIdx = static_cast<int> (apvts.getRawParameterValue ("TOPOLOGY")->load());
    float drive     = apvts.getRawParameterValue ("DRIVE")->load();
    float crosstalk = apvts.getRawParameterValue ("CROSSTALK")->load();
    float cable     = apvts.getRawParameterValue ("CABLE")->load();
    float output    = apvts.getRawParameterValue ("OUTPUT")->load();
    bool isAutoGain = apvts.getRawParameterValue ("AUTO_GAIN")->load() > 0.5f;

    double sr = getSampleRate();
    if (sr <= 0.0) sr = 44100.0;

    // 1. Capacitancia de cableado interno (22 kHz -> 5.5 kHz)
    float cableCutoff = juce::jmap (cable, 22000.0f, 5500.0f);
    *cableLowPass.state = *juce::dsp::IIR::Coefficients<float>::makeLowPass (sr, cableCutoff, 0.707f);

    // 2. Curva acústica pasiva de cada topología
    if (topologyIdx == 0)
        *topologyToneFilter.state = *juce::dsp::IIR::Coefficients<float>::makeLowShelf (sr, 65.0f, 0.7f, 1.0f + drive * 0.45f);
    else if (topologyIdx == 1)
        *topologyToneFilter.state = *juce::dsp::IIR::Coefficients<float>::makePeakFilter (sr, 1800.0f, 0.75f, 1.0f + drive * 0.38f);
    else
        *topologyToneFilter.state = *juce::dsp::IIR::Coefficients<float>::makeHighShelf (sr, 10000.0f, 0.7f, 1.0f + drive * 0.42f);

    juce::dsp::AudioBlock<float> block (buffer);
    juce::dsp::ProcessContextReplacing<float> context (block);

    cableLowPass.process (context);
    topologyToneFilter.process (context);

    // 3. Diafonía física L/R + Saturación no lineal de circuito
    auto* dataL = buffer.getWritePointer (0);
    auto* dataR = buffer.getWritePointer (1);

    float xtalkAmount  = crosstalk * 0.22f;
    float preDriveGain = 1.0f + drive * 4.5f;
    float autoComp     = isAutoGain ? (1.0f / std::pow (preDriveGain, 0.65f)) : 1.0f;
    float totalOutGain = autoComp * output;

    for (int i = 0; i < numSamples; ++i)
    {
        float l = dataL[i] * leftDriftGain;
        float r = dataR[i] * rightDriftGain;

        float leakFromR = crosstalkBandPassR.processSample (r) * xtalkAmount;
        float leakFromL = crosstalkBandPassL.processSample (l) * xtalkAmount;

        float sumL = (l - leakFromR + r * crosstalk * 0.04f) * preDriveGain;
        float sumR = (r - leakFromL + l * crosstalk * 0.04f) * preDriveGain;

        if (topologyIdx == 0)
        {
            sumL = std::tanh (sumL + 0.16f * (sumL * sumL));
            sumR = std::tanh (sumR + 0.16f * (sumR * sumR));
        }
        else if (topologyIdx == 1)
        {
            sumL = std::tanh (sumL - 0.15f * (sumL * sumL * sumL) / (1.0f + 0.5f * sumL * sumL));
            sumR = std::tanh (sumR - 0.15f * (sumR * sumR * sumR) / (1.0f + 0.5f * sumR * sumR));
        }
        else
        {
            sumL = sumL / std::sqrt (1.0f + 0.55f * sumL * sumL);
            sumR = sumR / std::sqrt (1.0f + 0.55f * sumR * sumR);
        }

        dataL[i] = sumL * totalOutGain;
        dataR[i] = sumR * totalOutGain;
    }

    float outL = buffer.getRMSLevel (0, 0, numSamples);
    float outR = buffer.getRMSLevel (1, 0, numSamples);
    outputDbL.store (juce::Decibels::gainToDecibels (outL, -60.0f));
    outputDbR.store (juce::Decibels::gainToDecibels (outR, -60.0f));

    float peakLevel = std::max (outL, outR);
    harmonicFlux.store (juce::jlimit (0.0f, 1.0f, peakLevel * (0.35f + drive * 1.4f)));
}

juce::AudioProcessorEditor* KronosonSummingAudioProcessor::createEditor()
{
    return new KronosonSummingAudioProcessorEditor (*this);
}

void KronosonSummingAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void KronosonSummingAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState != nullptr && xmlState->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new KronosonSummingAudioProcessor();
}
