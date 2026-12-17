#include "PluginEditor.h"

// ==============================================================================
// ESTILO VISUAL QUIRÚRGICO BLANCO PLATEADO DE ALTA DEFINICIÓN (WEISS / KRONOSON)
// ==============================================================================
void WeissSilverLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                               float sliderPos, const float rotaryStartAngle,
                                               const float rotaryEndAngle, juce::Slider&)
{
    auto bounds = juce::Rectangle<float> ((float) x, (float) y, (float) width, (float) height).reduced (width * 0.11f);
    auto radius = juce::jmin (bounds.getWidth(), bounds.getHeight()) / 2.0f;
    auto centre = bounds.getCentre();
    auto angle  = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    // 1. Escala radial fina grabada alrededor de la perilla
    g.setColour (juce::Colour (0xff3c4045));
    for (int i = 0; i <= 10; ++i)
    {
        float tickAngle = rotaryStartAngle + (i / 10.0f) * (rotaryEndAngle - rotaryStartAngle);
        auto p1 = centre.getPointOnCircumference (radius * 1.10f, tickAngle);
        auto p2 = centre.getPointOnCircumference (radius * (i % 5 == 0 ? 1.22f : 1.16f), tickAngle);
        g.drawLine (p1.x, p1.y, p2.x, p2.y, (i % 5 == 0) ? 1.4f : 0.9f);
    }

    // 2. Sombra ambiental y direccional realista sobre el aluminio plateado
    juce::ColourGradient shadowGrad (juce::Colours::black.withAlpha (0.48f), centre.x + radius * 0.08f, centre.y + radius * 0.16f,
                                     juce::Colours::transparentBlack, centre.x + radius * 1.28f, centre.y + radius * 1.28f, true);
    g.setGradientFill (shadowGrad);
    g.fillEllipse (centre.x - radius * 1.16f, centre.y - radius * 1.10f, radius * 2.38f, radius * 2.38f);

    // 3. Anillo exterior moleteado (36 micro-estrías metálicas)
    g.setColour (juce::Colour (0xff16181a));
    g.fillEllipse (centre.x - radius, centre.y - radius, radius * 2.0f, radius * 2.0f);

    g.setColour (juce::Colour (0xff484d54));
    for (int i = 0; i < 36; ++i)
    {
        float fluteAngle = angle + (i * juce::MathConstants<float>::twoPi / 36.0f);
        auto p1 = centre.getPointOnCircumference (radius * 0.88f, fluteAngle);
        auto p2 = centre.getPointOnCircumference (radius * 0.99f, fluteAngle);
        g.drawLine (p1.x, p1.y, p2.x, p2.y, 1.0f);
    }

    // Bisel metálico superior iluminado
    g.setColour (juce::Colours::white.withAlpha (0.35f));
    g.drawEllipse (centre.x - radius + 0.8f, centre.y - radius + 0.8f, (radius - 0.8f) * 2.0f, (radius - 0.8f) * 2.0f, 1.1f);

    // 4. Cara frontal negra satinada con profundidad
    float innerR = radius * 0.84f;
    juce::ColourGradient faceGrad (juce::Colour (0xff2c3035), centre.x - innerR * 0.6f, centre.y - innerR * 0.6f,
                                   juce::Colour (0xff101214), centre.x + innerR * 0.8f, centre.y + innerR * 0.8f, false);
    g.setGradientFill (faceGrad);
    g.fillEllipse (centre.x - innerR, centre.y - innerR, innerR * 2.0f, innerR * 2.0f);

    // 5. Reflejo curvo tipo cristal / lente en la mitad superior
    {
        juce::Graphics::ScopedSaveState clipState (g);
        juce::Path circleClip;
        circleClip.addEllipse (centre.x - innerR, centre.y - innerR, innerR * 2.0f, innerR * 2.0f);
        g.reduceClipRegion (circleClip);

        juce::Path glassArc;
        glassArc.addEllipse (centre.x - innerR * 1.1f, centre.y - innerR * 1.35f, innerR * 2.2f, innerR * 1.55f);

        juce::ColourGradient glassGrad (juce::Colours::white.withAlpha (0.16f), centre.x, centre.y - innerR,
                                        juce::Colours::white.withAlpha (0.01f), centre.x, centre.y + innerR * 0.1f, false);
        g.setGradientFill (glassGrad);
        g.fillPath (glassArc);
    }

    // Aro interior fino
    g.setColour (juce::Colour (0xff090a0b));
    g.drawEllipse (centre.x - innerR, centre.y - innerR, innerR * 2.0f, innerR * 2.0f, 1.0f);

    // 6. Línea indicadora blanca nítida de alta precisión
    auto pStart = centre.getPointOnCircumference (innerR * 0.28f, angle);
    auto pEnd   = centre.getPointOnCircumference (innerR * 0.92f, angle);
    g.setColour (juce::Colour (0xfff8fafc));
    g.drawLine (pStart.x, pStart.y, pEnd.x, pEnd.y, juce::jmax (1.8f, radius * 0.08f));
}

void WeissSilverLookAndFeel::drawToggleButton (juce::Graphics& g, juce::ToggleButton& button,
                                               bool, bool)
{
    auto bounds = button.getLocalBounds().toFloat().reduced (1.5f);
    bool isOn   = button.getToggleState();
    int ledColorType = button.getProperties().getWithDefault ("ledColor", 0);

    juce::Colour activeColor = juce::Colour (0xffff9d00); // Ámbar
    if (ledColorType == 1) activeColor = juce::Colour (0xffff4522); // Rojo API
    else if (ledColorType == 2) activeColor = juce::Colour (0xff00b4ff); // Cian SSL
    else if (ledColorType == 3) activeColor = juce::Colour (0xff10b981); // Verde Link/Auto
    else if (ledColorType == 4) activeColor = juce::Colour (0xffef4444); // Rojo Bypass

    // Cavidad hundida en el aluminio
    g.setColour (juce::Colour (0xff6e757c).withAlpha (0.55f));
    g.fillRoundedRectangle (bounds.expanded (1.0f), 4.0f);
    g.setColour (juce::Colours::white.withAlpha (0.65f));
    g.drawLine (bounds.getX(), bounds.getBottom() + 1.0f, bounds.getRight(), bounds.getBottom() + 1.0f, 1.0f);

    // Halo de luz LED sobre el bisel cuando está activo
    if (isOn)
    {
        g.setColour (activeColor.withAlpha (0.22f));
        g.fillRoundedRectangle (bounds.expanded (3.0f), 5.0f);
    }

    juce::ColourGradient btnGrad (isOn ? juce::Colour (0xff232629) : juce::Colour (0xfff7f9fa),
                                  bounds.getX(), bounds.getY(),
                                  isOn ? juce::Colour (0xff141618) : juce::Colour (0xffdce1e5),
                                  bounds.getX(), bounds.getBottom(), false);
    g.setGradientFill (btnGrad);
    g.fillRoundedRectangle (bounds, 3.5f);

    g.setColour (isOn ? activeColor.withAlpha (0.90f) : juce::Colour (0xff8c939a));
    g.drawRoundedRectangle (bounds, 3.5f, 1.1f);

    // Barra LED de precisión a la izquierda
    auto ledRect = juce::Rectangle<float> (bounds.getX() + 6.0f, bounds.getCentreY() - 5.5f, 3.4f, 11.0f);
    if (isOn)
    {
        g.setColour (activeColor.withAlpha (0.45f));
        g.fillRoundedRectangle (ledRect.expanded (2.5f), 2.0f);
        g.setColour (activeColor);
        g.fillRoundedRectangle (ledRect, 1.5f);
    }
    else
    {
        g.setColour (juce::Colour (0xffa6acb2));
        g.fillRoundedRectangle (ledRect, 1.5f);
    }

    // Tipografía elegante estilo Weiss
    juce::Font font (juce::FontOptions ("Bahnschrift", bounds.getHeight() * 0.43f, juce::Font::bold));
    font.setExtraKerningFactor (0.05f);
    g.setFont (font);

    g.setColour (isOn ? juce::Colour (0xfff4f6f8) : juce::Colour (0xff202428));
    g.drawText (button.getButtonText(), (int) (bounds.getX() + 15.0f), (int) bounds.getY(),
                (int) (bounds.getWidth() - 18.0f), (int) bounds.getHeight(), juce::Justification::centredLeft, false);
}

// ==============================================================================
// EDITOR PRINCIPAL: KRONOSON SUMMING (BLANCO PLATEADO ESTILO WEISS)
// ==============================================================================
KronosonSummingAudioProcessorEditor::KronosonSummingAudioProcessorEditor (KronosonSummingAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setLookAndFeel (&silverLookAndFeel);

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

    auto styleTopBtn = [this](juce::TextButton& b)
    {
        b.setColour (juce::TextButton::buttonColourId, juce::Colour (0xffe6e9ec));
        b.setColour (juce::TextButton::buttonOnColourId, juce::Colour (0xffcfd4d9));
        b.setColour (juce::TextButton::textColourOffId, juce::Colour (0xff1c2024));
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

    driveAtt      = std::make_unique<SliderAttachment> (audioProcessor.apvts, "DRIVE", driveSlider);
    crosstalkAtt  = std::make_unique<SliderAttachment> (audioProcessor.apvts, "CROSSTALK", crosstalkSlider);
    cableAtt      = std::make_unique<SliderAttachment> (audioProcessor.apvts, "CABLE", cableSlider);
    outputAtt     = std::make_unique<SliderAttachment> (audioProcessor.apvts, "OUTPUT", outputSlider);

    autoGainAtt   = std::make_unique<ButtonAttachment> (audioProcessor.apvts, "AUTO_GAIN", autoGainBtn);
    masterLinkAtt = std::make_unique<ButtonAttachment> (audioProcessor.apvts, "MASTER_LINK", masterLinkBtn);
    bypassAtt     = std::make_unique<ButtonAttachment> (audioProcessor.apvts, "BYPASS", bypassBtn);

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

    repaint();
}

void KronosonSummingAudioProcessorEditor::generateSilverTexture (int w, int h)
{
    if (w <= 0 || h <= 0) return;

    cachedSilverPanel = juce::Image (juce::Image::RGB, w, h, true);
    juce::Graphics g (cachedSilverPanel);
    juce::Random rng (202601);

    float scale = w / 720.0f;

    // 1. Chasis Blanco Plateado Anodizado Satinado
    juce::ColourGradient silverGrad (juce::Colour (0xfff4f6f7), 0.0f, 0.0f,
                                     juce::Colour (0xffd6dce0), (float) w, (float) h, false);
    g.setGradientFill (silverGrad);
    g.fillAll();

    // Micro-cepillado horizontal fino
    for (int y = 0; y < h; ++y)
    {
        float alpha = rng.nextFloat() * 0.030f;
        g.setColour ((rng.nextBool() ? juce::Colours::white : juce::Colour (0xff8a929a)).withAlpha (alpha));
        g.drawHorizontalLine (y, 0.0f, (float) w);
    }

    // Bisel exterior del chasis
    g.setColour (juce::Colour (0xff7c838a));
    g.drawRect (0, 0, w, h, (int) juce::jmax (1.0f, 1.5f * scale));

    // Orejas de Rack 19" con tornillos Allen avellanados
    float earW = 24.0f * scale;
    g.setColour (juce::Colour (0xffccd2d7));
    g.fillRect (1.0f, 1.0f, earW, (float) h - 2.0f);
    g.fillRect ((float) w - earW - 1.0f, 1.0f, earW, (float) h - 2.0f);

    auto drawEngravedVLine = [&](float x, float y1, float y2)
    {
        g.setColour (juce::Colour (0xff969ea6));
        g.drawLine (x, y1, x, y2, 1.0f * scale);
        g.setColour (juce::Colours::white.withAlpha (0.70f));
        g.drawLine (x + 1.0f * scale, y1, x + 1.0f * scale, y2, 1.0f * scale);
    };

    auto drawEngravedHLine = [&](float x1, float x2, float y)
    {
        g.setColour (juce::Colour (0xff969ea6));
        g.drawLine (x1, y, x2, y, 1.0f * scale);
        g.setColour (juce::Colours::white.withAlpha (0.70f));
        g.drawLine (x1, y + 1.0f * scale, x2, y + 1.0f * scale, 1.0f * scale);
    };

    drawEngravedVLine (earW, 0.0f, (float) h);
    drawEngravedVLine ((float) w - earW, 0.0f, (float) h);

    auto drawAllenScrew = [&](float cx, float cy)
    {
        float r = 4.6f * scale;
        g.setColour (juce::Colour (0xff525860));
        g.fillEllipse (cx - r, cy - r, r * 2.0f, r * 2.0f);
        juce::ColourGradient screwGrad (juce::Colour (0xffe8ecef), cx - r * 0.5f, cy - r * 0.5f,
                                        juce::Colour (0xff8c949c), cx + r * 0.6f, cy + r * 0.6f, false);
        g.setGradientFill (screwGrad);
        g.fillEllipse (cx - r * 0.85f, cy - r * 0.85f, r * 1.7f, r * 1.7f);
        g.setColour (juce::Colour (0xff2c3035));
        g.fillEllipse (cx - r * 0.38f, cy - r * 0.38f, r * 0.76f, r * 0.76f);
    };

    drawAllenScrew (earW * 0.5f, 24.0f * scale);
    drawAllenScrew (earW * 0.5f, (float) h - 24.0f * scale);
    drawAllenScrew ((float) w - earW * 0.5f, 24.0f * scale);
    drawAllenScrew ((float) w - earW * 0.5f, (float) h - 24.0f * scale);

    // 2. Cabecera y divisiones mecánicas grabadas (sin botón WIRING, todo bien repartido)
    float headerH = 44.0f * scale;
    drawEngravedHLine (earW, (float) w - earW, headerH);
    drawEngravedVLine (164.0f * scale, headerH, (float) h);
    drawEngravedVLine (344.0f * scale, headerH, (float) h);

    // 3. FIRMA CALIGRÁFICA EN NEGRITA: "Kronoson"
    juce::Font sigFont (juce::FontOptions ("Segoe Script", 21.0f * scale, juce::Font::bold));
    sigFont.setExtraKerningFactor (-0.02f);
    g.setFont (sigFont);

    g.setColour (juce::Colours::white.withAlpha (0.80f));
    g.drawText ("Kronoson", (int) (36.0f * scale), (int) (8.0f * scale) + 1, (int) (135.0f * scale), (int) (28.0f * scale), juce::Justification::left);
    g.setColour (juce::Colour (0xff15181b));
    g.drawText ("Kronoson", (int) (36.0f * scale), (int) (8.0f * scale), (int) (135.0f * scale), (int) (28.0f * scale), juce::Justification::left);

    juce::Font subFont (juce::FontOptions ("Bahnschrift", 11.0f * scale, juce::Font::bold));
    subFont.setExtraKerningFactor (0.14f);
    g.setFont (subFont);
    g.setColour (juce::Colour (0xff4a5058));
    g.drawText ("SUMMING BUS", (int) (164.0f * scale), (int) (15.0f * scale), (int) (140.0f * scale), (int) (16.0f * scale), juce::Justification::left);

    // Títulos de sección estilo Weiss
    juce::Font secFont (juce::FontOptions ("Bahnschrift", 9.5f * scale, juce::Font::bold));
    secFont.setExtraKerningFactor (0.12f);
    g.setFont (secFont);
    g.setColour (juce::Colour (0xff5c636b));
    g.drawText ("METERING",         (int) (28.0f * scale),  (int) (50.0f * scale), (int) (132.0f * scale), (int) (14.0f * scale), juce::Justification::centred);
    g.drawText ("CIRCUIT TOPOLOGY", (int) (168.0f * scale), (int) (50.0f * scale), (int) (172.0f * scale), (int) (14.0f * scale), juce::Justification::centred);
    g.drawText ("BUS STAGE",        (int) (348.0f * scale), (int) (50.0f * scale), (int) (344.0f * scale), (int) (14.0f * scale), juce::Justification::centred);
}

void KronosonSummingAudioProcessorEditor::paint (juce::Graphics& g)
{
    if (cachedSilverPanel.isNull() || cachedSilverPanel.getWidth() != getWidth() || cachedSilverPanel.getHeight() != getHeight())
        generateSilverTexture (getWidth(), getHeight());

    g.drawImageAt (cachedSilverPanel, 0, 0);

    float scale = getWidth() / 720.0f;

    // 1. VISOR OSCURO BISELADO PARA MEDIDORES ESTILO WEISS (SIN LETRAS CORTADAS)
    auto meterBox = juce::Rectangle<float> (40.0f * scale, 68.0f * scale, 108.0f * scale, 146.0f * scale);
    g.setColour (juce::Colour (0xff16191c));
    g.fillRoundedRectangle (meterBox, 4.0f * scale);
    g.setColour (juce::Colour (0xff7e868e));
    g.drawRoundedRectangle (meterBox, 4.0f * scale, 1.2f * scale);

    juce::Font meterFont (juce::FontOptions ("Bahnschrift", 9.5f * scale, juce::Font::bold));
    g.setFont (meterFont);

    // Encabezados IN y OUT completos
    g.setColour (juce::Colour (0xffd0d6dc));
    g.drawText ("IN",  (int) (46.0f * scale),  (int) (71.0f * scale), (int) (30.0f * scale), (int) (12.0f * scale), juce::Justification::centred, false);
    g.drawText ("OUT", (int) (112.0f * scale), (int) (71.0f * scale), (int) (30.0f * scale), (int) (12.0f * scale), juce::Justification::centred, false);

    // Escala central en dB (0, -6, -12, -24, -48)
    g.setColour (juce::Colour (0xff7c848c));
    g.setFont (juce::FontOptions ("Bahnschrift", 8.0f * scale, juce::Font::plain));
    const char* dbMarks[5] = { "0", "-6", "-12", "-24", "-48" };
    for (int i = 0; i < 5; ++i)
    {
        float yPos = (84.0f + i * 26.0f) * scale;
        g.drawText (dbMarks[i], (int) (78.0f * scale), (int) (yPos - 5.0f * scale), (int) (32.0f * scale), (int) (11.0f * scale), juce::Justification::centred, false);
    }

    auto drawVerticalBarMeter = [&](float x, float y, float w, float h, float dbVal, const juce::String& chLabel)
    {
        g.setColour (juce::Colour (0xff0b0d0f));
        g.fillRoundedRectangle (x, y, w, h, 1.5f);

        float norm = juce::jlimit (0.0f, 1.0f, juce::jmap (dbVal, -48.0f, 0.0f, 0.0f, 1.0f));
        float fillH = h * norm;

        if (fillH > 1.0f)
        {
            juce::Colour barColor = (dbVal > -3.0f)  ? juce::Colour (0xffef4444)
                                  : (dbVal > -12.0f) ? juce::Colour (0xfff59e0b)
                                                     : juce::Colour (0xff0ea5e9);
            g.setColour (barColor);
            g.fillRoundedRectangle (x + 1.0f, y + h - fillH, w - 2.0f, fillH, 1.0f);
        }

        g.setColour (juce::Colour (0xffadb5bd));
        g.setFont (juce::FontOptions ("Bahnschrift", 8.5f * scale, juce::Font::bold));
        g.drawText (chLabel, (int) (x - 2.0f), (int) (y + h + 2.0f * scale), (int) (w + 4.0f), (int) (11.0f * scale), juce::Justification::centred, false);
    };

    float barY = 85.0f * scale;
    float barH = 112.0f * scale;
    float barW = 9.0f * scale;

    drawVerticalBarMeter (50.0f * scale,  barY, barW, barH, smoothInL,  "L");
    drawVerticalBarMeter (63.0f * scale,  barY, barW, barH, smoothInR,  "R");
    drawVerticalBarMeter (116.0f * scale, barY, barW, barH, smoothOutL, "L");
    drawVerticalBarMeter (129.0f * scale, barY, barW, barH, smoothOutR, "R");

    // 2. TIRA DE LEDS REDONDOS DE FLUJO ARMÓNICO (HARMONIC FLUX)
    juce::Font fluxFont (juce::FontOptions ("Bahnschrift", 8.5f * scale, juce::Font::bold));
    fluxFont.setExtraKerningFactor (0.08f);
    g.setFont (fluxFont);
    g.setColour (juce::Colour (0xff4a5058));
    g.drawText ("HARMONIC FLUX", (int) (34.0f * scale), (int) (222.0f * scale), (int) (120.0f * scale), (int) (12.0f * scale), juce::Justification::centred, false);

    int numLeds = 8;
    float startLedX = 48.0f * scale;
    float ledY      = 240.0f * scale;
    float ledStep   = 13.0f * scale;
    float ledR      = 3.3f * scale;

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
            g.setColour (c.withAlpha (0.45f));
            g.fillEllipse (startLedX + i * ledStep - ledR * 1.9f, ledY - ledR * 1.9f, ledR * 3.8f, ledR * 3.8f);
            g.setColour (c);
        }
        else
        {
            g.setColour (juce::Colour (0xff454a52));
        }
        g.fillEllipse (startLedX + i * ledStep - ledR, ledY - ledR, ledR * 2.0f, ledR * 2.0f);
    }

    // 3. ETIQUETAS DINÁMICAS DE LAS 4 PERILLAS (MUESTRAN VALOR REAL AL GIRAR)
    auto drawKnobLabel = [&](juce::Slider& s, const juce::String& title, const juce::String& activeVal, int cx)
    {
        bool isDragging = s.isMouseOverOrDragging();
        juce::Font lblFont (juce::FontOptions ("Bahnschrift", 10.5f * scale, juce::Font::bold));
        lblFont.setExtraKerningFactor (0.08f);
        g.setFont (lblFont);

        g.setColour (isDragging ? juce::Colour (0xff0284c7) : juce::Colour (0xff202428));
        g.drawText (isDragging ? activeVal : title,
                    (int) (cx - 42.0f * scale), (int) (172.0f * scale), (int) (84.0f * scale), (int) (16.0f * scale),
                    juce::Justification::centred, false);
    };

    float driveVal  = (float) driveSlider.getValue();
    float xtalkVal  = (float) crosstalkSlider.getValue();
    float cableVal  = (float) cableSlider.getValue();
    float outVal    = (float) outputSlider.getValue();

    juce::String driveStr  = "+" + juce::String (driveVal * 12.0f, 1) + " dB";
    juce::String xtalkStr  = juce::String ((int) (xtalkVal * 100.0f)) + "% 3D";
    juce::String cableStr  = (cableVal < 0.33f) ? "SHORT" : (cableVal < 0.66f) ? "LOOM" : "VINTAGE";
    float outDb            = juce::Decibels::gainToDecibels (outVal, -60.0f);
    juce::String outStr    = (outVal <= 0.001f) ? "-INF dB" : ((outDb >= 0.0f ? "+" : "") + juce::String (outDb, 1) + " dB");

    drawKnobLabel (driveSlider,     "DRIVE",     driveStr, (int) (400.0f * scale));
    drawKnobLabel (crosstalkSlider, "CROSSTALK", xtalkStr, (int) (486.0f * scale));
    drawKnobLabel (cableSlider,     "CABLE",     cableStr, (int) (572.0f * scale));
    drawKnobLabel (outputSlider,    "OUTPUT",    outStr,   (int) (658.0f * scale));
}

void KronosonSummingAudioProcessorEditor::resized()
{
    float scale = getWidth() / 720.0f;

    // 1. Navegador de Presets amplio y limpio arriba a la derecha (sin botón WIRING)
    int topY = (int) (11.0f * scale);
    int topH = (int) (22.0f * scale);
    prevPresetBtn.setBounds ((int) (420.0f * scale), topY, (int) (24.0f * scale), topH);
    presetMenuBtn.setBounds ((int) (446.0f * scale), topY, (int) (214.0f * scale), topH);
    nextPresetBtn.setBounds ((int) (662.0f * scale), topY, (int) (24.0f * scale), topH);

    // 2. 3 Botones de Topología de Circuito bien espaciados en el bloque central
    int topoX = (int) (176.0f * scale);
    int topoW = (int) (156.0f * scale);
    int topoH = (int) (36.0f * scale);
    ironBtn.setBounds     (topoX, (int) (76.0f * scale),  topoW, topoH);
    discreteBtn.setBounds (topoX, (int) (124.0f * scale), topoW, topoH);
    hybridBtn.setBounds   (topoX, (int) (172.0f * scale), topoW, topoH);

    // 3. 4 Perillas estilo Weiss bien separadas en el bloque derecho
    int knobSize = (int) (74.0f * scale);
    int knobY    = (int) (88.0f * scale);
    driveSlider.setBounds     ((int) (363.0f * scale), knobY, knobSize, knobSize);
    crosstalkSlider.setBounds ((int) (449.0f * scale), knobY, knobSize, knobSize);
    cableSlider.setBounds     ((int) (535.0f * scale), knobY, knobSize, knobSize);
    outputSlider.setBounds    ((int) (621.0f * scale), knobY, knobSize, knobSize);

    // 4. Botones inferiores bien distribuidos (AUTO-GAIN, MASTER LINK, BYPASS)
    int utilY = (int) (212.0f * scale);
    int utilH = (int) (28.0f * scale);
    autoGainBtn.setBounds   ((int) (363.0f * scale), utilY, (int) (104.0f * scale), utilH);
    masterLinkBtn.setBounds ((int) (475.0f * scale), utilY, (int) (114.0f * scale), utilH);
    bypassBtn.setBounds     ((int) (597.0f * scale), utilY, (int) (96.0f * scale),  utilH);
}
