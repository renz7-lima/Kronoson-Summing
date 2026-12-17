#include "PluginEditor.h"

// ==============================================================================
// ESTILO VISUAL QUIRÚRGICO BLANCO PLATEADO (WEISS / BRAUN / KRONOSON)
// ==============================================================================
void WeissSilverLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                               float sliderPos, const float rotaryStartAngle,
                                               const float rotaryEndAngle, juce::Slider&)
{
    auto bounds = juce::Rectangle<float> ((float) x, (float) y, (float) width, (float) height).reduced (width * 0.12f);
    auto radius = juce::jmin (bounds.getWidth(), bounds.getHeight()) / 2.0f;
    auto centre = bounds.getCentre();
    auto angle  = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    // 1. Puntos de escala minimalistas alrededor de la perilla
    g.setColour (juce::Colour (0xff4a4e52));
    for (int i = 0; i <= 10; ++i)
    {
        float tickAngle = rotaryStartAngle + (i / 10.0f) * (rotaryEndAngle - rotaryStartAngle);
        auto p = centre.getPointOnCircumference (radius * 1.15f, tickAngle);
        float dotR = (i == 0 || i == 5 || i == 10) ? 1.6f : 1.0f;
        g.fillEllipse (p.x - dotR, p.y - dotR, dotR * 2.0f, dotR * 2.0f);
    }

    // 2. Sombra suave proyectada sobre el aluminio blanco plateado
    juce::ColourGradient shadowGrad (juce::Colours::black.withAlpha (0.38f), centre.x + radius * 0.08f, centre.y + radius * 0.14f,
                                     juce::Colours::transparentBlack, centre.x + radius * 1.25f, centre.y + radius * 1.25f, true);
    g.setGradientFill (shadowGrad);
    g.fillEllipse (centre.x - radius * 1.15f, centre.y - radius * 1.10f, radius * 2.35f, radius * 2.35f);

    // 3. Cuerpo cilíndrico de aluminio anodizado negro mate (estilo Weiss DS1)
    juce::ColourGradient bodyGrad (juce::Colour (0xff36393d), centre.x - radius * 0.6f, centre.y - radius * 0.6f,
                                   juce::Colour (0xff141517), centre.x + radius * 0.7f, centre.y + radius * 0.7f, false);
    g.setGradientFill (bodyGrad);
    g.fillEllipse (centre.x - radius, centre.y - radius, radius * 2.0f, radius * 2.0f);

    // Bisel superior metálico fino
    g.setColour (juce::Colours::white.withAlpha (0.22f));
    g.drawEllipse (centre.x - radius + 0.8f, centre.y - radius + 0.8f, (radius - 0.8f) * 2.0f, (radius - 0.8f) * 2.0f, 1.0f);

    // Cara superior satinada ligeramente hundida
    g.setColour (juce::Colour (0xff1f2124));
    g.fillEllipse (centre.x - radius * 0.82f, centre.y - radius * 0.82f, radius * 1.64f, radius * 1.64f);

    // 4. Línea indicadora blanca nítida de alta precisión
    auto pStart = centre.getPointOnCircumference (radius * 0.28f, angle);
    auto pEnd   = centre.getPointOnCircumference (radius * 0.88f, angle);
    g.setColour (juce::Colour (0xfff4f6f8));
    g.drawLine (pStart.x, pStart.y, pEnd.x, pEnd.y, juce::jmax (1.8f, radius * 0.085f));
}

void WeissSilverLookAndFeel::drawToggleButton (juce::Graphics& g, juce::ToggleButton& button,
                                               bool, bool)
{
    auto bounds = button.getLocalBounds().toFloat().reduced (1.5f);
    bool isOn   = button.getToggleState();
    int ledColorType = button.getProperties().getWithDefault ("ledColor", 0);

    // Color del LED según función (0 = Ámbar, 1 = Rojo/Naranja, 2 = Azul Cian, 3 = Verde/Blanco, 4 = Rojo Bypass)
    juce::Colour activeColor = juce::Colour (0xffff9d00); // Ámbar
    if (ledColorType == 1) activeColor = juce::Colour (0xffff4522); // Rojo API
    else if (ledColorType == 2) activeColor = juce::Colour (0xff00b4ff); // Cian SSL
    else if (ledColorType == 3) activeColor = juce::Colour (0xff10b981); // Verde Link/Auto
    else if (ledColorType == 4) activeColor = juce::Colour (0xffef4444); // Rojo Bypass

    // Cavidad del botón táctil sobre el panel
    g.setColour (juce::Colour (0xff8c9298).withAlpha (0.45f));
    g.fillRoundedRectangle (bounds.translated (0.0f, 1.0f), 3.5f);

    juce::ColourGradient btnGrad (isOn ? juce::Colour (0xff232629) : juce::Colour (0xfff6f8f9),
                                  bounds.getX(), bounds.getY(),
                                  isOn ? juce::Colour (0xff16181a) : juce::Colour (0xffdfe3e6),
                                  bounds.getX(), bounds.getBottom(), false);
    g.setGradientFill (btnGrad);
    g.fillRoundedRectangle (bounds, 3.5f);

    g.setColour (isOn ? activeColor.withAlpha (0.85f) : juce::Colour (0xff9aa0a6));
    g.drawRoundedRectangle (bounds, 3.5f, 1.1f);

    // Barra LED fina en el borde izquierdo del botón
    auto ledRect = juce::Rectangle<float> (bounds.getX() + 5.0f, bounds.getCentreY() - 5.0f, 3.2f, 10.0f);
    if (isOn)
    {
        g.setColour (activeColor.withAlpha (0.35f));
        g.fillRoundedRectangle (ledRect.expanded (2.5f), 2.0f);
        g.setColour (activeColor);
        g.fillRoundedRectangle (ledRect, 1.5f);
    }
    else
    {
        g.setColour (juce::Colour (0xffaeb4ba));
        g.fillRoundedRectangle (ledRect, 1.5f);
    }

    // Texto técnico limpio
    g.setColour (isOn ? juce::Colour (0xfff2f4f7) : juce::Colour (0xff26292c));
    g.setFont (juce::FontOptions (bounds.getHeight() * 0.42f, juce::Font::bold));
    g.drawText (button.getButtonText(), (int) (bounds.getX() + 13.0f), (int) bounds.getY(),
                (int) (bounds.getWidth() - 16.0f), (int) bounds.getHeight(), juce::Justification::centredLeft, false);
}

// ==============================================================================
// EDITOR PRINCIPAL: KRONOSON SUMMING (BLANCO PLATEADO + INSPECCIÓN DE CABLES)
// ==============================================================================
KronosonSummingAudioProcessorEditor::KronosonSummingAudioProcessorEditor (KronosonSummingAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setLookAndFeel (&silverLookAndFeel);

    // Botones de Topología de Circuito (Radio Group 101)
    auto setupTopoBtn = [this](juce::ToggleButton& btn, int idx, int colorCode)
    {
        btn.setRadioGroupId (101);
        btn.getProperties().set ("ledColor", colorCode);
        btn.onClick = [this, idx]
        {
            if (auto* param = audioProcessor.apvts.getParameter ("TOPOLOGY"))
                param->setValueNotifyingHost (idx / 2.0f);
        };
        addAndMakeVisible (btn);
    };

    setupTopoBtn (ironBtn,     0, 0);
    setupTopoBtn (discreteBtn, 1, 1);
    setupTopoBtn (hybridBtn,   2, 2);

    int initialTopo = static_cast<int> (*audioProcessor.apvts.getRawParameterValue ("TOPOLOGY"));
    ironBtn.setToggleState     (initialTopo == 0, juce::dontSendNotification);
    discreteBtn.setToggleState (initialTopo == 1, juce::dontSendNotification);
    hybridBtn.setToggleState   (initialTopo == 2, juce::dontSendNotification);

    // 4 Perillas estilo Weiss
    auto initKnob = [this](juce::Slider& s)
    {
        s.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        s.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
        addAndMakeVisible (s);
    };

    initKnob (driveSlider);
    initKnob (crosstalkSlider);
    initKnob (cableSlider);
    initKnob (outputSlider);

    autoGainBtn.getProperties().set ("ledColor", 3);
    masterLinkBtn.getProperties().set ("ledColor", 3);
    bypassBtn.getProperties().set ("ledColor", 4);

    addAndMakeVisible (autoGainBtn);
    addAndMakeVisible (masterLinkBtn);
    addAndMakeVisible (bypassBtn);

    // Navegador de Presets estilo Weiss
    auto styleTopBtn = [this](juce::TextButton& b)
    {
        b.setColour (juce::TextButton::buttonColourId, juce::Colour (0xffe4e7ea));
        b.setColour (juce::TextButton::buttonOnColourId, juce::Colour (0xffcfd4d9));
        b.setColour (juce::TextButton::textColourOffId, juce::Colour (0xff1f2326));
        addAndMakeVisible (b);
    };

    styleTopBtn (prevPresetBtn);
    styleTopBtn (nextPresetBtn);
    styleTopBtn (presetMenuBtn);

    presetMenuBtn.setButtonText (audioProcessor.getPresets()[audioProcessor.getCurrentProgram()].name);
    presetMenuBtn.onClick = [this] { showPresetMenu(); };

    prevPresetBtn.onClick = [this]
    {
        int total = audioProcessor.getNumPrograms();
        int next  = (audioProcessor.getCurrentProgram() - 1 + total) % total;
        audioProcessor.loadPreset (next);
        presetMenuBtn.setButtonText (audioProcessor.getPresets()[next].name);
    };

    nextPresetBtn.onClick = [this]
    {
        int total = audioProcessor.getNumPrograms();
        int next  = (audioProcessor.getCurrentProgram() + 1) % total;
        audioProcessor.loadPreset (next);
        presetMenuBtn.setButtonText (audioProcessor.getPresets()[next].name);
    };

    // Botón WIRING en la esquina para abrir/cerrar la tapa y ver los cables internos
    wiringToggleBtn.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff26292d));
    wiringToggleBtn.setColour (juce::TextButton::textColourOffId, juce::Colour (0xfff0f2f5));
    wiringToggleBtn.onClick = [this]
    {
        showWiringView = !showWiringView;
        wiringToggleBtn.setButtonText (showWiringView ? "CLOSE" : "WIRING");
        wiringToggleBtn.setColour (juce::TextButton::buttonColourId,
                                   showWiringView ? juce::Colour (0xffd9381e) : juce::Colour (0xff26292d));
        repaint();
    };
    addAndMakeVisible (wiringToggleBtn);

    driveAtt      = std::make_unique<SliderAttachment> (audioProcessor.apvts, "DRIVE", driveSlider);
    crosstalkAtt  = std::make_unique<SliderAttachment> (audioProcessor.apvts, "CROSSTALK", crosstalkSlider);
    cableAtt      = std::make_unique<SliderAttachment> (audioProcessor.apvts, "CABLE", cableSlider);
    outputAtt     = std::make_unique<SliderAttachment> (audioProcessor.apvts, "OUTPUT", outputSlider);

    autoGainAtt   = std::make_unique<ButtonAttachment> (audioProcessor.apvts, "AUTO_GAIN", autoGainBtn);
    masterLinkAtt = std::make_unique<ButtonAttachment> (audioProcessor.apvts, "MASTER_LINK", masterLinkBtn);
    bypassAtt     = std::make_unique<ButtonAttachment> (audioProcessor.apvts, "BYPASS", bypassBtn);

    // Ventana horizontal tipo módulo de rack redimensionable proporcional (720 x 270)
    setResizable (true, true);
    setResizeLimits (580, 218, 1440, 540);
    getConstrainer()->setFixedAspectRatio (720.0 / 270.0);

    setSize (720, 270);
    startTimerHz (60);
}

KronosonSummingAudioProcessorEditor::~KronosonSummingAudioProcessorEditor()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

void KronosonSummingAudioProcessorEditor::showPresetMenu()
{
    juce::PopupMenu mainMenu;
    const auto& allPresets = audioProcessor.getPresets();

    juce::StringArray categories;
    for (const auto& p : allPresets)
        categories.addIfNotAlreadyThere (p.category);

    for (const auto& cat : categories)
    {
        juce::PopupMenu subMenu;
        for (int i = 0; i < (int) allPresets.size(); ++i)
        {
            if (allPresets[i].category == cat)
            {
                bool isCurrent = (i == audioProcessor.getCurrentProgram());
                subMenu.addItem (i + 1, allPresets[i].name, true, isCurrent);
            }
        }
        mainMenu.addSubMenu (cat, subMenu);
    }

    mainMenu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (&presetMenuBtn),
                            [this, &allPresets](int result)
                            {
                                if (result > 0)
                                {
                                    int idx = result - 1;
                                    audioProcessor.loadPreset (idx);
                                    presetMenuBtn.setButtonText (allPresets[idx].name);
                                }
                            });
}

void KronosonSummingAudioProcessorEditor::timerCallback()
{
    // Sincronizar botones de topología si se cargó un preset
    int currentTopo = static_cast<int> (*audioProcessor.apvts.getRawParameterValue ("TOPOLOGY"));
    if (currentTopo == 0 && !ironBtn.getToggleState())     ironBtn.setToggleState (true, juce::dontSendNotification);
    if (currentTopo == 1 && !discreteBtn.getToggleState()) discreteBtn.setToggleState (true, juce::dontSendNotification);
    if (currentTopo == 2 && !hybridBtn.getToggleState())   hybridBtn.setToggleState (true, juce::dontSendNotification);

    auto smoothMeter = [](float current, float target)
    {
        float coeff = (target > current) ? 0.45f : 0.16f;
        return current + (target - current) * coeff;
    };

    smoothInL  = smoothMeter (smoothInL,  audioProcessor.inputDbL.load());
    smoothInR  = smoothMeter (smoothInR,  audioProcessor.inputDbR.load());
    smoothOutL = smoothMeter (smoothOutL, audioProcessor.outputDbL.load());
    smoothOutR = smoothMeter (smoothOutR, audioProcessor.outputDbR.load());
    smoothFlux = smoothMeter (smoothFlux, audioProcessor.harmonicFlux.load());

    pulsePhase += 0.08f;
    if (pulsePhase > juce::MathConstants<float>::twoPi)
        pulsePhase -= juce::MathConstants<float>::twoPi;

    repaint();
}

void KronosonSummingAudioProcessorEditor::generateSilverTexture (int w, int h)
{
    if (w <= 0 || h <= 0) return;

    cachedSilverPanel = juce::Image (juce::Image::RGB, w, h, true);
    juce::Graphics g (cachedSilverPanel);
    juce::Random rng (202601);

    float scale = w / 720.0f;

    // 1. Chasis Blanco Plateado Anodizado Satinado (estilo Weiss)
    juce::ColourGradient silverGrad (juce::Colour (0xfff2f4f5), 0.0f, 0.0f,
                                     juce::Colour (0xffd8dde0), (float) w, (float) h, false);
    g.setGradientFill (silverGrad);
    g.fillAll();

    // Micro-cepillado fino horizontal del aluminio plateado
    for (int y = 0; y < h; ++y)
    {
        float alpha = rng.nextFloat() * 0.032f;
        g.setColour ((rng.nextBool() ? juce::Colours::white : juce::Colour (0xff8a929a)).withAlpha (alpha));
        g.drawHorizontalLine (y, 0.0f, (float) w);
    }

    // Orejas de Rack 19" laterales sutiles con tornillos Allen plateados
    float earW = 24.0f * scale;
    g.setColour (juce::Colour (0xffcfd5d9));
    g.fillRect (0.0f, 0.0f, earW, (float) h);
    g.fillRect ((float) w - earW, 0.0f, earW, (float) h);

    g.setColour (juce::Colour (0xff9aa2a8));
    g.drawLine (earW, 0.0f, earW, (float) h, 1.0f * scale);
    g.drawLine ((float) w - earW, 0.0f, (float) w - earW, (float) h, 1.0f * scale);

    auto drawRackHole = [&](float cx, float cy)
    {
        float rx = 5.5f * scale;
        float ry = 3.8f * scale;
        g.setColour (juce::Colour (0xff2b2e33));
        g.fillRoundedRectangle (cx - rx, cy - ry, rx * 2.0f, ry * 2.0f, ry);
        g.setColour (juce::Colours::white.withAlpha (0.6f));
        g.drawRoundedRectangle (cx - rx, cy - ry, rx * 2.0f, ry * 2.0f, ry, 1.0f);
    };

    drawRackHole (earW * 0.5f, 26.0f * scale);
    drawRackHole (earW * 0.5f, (float) h - 26.0f * scale);
    drawRackHole ((float) w - earW * 0.5f, 26.0f * scale);
    drawRackHole ((float) w - earW * 0.5f, (float) h - 26.0f * scale);

    // 2. Barra superior de cabecera y líneas divisorias quirúrgicas
    float headerH = 44.0f * scale;
    g.setColour (juce::Colour (0xffaeb5bc));
    g.drawLine (earW, headerH, (float) w - earW, headerH, 1.0f * scale);

    // Divisiones verticales entre secciones (Medidores | Topología | Perillas)
    g.drawLine (148.0f * scale, headerH, 148.0f * scale, (float) h, 1.0f * scale);
    g.drawLine (328.0f * scale, headerH, 328.0f * scale, (float) h, 1.0f * scale);

    // 3. FIRMA CALIGRÁFICA EN NEGRITA: "Kronoson"
    juce::Font sigFont (juce::FontOptions ("Segoe Script", 21.0f * scale, juce::Font::bold));
    sigFont.setExtraKerningFactor (-0.02f);
    g.setFont (sigFont);

    // Micro-sombra grabada
    g.setColour (juce::Colours::white.withAlpha (0.75f));
    g.drawText ("Kronoson", (int) (34.0f * scale), (int) (8.0f * scale) + 1, (int) (130.0f * scale), (int) (28.0f * scale), juce::Justification::left);

    g.setColour (juce::Colour (0xff181b1e));
    g.drawText ("Kronoson", (int) (34.0f * scale), (int) (8.0f * scale), (int) (130.0f * scale), (int) (28.0f * scale), juce::Justification::left);

    // Subtítulo técnico de modelo
    g.setColour (juce::Colour (0xff525860));
    g.setFont (juce::FontOptions (10.5f * scale, juce::Font::bold));
    g.drawText ("SUMMING BUS", (int) (158.0f * scale), (int) (15.0f * scale), (int) (110.0f * scale), (int) (16.0f * scale), juce::Justification::left);

    // 4. Etiquetas grabadas de las 4 perillas
    g.setColour (juce::Colour (0xff23272b));
    g.setFont (juce::FontOptions (10.5f * scale, juce::Font::bold));
    g.drawText ("DRIVE",     (int) (342.0f * scale), (int) (172.0f * scale), (int) (80.0f * scale), (int) (15.0f * scale), juce::Justification::centred);
    g.drawText ("CROSSTALK", (int) (432.0f * scale), (int) (172.0f * scale), (int) (80.0f * scale), (int) (15.0f * scale), juce::Justification::centred);
    g.drawText ("CABLE",     (int) (522.0f * scale), (int) (172.0f * scale), (int) (80.0f * scale), (int) (15.0f * scale), juce::Justification::centred);
    g.drawText ("OUTPUT",    (int) (612.0f * scale), (int) (172.0f * scale), (int) (80.0f * scale), (int) (15.0f * scale), juce::Justification::centred);

    // Etiquetas de sección
    g.setColour (juce::Colour (0xff646b73));
    g.setFont (juce::FontOptions (9.5f * scale, juce::Font::bold));
    g.drawText ("METERING",         (int) (34.0f * scale),  (int) (50.0f * scale), (int) (105.0f * scale), (int) (14.0f * scale), juce::Justification::centred);
    g.drawText ("CIRCUIT TOPOLOGY", (int) (158.0f * scale), (int) (50.0f * scale), (int) (160.0f * scale), (int) (14.0f * scale), juce::Justification::centred);
    g.drawText ("BUS STAGE",        (int) (342.0f * scale), (int) (50.0f * scale), (int) (345.0f * scale), (int) (14.0f * scale), juce::Justification::centred);
}

void KronosonSummingAudioProcessorEditor::paint (juce::Graphics& g)
{
    if (cachedSilverPanel.isNull() || cachedSilverPanel.getWidth() != getWidth() || cachedSilverPanel.getHeight() != getHeight())
        generateSilverTexture (getWidth(), getHeight());

    g.drawImageAt (cachedSilverPanel, 0, 0);

    float scale = getWidth() / 720.0f;

    // 1. MEDIDORES VERTICALES DE PRECISIÓN ESTILO WEISS (IN L/R y OUT L/R)
    auto drawVerticalBarMeter = [&](float x, float y, float w, float h, float dbVal, const juce::String& label)
    {
        g.setColour (juce::Colour (0xff1c1f22));
        g.fillRoundedRectangle (x, y, w, h, 2.0f);

        float norm = juce::jlimit (0.0f, 1.0f, juce::jmap (dbVal, -48.0f, 0.0f, 0.0f, 1.0f));
        float fillH = h * norm;

        if (fillH > 1.0f)
        {
            juce::Colour barColor = (dbVal > -3.0f) ? juce::Colour (0xffef4444)
                                  : (dbVal > -12.0f) ? juce::Colour (0xfff59e0b)
                                                     : juce::Colour (0xff0ea5e9);
            g.setColour (barColor);
            g.fillRoundedRectangle (x + 1.0f, y + h - fillH, w - 2.0f, fillH, 1.5f);
        }

        g.setColour (juce::Colour (0xff3a3f45));
        g.setFont (juce::FontOptions (8.5f * scale, juce::Font::bold));
        g.drawText (label, (int) (x - 4.0f), (int) (y + h + 3.0f * scale), (int) (w + 8.0f), (int) (12.0f * scale), juce::Justification::centred);
    };

    float meterY = 74.0f * scale;
    float meterH = 128.0f * scale;
    float barW   = 9.0f * scale;

    drawVerticalBarMeter (48.0f * scale,  meterY, barW, meterH, smoothInL,  "IN L");
    drawVerticalBarMeter (61.0f * scale,  meterY, barW, meterH, smoothInR,  "IN R");
    drawVerticalBarMeter (102.0f * scale, meterY, barW, meterH, smoothOutL, "OUT L");
    drawVerticalBarMeter (115.0f * scale, meterY, barW, meterH, smoothOutR, "OUT R");

    // 2. TIRA HORIZONTAL DE LEDS REDONDOS DE SATURACIÓN (ESTILO EMPIRICAL LABS / WEISS)
    g.setColour (juce::Colour (0xff4a5058));
    g.setFont (juce::FontOptions (8.5f * scale, juce::Font::bold));
    g.drawText ("HARMONIC FLUX", (int) (34.0f * scale), (int) (222.0f * scale), (int) (105.0f * scale), (int) (12.0f * scale), juce::Justification::centred);

    int numLeds = 8;
    float startLedX = 42.0f * scale;
    float ledY      = 238.0f * scale;
    float ledStep   = 12.0f * scale;
    float ledR      = 3.2f * scale;

    for (int i = 0; i < numLeds; ++i)
    {
        float threshold = (i + 1) / (float) numLeds;
        bool lit = (smoothFlux >= threshold * 0.85f);

        juce::Colour c = (i < 5) ? juce::Colour (0xff10b981)
                       : (i < 7) ? juce::Colour (0xfff59e0b)
                                 : juce::Colour (0xffef4444);

        g.setColour (juce::Colour (0xff26292e));
        g.fillEllipse (startLedX + i * ledStep - ledR - 0.8f, ledY - ledR - 0.8f, (ledR + 0.8f) * 2.0f, (ledR + 0.8f) * 2.0f);

        if (lit)
        {
            g.setColour (c.withAlpha (0.4f));
            g.fillEllipse (startLedX + i * ledStep - ledR * 1.8f, ledY - ledR * 1.8f, ledR * 3.6f, ledR * 3.6f);
            g.setColour (c);
        }
        else
        {
            g.setColour (juce::Colour (0xff454a52));
        }
        g.fillEllipse (startLedX + i * ledStep - ledR, ledY - ledR, ledR * 2.0f, ledR * 2.0f);
    }
}

void KronosonSummingAudioProcessorEditor::drawInternalWiringOverlay (juce::Graphics& g, float scale)
{
    // Vista interna de ingeniería al tocar el botón WIRING:
    // Muestra la placa oscura interior, transformadores y cables trenzados rojos, verdes y de cobre
    auto cavity = juce::Rectangle<float> (28.0f * scale, 48.0f * scale, (float) getWidth() - 56.0f * scale, (float) getHeight() - 54.0f * scale);

    g.setColour (juce::Colour (0xff131619).withAlpha (0.95f));
    g.fillRoundedRectangle (cavity, 6.0f * scale);
    g.setColour (juce::Colour (0xff3a4048));
    g.drawRoundedRectangle (cavity, 6.0f * scale, 1.5f * scale);

    // Pistas de circuito impreso (PCB traces) sutiles en verde oscuro
    g.setColour (juce::Colour (0xff1c382c));
    for (float y = cavity.getY() + 18.0f * scale; y < cavity.getBottom() - 15.0f * scale; y += 22.0f * scale)
        g.drawLine (cavity.getX() + 14.0f * scale, y, cavity.getRight() - 14.0f * scale, y, 1.2f * scale);

    // Transformadores de núcleo de hierro (Izquierda y Derecha)
    auto drawTransformer = [&](float x, float y, const juce::String& code)
    {
        auto tr = juce::Rectangle<float> (x, y, 86.0f * scale, 74.0f * scale);
        g.setColour (juce::Colour (0xff2c3138));
        g.fillRoundedRectangle (tr, 4.0f * scale);
        g.setColour (juce::Colour (0xff78828c));
        g.drawRoundedRectangle (tr, 4.0f * scale, 1.5f * scale);

        // Bobinado de cobre visible en el centro
        g.setColour (juce::Colour (0xffb86b35));
        g.fillRect (tr.reduced (16.0f * scale, 10.0f * scale));

        g.setColour (juce::Colours::white.withAlpha (0.85f));
        g.setFont (juce::FontOptions (9.5f * scale, juce::Font::bold));
        g.drawText (code, tr.toNearestInt(), juce::Justification::centred);
    };

    drawTransformer (52.0f * scale,  74.0f * scale, "IN-XFMR\nMU-METAL");
    drawTransformer (582.0f * scale, 74.0f * scale, "SUM-BUS\nCORE T1");

    // Módulo Discreto Central (Op-Amp / Clase-A)
    auto pcbCard = juce::Rectangle<float> (270.0f * scale, 68.0f * scale, 180.0f * scale, 96.0f * scale);
    g.setColour (juce::Colour (0xff14452f));
    g.fillRoundedRectangle (pcbCard, 4.0f * scale);
    g.setColour (juce::Colour (0xff34d399).withAlpha (0.5f));
    g.drawRoundedRectangle (pcbCard, 4.0f * scale, 1.2f * scale);

    g.setColour (juce::Colour (0xffa7f3d0));
    g.setFont (juce::FontOptions (10.0f * scale, juce::Font::bold));
    g.drawText ("KRONOSON DISCRETE TOPOLOGY\nCLASS-A / VIRTUAL-EARTH SUM", pcbCard.toNearestInt(), juce::Justification::centred);

    // Mazo de Cables Trenzados (Rojo, Verde, Azul y Cobre) que cambian de grosor con la perilla CABLE
    float cableVal = *audioProcessor.apvts.getRawParameterValue ("CABLE");
    float wireThickness = (2.4f + cableVal * 2.2f) * scale;
    float glowAlpha = 0.35f + smoothFlux * 0.65f;

    auto drawCable = [&](float x1, float y1, float x2, float y2, float bendY, juce::Colour col)
    {
        juce::Path p;
        p.startNewSubPath (x1, y1);
        p.cubicTo (x1 + (x2 - x1) * 0.35f, y1 + bendY,
                   x1 + (x2 - x1) * 0.65f, y2 + bendY,
                   x2, y2);

        g.setColour (juce::Colours::black.withAlpha (0.6f));
        g.strokePath (p, juce::PathStrokeType (wireThickness + 2.0f * scale, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

        g.setColour (col.withAlpha (glowAlpha));
        g.strokePath (p, juce::PathStrokeType (wireThickness, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    };

    // Cables desde transformador de entrada a placa discreta
    drawCable (138.0f * scale, 92.0f * scale,  270.0f * scale, 96.0f * scale,  35.0f * scale, juce::Colour (0xffef4444)); // Rojo (Hot +)
    drawCable (138.0f * scale, 112.0f * scale, 270.0f * scale, 118.0f * scale, 48.0f * scale, juce::Colour (0xff10b981)); // Verde (Cold -)
    drawCable (138.0f * scale, 132.0f * scale, 270.0f * scale, 140.0f * scale, 60.0f * scale, juce::Colour (0xffd97706)); // Cobre (Shield)

    // Cables desde placa discreta al bus de suma de salida
    drawCable (450.0f * scale, 96.0f * scale,  582.0f * scale, 92.0f * scale,  42.0f * scale, juce::Colour (0xffef4444)); // Rojo
    drawCable (450.0f * scale, 118.0f * scale, 582.0f * scale, 112.0f * scale, 55.0f * scale, juce::Colour (0xff3b82f6)); // Azul
    drawCable (450.0f * scale, 140.0f * scale, 582.0f * scale, 132.0f * scale, 68.0f * scale, juce::Colour (0xff10b981)); // Verde

    // Leyenda inferior de estado del cableado
    juce::String cableDesc = (cableVal < 0.33f) ? "PATCH: SHORT SILVER-TEFLON (ULTRA-LOW CAPACITANCE)"
                           : (cableVal < 0.66f) ? "PATCH: STUDIO LOOM OFC COPPER (BALANCED TRANSIENTS)"
                                                : "PATCH: VINTAGE 30M CONSOLE HARNESS (SILKY HIGH ROLL-OFF)";

    g.setColour (juce::Colour (0xff9ca3af));
    g.setFont (juce::FontOptions (10.0f * scale, juce::Font::bold));
    g.drawText (cableDesc, (int) cavity.getX(), (int) (cavity.getBottom() - 24.0f * scale),
                (int) cavity.getWidth(), (int) (18.0f * scale), juce::Justification::centred);
}

void KronosonSummingAudioProcessorEditor::paintOverChildren (juce::Graphics& g)
{
    if (showWiringView)
    {
        float scale = getWidth() / 720.0f;
        drawInternalWiringOverlay (g, scale);
    }
}

void KronosonSummingAudioProcessorEditor::resized()
{
    float scale = getWidth() / 720.0f;

    // 1. Navegador de Presets arriba a la derecha
    int topY = (int) (11.0f * scale);
    int topH = (int) (22.0f * scale);
    prevPresetBtn.setBounds   ((int) (350.0f * scale), topY, (int) (22.0f * scale), topH);
    presetMenuBtn.setBounds   ((int) (374.0f * scale), topY, (int) (196.0f * scale), topH);
    nextPresetBtn.setBounds   ((int) (572.0f * scale), topY, (int) (22.0f * scale), topH);

    // Botón WIRING en la esquina superior derecha para abrir el circuito interno
    wiringToggleBtn.setBounds ((int) (612.0f * scale), topY, (int) (74.0f * scale), topH);

    // 2. 3 Botones de Topología de Circuito en la columna central
    int topoX = (int) (164.0f * scale);
    int topoW = (int) (148.0f * scale);
    int topoH = (int) (34.0f * scale);
    ironBtn.setBounds     (topoX, (int) (76.0f * scale),  topoW, topoH);
    discreteBtn.setBounds (topoX, (int) (122.0f * scale), topoW, topoH);
    hybridBtn.setBounds   (topoX, (int) (168.0f * scale), topoW, topoH);

    // 3. 4 Perillas estilo Weiss en el bloque derecho
    int knobSize = (int) (74.0f * scale);
    int knobY    = (int) (88.0f * scale);
    driveSlider.setBounds     ((int) (345.0f * scale), knobY, knobSize, knobSize);
    crosstalkSlider.setBounds ((int) (435.0f * scale), knobY, knobSize, knobSize);
    cableSlider.setBounds     ((int) (525.0f * scale), knobY, knobSize, knobSize);
    outputSlider.setBounds    ((int) (615.0f * scale), knobY, knobSize, knobSize);

    // 4. Botones inferiores de utilidad (AUTO-GAIN, MASTER LINK, BYPASS)
    int utilY = (int) (212.0f * scale);
    int utilH = (int) (28.0f * scale);
    autoGainBtn.setBounds   ((int) (345.0f * scale), utilY, (int) (108.0f * scale), utilH);
    masterLinkBtn.setBounds ((int) (462.0f * scale), utilY, (int) (116.0f * scale), utilH);
    bypassBtn.setBounds     ((int) (587.0f * scale), utilY, (int) (102.0f * scale), utilH);
}
