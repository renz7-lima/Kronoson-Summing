#pragma once
#include "PluginProcessor.h"

class WeissSilverLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                           float sliderPos, const float rotaryStartAngle,
                           const float rotaryEndAngle, juce::Slider& slider) override;

    void drawToggleButton (juce::Graphics& g, juce::ToggleButton& button,
                           bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown) override;
};

class KronosonSummingAudioProcessorEditor : public juce::AudioProcessorEditor,
                                            private juce::Timer
{
public:
    KronosonSummingAudioProcessorEditor (KronosonSummingAudioProcessor&);
    ~KronosonSummingAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void paintOverChildren (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void generateSilverTexture (int width, int height);
    void showPresetMenu();
    void drawInternalWiringOverlay (juce::Graphics& g, float scale);

    KronosonSummingAudioProcessor& audioProcessor;
    WeissSilverLookAndFeel silverLookAndFeel;
    juce::Image cachedSilverPanel;

    // Estado visual
    bool showWiringView = false;
    float smoothInL = -60.0f, smoothInR = -60.0f;
    float smoothOutL = -60.0f, smoothOutR = -60.0f;
    float smoothFlux = 0.0f;
    float pulsePhase = 0.0f;

    // Navegador de Presets por Categorías
    juce::TextButton prevPresetBtn { "<" };
    juce::TextButton nextPresetBtn { ">" };
    juce::TextButton presetMenuBtn { "01. Init Console Bus" };

    // Botón de Inspección de Cableado Interno
    juce::TextButton wiringToggleBtn { "WIRING" };

    // 3 Botones de Topología de Circuito (Mutuamente excluyentes)
    juce::ToggleButton ironBtn     { "IRON CLASS-A" };
    juce::ToggleButton discreteBtn { "DISCRETE PUNCH" };
    juce::ToggleButton hybridBtn   { "HYBRID AIR" };

    // 4 Perillas estilo Weiss
    juce::Slider driveSlider;
    juce::Slider crosstalkSlider;
    juce::Slider cableSlider;
    juce::Slider outputSlider;

    // Botones de utilidad
    juce::ToggleButton autoGainBtn   { "AUTO-GAIN" };
    juce::ToggleButton masterLinkBtn { "MASTER LINK" };
    juce::ToggleButton bypassBtn     { "BYPASS" };

    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;

    std::unique_ptr<SliderAttachment> driveAtt, crosstalkAtt, cableAtt, outputAtt;
    std::unique_ptr<ButtonAttachment> autoGainAtt, masterLinkAtt, bypassAtt;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (KronosonSummingAudioProcessorEditor)
};
