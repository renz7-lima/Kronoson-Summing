#include "PluginProcessor.h"
#include "PluginEditor.h"

KronosonSummingAudioProcessor::KronosonSummingAudioProcessor()
    : AudioProcessor (BusesProperties()
                     .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                     .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "Parameters", createParameterLayout())
{
    oversampling = std::make_unique<juce::dsp::Oversampling<float>> (2, 2, juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR);
    initPresets();
}

void KronosonSummingAudioProcessor::initPresets()
{
    presets = {
        // --- MASTER BUS ---
        { "MASTER BUS",     "01. Init Console Bus",        0, 0.25f, 0.30f, 0.15f, 1.00f, true },
        { "MASTER BUS",     "02. Warm Iron Mastering",     0, 0.45f, 0.35f, 0.25f, 1.00f, true },
        { "MASTER BUS",     "03. Hybrid Air Wide Master",  2, 0.35f, 0.50f, 0.10f, 1.00f, true },

        // --- RAP / TRAP MIX ---
        { "RAP / TRAP",     "04. Heavy 808 & Trap Glue",   1, 0.60f, 0.40f, 0.20f, 1.00f, true },
        { "RAP / TRAP",     "05. Boom Bap Copper Console", 0, 0.65f, 0.45f, 0.55f, 1.00f, true },

        // --- R&B / VOCAL BUS ---
        { "R&B / VOCAL",    "06. Silky R&B Vocal Bus",     0, 0.50f, 0.35f, 0.40f, 1.00f, true },
        { "R&B / VOCAL",    "07. Modern Crisp Pop/R&B",    2, 0.40f, 0.45f, 0.15f, 1.00f, true },

        // --- DRUM & BASS BUS ---
        { "DRUM & BASS",    "08. Discrete Drum Bus Punch", 1, 0.70f, 0.30f, 0.25f, 1.00f, true },
        { "DRUM & BASS",    "09. Sub & 808 Iron Weight",   0, 0.75f, 0.20f, 0.35f, 1.00f, true }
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
    oversampling->initProcessing (samplesPerBlock);

    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = samplesPerBlock;
    spec.numChannels = getTotalNumOutputChannels();

    cableLowPass.prepare (spec);
    cableLowPass.reset();

    topologyToneFilter.prepare (spec);
    topologyToneFilter.reset();

    // Filtro inductivo de diafonía (los agudos y medios-altos se filtran entre pistas adyacentes)
    auto xtalkCoeffs = juce::dsp::IIR::Coefficients<float>::makeBandPass (sampleRate, 2400.0f, 0.65f);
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

    if (numChannels < 2)
        return;

    // Medir entrada L/R
    float inL = buffer.getRMSLevel (0, 0, numSamples);
    float inR = buffer.getRMSLevel (1, 0, numSamples);
    inputDbL.store (juce::Decibels::gainToDecibels (inL, -60.0f));
    inputDbR.store (juce::Decibels::gainToDecibels (inR, -60.0f));

    bool isBypassed = *apvts.getRawParameterValue ("BYPASS") > 0.5f;
    if (isBypassed)
    {
        outputDbL.store (inputDbL.load());
        outputDbR.store (inputDbR.load());
        harmonicFlux.store (0.0f);
        return;
    }

    int topologyIdx = static_cast<int> (*apvts.getRawParameterValue ("TOPOLOGY"));
    float drive     = *apvts.getRawParameterValue ("DRIVE");
    float crosstalk = *apvts.getRawParameterValue ("CROSSTALK");
    float cable     = *apvts.getRawParameterValue ("CABLE");
    float output    = *apvts.getRawParameterValue ("OUTPUT");
    bool isAutoGain = *apvts.getRawParameterValue ("AUTO_GAIN") > 0.5f;

    double sr = getSampleRate();

    // 1. Capacitancia de cableado interno (28 kHz en cable corto -> 14.5 kHz en mazo largo de cobre)
    float cableCutoff = juce::jmap (cable, 28000.0f, 14500.0f);
    *cableLowPass.state = *juce::dsp::IIR::Coefficients<float>::makeLowPass (sr, cableCutoff, 0.68f);

    // 2. Curva acústica pasiva de cada topología (sin comprimir)
    if (topologyIdx == 0)
    {
        // IRON CLASS-A (Neve 5315): Peso magnético en 55 Hz y suavizado sutil en agudos
        *topologyToneFilter.state = *juce::dsp::IIR::Coefficients<float>::makeLowShelf (sr, 55.0f, 0.7f, 1.0f + drive * 0.14f);
    }
    else if (topologyIdx == 1)
    {
        // DISCRETE PUNCH (API 2520): Presencia frontal en medios-altos (1.8 kHz)
        *topologyToneFilter.state = *juce::dsp::IIR::Coefficients<float>::makePeakFilter (sr, 1800.0f, 0.8f, 1.0f + drive * 0.10f);
    }
    else
    {
        // HYBRID AIR (SSL 4000): Aire sedoso en 12 kHz
        *topologyToneFilter.state = *juce::dsp::IIR::Coefficients<float>::makeHighShelf (sr, 12000.0f, 0.7f, 1.0f + drive * 0.12f);
    }

    juce::dsp::AudioBlock<float> block (buffer);
    juce::dsp::ProcessContextReplacing<float> context (block);

    cableLowPass.process (context);
    topologyToneFilter.process (context);

    // 3. Diafonía física inductiva entre canales L y R + Tolerancias asimétricas de componentes
    auto* dataL = buffer.getWritePointer (0);
    auto* dataR = buffer.getWritePointer (1);
    float xtalkAmount = crosstalk * 0.085f; // Calibrado para anchura 3D real sin perder centro mono

    for (int i = 0; i < numSamples; ++i)
    {
        float l = dataL[i] * leftDriftGain;
        float r = dataR[i] * rightDriftGain;

        // Filtración inductiva cruzada con inversión de fase sutil en agudos (crea profundidad 3D)
        float leakFromR = crosstalkBandPassR.processSample (r) * xtalkAmount;
        float leakFromL = crosstalkBandPassL.processSample (l) * xtalkAmount;

        dataL[i] = l - leakFromR + (r * crosstalk * 0.015f);
        dataR[i] = r - leakFromL + (l * crosstalk * 0.015f);
    }

    // 4. Etapa no lineal de transformadores / Op-Amps discretos (Oversampling 4x, cero compresión)
    float preDriveGain = 1.0f + drive * 2.2f;
    auto osBlock = oversampling->processSamplesUp (block);

    for (size_t ch = 0; ch < osBlock.getNumChannels(); ++ch)
    {
        auto* osData = osBlock.getChannelPointer (ch);
        for (size_t i = 0; i < osBlock.getNumSamples(); ++i)
        {
            float x = osData[i] * preDriveGain;

            if (topologyIdx == 0)
            {
                // IRON CLASS-A: Armónicos pares cálidos (asimetría de transformador Marinair)
                float asym = x + 0.11f * (x * x);
                osData[i] = std::tanh (asym);
            }
            else if (topologyIdx == 1)
            {
                // DISCRETE PUNCH: Armónicos impares + cruce rápido (Op-Amp 2520)
                osData[i] = x - 0.14f * (x * x * x) / (1.0f + 0.5f * x * x);
                osData[i] = std::tanh (osData[i]);
            }
            else
            {
                // HYBRID AIR: Linealidad extendida con saturación ultrasuave de alto headroom
                osData[i] = x / std::sqrt (1.0f + 0.45f * x * x);
            }
        }
    }
    oversampling->processSamplesDown (block);

    // 5. Auto-Gain y volumen de salida
    float autoComp = isAutoGain ? (1.0f / std::pow (preDriveGain, 0.72f)) : 1.0f;
    buffer.applyGain (autoComp * output);

    // 6. Medir salida L/R y flujo armónico para los LEDs del panel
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
