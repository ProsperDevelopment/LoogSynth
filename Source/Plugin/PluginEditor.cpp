#include "PluginEditor.h"
#include "PluginProcessor.h"

LoogSynthEditor::LoogSynthEditor(LoogSynthProcessor& p)
    : AudioProcessorEditor(&p), processorRef(p)
{
    setSize(900, 520);
    setResizable(true, true);
    setResizeLimits(720, 416, 1800, 1040);

    auto& apvts = processorRef.apvts;

    // ── Section headers ─────────────────────────────────────────────────────
    auto setupSectionLabel = [&](juce::Label& lbl, const juce::String& text)
    {
        lbl.setText(text, juce::dontSendNotification);
        lbl.setFont(juce::Font(juce::FontOptions(14.0f, juce::Font::bold)));
        lbl.setColour(juce::Label::textColourId, juce::Colour(0xFFE94560));
        lbl.setJustificationType(juce::Justification::centredLeft);
        addAndMakeVisible(lbl);
    };

    setupSectionLabel(editSectionLabel, "EDIT");
    setupSectionLabel(controlSectionLabel, "CONTROLS");

    // ── Edit Parameters ─────────────────────────────────────────────────────

    // Modulator envelope
    setupKnob(modAttackSlider, modAttackLabel, "M.Atk", "op1_attack");
    modAttackAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "op1_attack", modAttackSlider);

    setupKnob(modDecaySlider, modDecayLabel, "M.Dcy", "op1_decay");
    modDecayAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "op1_decay", modDecaySlider);

    // Carrier envelope
    setupKnob(carAttackSlider, carAttackLabel, "C.Atk", "op2_attack");
    carAttackAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "op2_attack", carAttackSlider);

    setupKnob(carDecaySlider, carDecayLabel, "C.Dcy", "op2_decay");
    carDecayAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "op2_decay", carDecaySlider);

    // LFO
    setupKnob(lfoRateSlider, lfoRateLabel, "LFO Rate", "lfo1_rate");
    lfoRateAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "lfo1_rate", lfoRateSlider);

    setupKnob(lfoPDepthSlider, lfoPDepthLabel, "P.Depth", "lfo1_p_depth");
    lfoPDepthAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "lfo1_p_depth", lfoPDepthSlider);

    // Algorithm
    algorithmBox.addItemList({"1:Serial", "2:Parallel", "3:Feedback", "4:Tree", "5:Dual", "6:AllPara"}, 1);
    algorithmLabel.setText("Algo", juce::dontSendNotification);
    algorithmLabel.setFont(juce::Font(juce::FontOptions(10.0f)));
    algorithmLabel.setColour(juce::Label::textColourId, juce::Colour(0xFF8B8B8B));
    algorithmLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(algorithmBox);
    addAndMakeVisible(algorithmLabel);
    algorithmAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(apvts, "algorithm", algorithmBox);

    // Randomize button
    randomizeButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xFF533483));
    randomizeButton.setColour(juce::TextButton::textColourOffId, juce::Colour(0xFFEAEAEA));
    addAndMakeVisible(randomizeButton);
    randomizeButton.onClick = [this, &apvts]
    {
        if (auto* p = apvts.getParameter("randomize"))
            p->setValueNotifyingHost(1.0f);
    };

    // ── Controls ────────────────────────────────────────────────────────────

    setupKnob(transposeSlider, transposeLabel, "Transp", "transpose");
    transposeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "transpose", transposeSlider);

    setupKnob(velocitySlider, velocityLabel, "Velocity", "amp_velocity_to_amp");
    velocityAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "amp_velocity_to_amp", velocitySlider);

    setupKnob(octaveSlider, octaveLabel, "Octave", "octave");
    octaveAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "octave", octaveSlider);

    // Arp
    arpTypeBox.addItemList({"Off", "Up", "Down", "UpDown", "Random"}, 1);
    arpTypeLabel.setText("Arp", juce::dontSendNotification);
    arpTypeLabel.setFont(juce::Font(juce::FontOptions(10.0f)));
    arpTypeLabel.setColour(juce::Label::textColourId, juce::Colour(0xFF8B8B8B));
    arpTypeLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(arpTypeBox);
    addAndMakeVisible(arpTypeLabel);
    arpTypeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(apvts, "arp_type", arpTypeBox);

    arpDivBox.addItemList({"1/4", "1/8", "1/8T", "1/16", "1/16T", "1/32"}, 1);
    arpDivLabel.setText("Div", juce::dontSendNotification);
    arpDivLabel.setFont(juce::Font(juce::FontOptions(10.0f)));
    arpDivLabel.setColour(juce::Label::textColourId, juce::Colour(0xFF8B8B8B));
    arpDivLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(arpDivBox);
    addAndMakeVisible(arpDivLabel);
    arpDivAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(apvts, "arp_div", arpDivBox);

    setupKnob(chorusMixSlider, chorusMixLabel, "Chorus", "chorus_mix");
    chorusMixAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "chorus_mix", chorusMixSlider);

    setupKnob(reverbMixSlider, reverbMixLabel, "Reverb", "reverb_mix");
    reverbMixAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "reverb_mix", reverbMixSlider);

    // ── Main controls ───────────────────────────────────────────────────────

    setupKnob(fmDepthSlider, fmDepthLabel, "FM Depth", "op1_level");
    fmDepthAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "op1_level", fmDepthSlider);

    setupKnob(volumeSlider, volumeLabel, "Volume", "volume");
    volumeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "volume", volumeSlider);

    setupKnob(panSlider, panLabel, "Pan", "pan");
    panAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "pan", panSlider);

    setupKnob(cutoffSlider, cutoffLabel, "Cutoff", "filter_cutoff");
    cutoffAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "filter_cutoff", cutoffSlider);

    setupKnob(resonanceSlider, resonanceLabel, "Reso", "filter_resonance");
    resonanceAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "filter_resonance", resonanceSlider);

    setupKnob(filterOverdriveSlider, filterOverdriveLabel, "Drive", "filter_overdrive");
    filterOverdriveAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "filter_overdrive", filterOverdriveSlider);

    setupKnob(ampAttackSlider, ampAttackLabel, "Attack", "amp_attack");
    ampAttackAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "amp_attack", ampAttackSlider);

    setupKnob(ampDecaySlider, ampDecayLabel, "Decay", "amp_decay");
    ampDecayAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "amp_decay", ampDecaySlider);

    setupKnob(ampSustainSlider, ampSustainLabel, "Sustain", "amp_sustain");
    ampSustainAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "amp_sustain", ampSustainSlider);

    setupKnob(ampReleaseSlider, ampReleaseLabel, "Release", "amp_release");
    ampReleaseAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "amp_release", ampReleaseSlider);

    // Load SVG logo
    logoPath = juce::Drawable::parseSVGPath(
        "m 160.48533,215.58078 c -2.28382,-0.16186 -3.31294,-0.63164 -4.48063,-2.04533"
        " -1.2238,-1.48163 -1.41663,-2.57397 -1.2839,-7.27328 0.0646,-2.2874 0.0486,-4.26742"
        " -0.0356,-4.40004 -0.0842,-0.13263 -3.54631,-0.38543 -7.69365,-0.56179"
        " -7.73214,-0.3288 -9.49128,-0.45569 -16.14892,-1.1648 -4.08837,-0.43546"
        " -14.38146,-0.82212 -21.8188,-0.81962 -6.46485,0.002 -18.202826,0.60765"
        " -20.3869,1.05161 -3.353466,0.68166 -23.169564,1.05746 -28.629414,0.54295"
        " -2.6751,-0.25209 -3.68712,-0.2643 -3.83015,-0.0462 -0.10691,0.16302 -0.19621,0.84008"
        " -0.19843,1.50457 -0.005,1.53363 -0.42319,3.85294 -1.10305,6.11969"
        " -0.55386,1.84668 -1.31814,2.70291 -3.66351,4.10423 -3.00745,1.79692"
        " -7.53539,1.73915 -13.31014,-0.16982 -1.22002,-0.40331 -4.32377,-3.89183"
        " -5.39445,-6.06322 -0.7617,-1.54475 -0.72045,-0.6819 -0.91273,-19.08968"
        " -0.0458,-4.38165 0.14108,-5.51805 1.50091,-9.12812 0.3837,-1.01865"
        " 0.822,-2.30115 0.974,-2.85 0.29529,-1.0663 2.4216,-3.21474 3.64472,-3.68267"
        " 0.43581,-0.16672 1.5327,-0.15197 3.17894,0.0428 1.38245,0.16352 3.22792,0.35176"
        " 4.10105,0.4183 3.85338,0.29366 6.70023,1.01966 7.91063,2.01737 2.12989,1.75564"
        " 3.19589,4.20946 2.90476,6.68648 -0.0963,0.81955 -0.018,2.70994 0.17522,4.23103"
        " l 0.34933,2.74958 2.7967,0.15968 c 1.53818,0.0878 3.86825,0.30177 5.17794,0.47544"
        " 2.63026,0.34876 5.28106,0.33239 10.84792,-0.067 2.03729,-0.14617 5.371036,-0.31619"
        " 7.408328,-0.37783 7.900435,-0.23901 13.556831,-2.75124 15.519231,-6.89272"
        " 1.10985,-2.34223 1.06004,-2.50073 -1.1632,-3.70156 -2.11799,-1.14397"
        " -3.5531,-2.55099 -4.985071,-4.88749 l -0.947789,-1.54648 -0.478592,1.89277"
        " c -0.263226,1.04102 -0.759455,2.27177 -1.102732,2.73501 -0.343276,0.46323"
        " -0.624139,0.96596 -0.624139,1.11717 0,0.55885 -2.807169,3.7736 -4.21361,4.8254"
        " -1.815562,1.35776 -3.306422,2.00324 -5.840556,2.52874 -4.21335,0.87371"
        " -12.09245,-0.36849 -14.55742,-2.29509 -0.51226,-0.40038 -1.40522,-0.98866"
        " -1.98437,-1.3073 -1.5834,-0.87115 -2.85574,-1.67687 -3.65663,-2.31558"
        " -0.9902,-0.78968 -3.00051,-3.40496 -3.76298,-4.8956 -0.74759,-1.46303"
        " -1.63557,-3.23004 -1.9733,-3.92671 -0.57763,-1.18482 -0.56895,-1.37451"
        " 0.15377,-3.37972 0.44007,-1.22425 0.80012,-2.42167 0.80012,-2.66094"
        " 0,-0.67241 -4.25487,-4.64212 -5.38214,-5.00335 -0.63188,-0.20263"
        " -1.71679,-0.23274 -3.20396,-0.0887 -0.99194,0.0961 -2.33856,0.32536"
        " -2.99257,0.50942 -0.65401,0.18406 -1.41918,0.48227 -1.69948,0.66272"
        " -0.28031,0.18045 -0.67229,0.4807 -0.87108,0.66722 -0.19879,0.18653"
        " -0.56275,0.51848 -0.80879,0.73766 -0.24605,0.21919 -0.62234,0.55936"
        " -0.83622,0.75594 -0.60164,0.55476 -1.76698,1.48967 -2.30742,1.83871"
        " -1.54434,0.99749 -2.54168,1.68951 -3.68277,2.57457 -1.2432,0.96462"
        " -3.0157,2.64529 -4.05278,3.84653 -0.37394,0.4328 -0.67988,0.83117"
        " -0.67988,0.88525 0,0.14742 -0.59765,1.12587 -1.0103,1.6455"
        " -0.95853,1.20735 -2.16189,2.13481 -3.70387,2.84949 -0.58123,0.26796"
        " -1.3045,0.56037 -1.60737,0.6498 -1.08556,0.31934 -3.14899,0.32175"
        " -5.07517,0.005 -2.08783,-0.34311 -4.88534,-1.33281 -6.52916,-2.31822"
        " -0.42871,-0.25511 -1.0172,-0.61796 -1.30788,-0.80632 -0.29068,-0.18836"
        " -0.71751,-0.46468 -0.94851,-0.61394 -1.07081,-0.69247 -2.42852,-1.87516"
        " -3.56144,-3.09555 -1.44518,-1.55325 -2.70942,-3.55538 -3.09816,-4.87002"
        " -0.25453,-0.86393 -0.29145,-1.26198 -0.26223,-2.82747 0.03528,-1.88798"
        " 0.16331,-2.92689 0.62806,-5.0892 0.29485,-1.37022 0.64335,-2.7117"
        " 0.77444,-2.981 0.42636,-0.87398 2.51259,-3.43318 3.54998,-4.34442"
        " 0.41898,-0.36797 1.16864,-0.88864 1.66591,-1.15705 3.72288,-2.01002"
        " 7.98471,-1.1965 12.57962,2.41052 1.60563,1.25877 4.21271,4.05403"
        " 5.07981,5.44465 0.43767,0.70097 0.85059,1.33903 0.9176,1.4179"
        " 0.17817,0.2094 3.29748,-0.86497 4.51384,-1.55354 0.53515,-0.30346"
        " 1.12921,-0.70048 1.32012,-0.88226 0.19091,-0.18177 0.46177,-0.45755"
        " 0.60191,-0.61284 0.14014,-0.15528 0.40145,-0.4244 0.58068,-0.59803"
        " 0.17924,-0.17363 0.45328,-0.44736 0.60899,-0.60829 0.77645,-0.8026"
        " 2.03365,-1.99668 3.21473,-3.02373 0.65436,-0.56907 1.51149,-1.38469"
        " 1.90472,-1.81248 0.39324,-0.4278 1.00456,-1.11476 1.35851,-1.52658"
        " 0.35395,-0.41183 0.76573,-0.89264 0.91507,-1.06848 0.14934,-0.17584"
        " 0.41917,-0.46527 0.59962,-0.64318 0.18046,-0.17791 0.46329,-0.47632"
        " 0.62852,-0.66314 0.16523,-0.18682 0.44602,-0.50709 0.62398,-0.71171"
        " 0.17796,-0.20463 0.48556,-0.5783 0.68356,-0.8304 0.198,-0.2521"
        " 0.49983,-0.66677 0.67074,-0.9215 0.17091,-0.25473 0.44527,-0.67401"
        " 0.60969,-0.93173 0.16442,-0.25773 0.43159,-0.68569 0.59371,-0.95103"
        " 0.16212,-0.26534 0.40535,-0.69707 0.54052,-0.9594 0.51416,-0.99918"
        " 2.05827,-3.02301 3.37645,-4.3909 0.45344,-0.47068 1.10844,-1.10163"
        " 1.45557,-1.4021 1.41741,-1.22766 4.30098,-3.00891 6.12099,-3.7202"
        " 1.13134,-0.4422 2.77769,-0.89371 3.65856,-1.00333 0.38969,-0.0485"
        " 1.18338,-0.13983 1.76372,-0.20297 0.58034,-0.0631 1.22215,-0.14284"
        " 1.42623,-0.17719 0.20409,-0.0344 0.65993,-0.1094 1.01298,-0.16669"
        " 0.35306,-0.0573 0.80582,-0.12767 1.00614,-0.1564 0.20031,-0.0287"
        " 0.56289,-0.0878 0.80573,-0.13131 0.24284,-0.0435 0.64008,-0.1311"
        " 0.88276,-0.19467 0.24268,-0.0636 0.65297,-0.17921 0.91175,-0.25691"
        " 0.25878,-0.0777 0.67731,-0.21568 0.93007,-0.30662 0.25277,-0.0909"
        " 0.65756,-0.25726 0.89954,-0.36964 0.24199,-0.11238 0.62808,-0.32212"
        " 0.85798,-0.46608 0.22991,-0.14396 0.5737,-0.38662 0.76397,-0.53924"
        " 0.19027,-0.15262 0.50589,-0.43732 0.70137,-0.6327 0.19548,-0.19538"
        " 0.49032,-0.5348 0.6552,-0.75425 0.16488,-0.21946 0.41856,-0.6205"
        " 0.56373,-0.8912 0.14518,-0.2707 0.35655,-0.7288 0.46971,-1.018"
        " 0.11317,-0.2892 0.27225,-0.76832 0.35351,-1.06472 0.08126,-0.2964"
        " 0.20375,-0.80216 0.2722,-1.12389 0.06845,-0.32173 0.16839,-0.89109"
        " 0.22208,-1.26525 0.05369,-0.37416 0.12639,-1.0358 0.16156,-1.46807"
        " 0.03517,-0.43227 0.07934,-1.18764 0.09817,-1.6786 0.01883,-0.49095"
        " 0.04428,-1.36118 0.05656,-1.93162 0.01228,-0.57044 0.02477,-1.55523"
        " 0.02776,-2.18842 0.003,-0.6332 0.0016,-1.75445 -0.0031,-2.49167"
        " -0.0047,-0.73721 -0.02077,-2.05633 -0.03567,-2.93137 -0.0149,-0.87505"
        " -0.03706,-2.38314 -0.04923,-3.35131 -0.01217,-0.96817 -0.0282,-2.58034"
        " -0.03558,-3.5826 -0.0074,-1.00226 -0.01614,-2.66775 -0.01944,-3.70109"
        " -0.0033,-1.03334 -0.0029,-2.76758 0.0009,-3.85387 0.0038,-1.08629"
        " 0.01531,-2.88927 0.02557,-3.99774 0.01026,-1.10847 0.02271,-2.95235"
        " 0.02767,-4.10637 0.00496,-1.15402 0.00825,-3.06218 0.00731,-4.26435"
        " -0.00094,-1.20217 -0.00588,-3.16212 -0.01102,-4.37503 -0.00514,-1.21291"
        " -0.01577,-3.18645 -0.02363,-4.38767 -0.00786,-1.20122 -0.02288,-3.15593"
        " -0.03339,-4.34165 -0.01051,-1.18572 -0.02648,-3.08118 -0.03548,-4.23611"
        " -0.009,-1.15493 -0.02255,-2.98706 -0.0301,-4.10474 -0.00755,-1.11768"
        " -0.01685,-2.87526 -0.02067,-3.92817 -0.00382,-1.05291 0.00126,-2.73278"
        " 0.0113,-3.74319 0.01004,-1.01041 0.03101,-2.60129 0.04661,-3.57969"
        " 0.0156,-0.9784 0.03655,-2.47732 0.04656,-3.41873 0.01001,-0.94141"
        " 0.02112,-2.35345 0.02469,-3.27562 0.00357,-0.92217 -0.00158,-2.22262"
        " -0.01123,-3.12751 -0.00965,-0.90489 -0.02652,-2.097 -0.0375,-2.98457"
        " -0.01098,-0.88757 -0.03139,-1.96572 -0.04535,-2.83786 -0.01396,-0.87214"
        " -0.03543,-1.84193 -0.04773,-2.68936 -0.0123,-0.84743 -0.02793,-1.71253"
        " -0.03483,-2.52964 -0.0069,-0.81711 0.00241,-1.57426 0.02035,-2.3579"
        " 0.01794,-0.78364 0.04382,-1.43691 0.05761,-2.18612 0.01379,-0.74921"
        " 0.03009,-1.29285 0.03622,-2.00651 0.00613,-0.71366 -0.0083,-1.14548"
        " -0.03273,-1.8181 -0.02443,-0.67262 -0.06364,-1.00072 -0.08712,-1.63101"
        " -0.02348,-0.63029 -0.04593,-0.85733 -0.04988,-1.43599 -0.00395,-0.57866"
        " 0.02739,-0.71833 0.06974,-1.24348 0.04235,-0.52515 0.10889,-0.60418"
        " 0.21036,-1.05344 0.10147,-0.44926 0.22658,-0.50911 0.38751,-0.84099"
        " 0.16093,-0.33188 0.30564,-0.39132 0.51629,-0.65565 0.21065,-0.26433"
        " 0.35439,-0.28744 0.62346,-0.49141 0.26907,-0.20397 0.38691,-0.20761"
        " 0.72143,-0.35015 0.33452,-0.14254 0.43853,-0.12727 0.85553,-0.21569"
        " 0.417,-0.08842 0.49868,-0.05434 0.99673,-0.1148 0.49805,-0.06046"
        " 0.55467,-0.00905 1.10169,-0.04233 0.54702,-0.03328 0.5698,0.04339"
        " 1.14737,0.03368 0.57757,-0.00971 0.56076,0.0932 1.14214,0.10561"
        " 0.58138,0.01241 0.52624,0.13806 1.07774,0.1682 0.5515,0.03014"
        " 0.47812,0.17426 0.98222,0.22397 0.5041,0.04971 0.42279,0.20009"
        " 0.87288,0.27008 0.45009,0.06999 0.36475,0.21576 0.75433,0.30562"
        " 0.38958,0.08986 0.30558,0.22133 0.63331,0.33143 0.32773,0.1101"
        " 0.24726,0.2183 0.51126,0.34711 0.264,0.12881 0.19173,0.20813"
        " 0.38954,0.35415 0.19781,0.14602 0.13944,0.19209 0.27172,0.35176"
        " 0.13228,0.15967 0.09154,0.17155 0.16464,0.34106 0.0731,0.16951"
        " 0.0493,0.14866 0.07072,0.32048 0.02142,0.17182 0.01387,0.12418"
        " 0.01338,0.29223 -0.00049,0.16805 -0.01717,0.10204 -0.05031,0.26046"
        " -0.03314,0.15842 -0.04237,0.08488 -0.10181,0.22584 -0.05944,0.14096"
        " -0.06268,0.0732 -0.14597,0.18815 -0.08329,0.11495 -0.07981,0.06484"
        " -0.18451,0.15201 -0.1047,0.08717 -0.09567,0.05959 -0.21903,0.11734"
        " -0.12336,0.05775 -0.10915,0.0556 -0.24904,0.08975 -0.13989,0.03415"
        " -0.11949,0.05199 -0.27355,0.06779 -0.15406,0.0158 -0.12636,0.0484"
        " -0.29248,0.04953 -0.16612,0.00113 -0.13022,0.04401 -0.30683,0.03252"
        " -0.17661,-0.01149 -0.13136,0.03881 -0.31676,0.01657 -0.1854,-0.02224"
        " -0.12994,0.0329 -0.32198,0.00178 -0.19204,-0.03112 -0.1261,0.02642"
        " -0.32249,-0.01182 -0.19639,-0.03824 -0.12001,0.01943 -0.31857,-0.02409"
        " -0.19856,-0.04352 -0.1119,0.01201 -0.31049,-0.03492 -0.19859,-0.04691"
        " -0.10204,0.00426 -0.29858,-0.04428 -0.19654,-0.04844 -0.09066,-0.00376"
        " -0.28318,-0.05213 -0.1925,-0.04821 -0.07807,-0.01205 -0.26461,-0.05843"
        " -0.18656,-0.04625 -0.06458,-0.02056 -0.24317,-0.06313 -0.17882,-0.04261"
        " -0.05043,-0.0292 -0.21916,-0.0662 -0.16938,-0.03734 -0.03588,-0.03789"
        " -0.19288,-0.0676 -0.15833,-0.03047 -0.02116,-0.04654 -0.16461,-0.06732"
        " -0.14583,-0.02209 -0.00649,-0.05504 -0.13464,-0.06534 -0.13199,-0.01224"
        " 0.00797,-0.06329 -0.10324,-0.0563 -0.117,-0.00099 0.02203,-0.07118"
        " -0.07067,-0.0563 -0.10114,0.01091 0.03558,-0.07858 -0.03722,-0.04929"
        " -0.08442,0.02343 0.04845,-0.08536 -0.00322,-0.04069 -0.06699,0.03645"
        " 0.06049,-0.09144 0.02811,-0.01888 -0.03071,0.06364 0.07155,-0.09669"
        " 0.05864,-0.01888 -0.03071,0.06364 0.08146,-0.10097 0.08766,-0.00579"
        " -0.01216,0.07759 0.0901,-0.10414 0.11559,0.00867 0.00638,0.09158"
        " 0.10279,-0.10646 0.16682,0.04091 0.04271,0.11878 0.108,-0.10203"
        " 0.20932,0.07615 0.07687,0.14354 0.10725,-0.09679 0.24004,0.11203"
        " 0.10695,0.16387 0.09791,-0.07917 0.25019,0.12934 0.11985,0.17168"
        " 0.08871,-0.06626 0.25645,0.14572 0.131,0.17757 0.07615,-0.05019"
        " 0.2585,0.1608 0.14013,0.18126 0.05997,-0.03063 0.25602,0.17416"
        " 0.14699,0.18246 0.03987,-0.00721 0.24869,0.18539 0.15129,0.1809"
        " 0.01546,0.0205 0.23618,0.19409 0.1527,0.17627 -0.01382,0.05299"
        " 0.21819,0.19986 0.151,0.16824 -0.04858,0.09088 0.19439,0.20229"
        " 0.14589,0.15648 -0.08966,0.1343 0.16446,0.20099 0.13709,0.14066"
        " -0.13821,0.18383 0.12809,0.19556 0.12429,0.12042 -0.19574,0.23983"
        " 0.08496,0.18558 0.10716,0.0953 -0.26401,0.30316 0.03579,0.17065"
        " 0.02585,-0.01348 -0.57312,0.55504 -0.15673,0.09265 -0.01212,-0.0632"
        " -0.73528,0.67117 -0.24978,0.05479 -0.05651,-0.12021 -0.94855,0.81431"
        " -0.37301,0.00702 -0.11139,-0.19314 -1.24013,0.99726 -0.49829,-0.04663"
        " -0.18632,-0.28449 -1.6402,1.23322 -0.57602,-0.1263 -0.25328,-0.39211"
        " -2.20398,1.56464 -0.4737,-0.16455 -0.26214,-0.3591 -3.03582,2.05007"
        " -0.18135,-0.08433 -0.12646,-0.16792 -3.80116,2.63259 0.24972,-0.06208"
        " 0.14088,-0.14134 -3.90137,3.44045 0.62196,-0.24817 0.2859,-0.3531"
        " -3.05774,4.43346 0.86133,-0.40257 0.37112,-0.46138 -1.37995,5.58165"
        " 0.91085,-0.49426 0.38151,-0.51511 1.02419,6.86297 0.74891,-0.46222"
        " 0.30508,-0.46797 2.96691,8.27193 0.3985,-0.32663 0.18815,-0.34545"
        " 4.37558,9.80105 0.02798,-0.15015 0.04261,-0.17718 5.30565,11.43135"
        " -0.32155,0.0052 -0.40357,0.03412 5.78641,13.1325 -0.61353,0.11225"
        " -0.74905,0.19444 5.85586,14.89217 -0.84107,0.19231 -0.99417,0.31243"
        " 5.55885,16.68359 -0.99618,0.24489 -1.14768,0.38652 4.93978,18.48034"
        " -1.08007,0.27375 -1.21398,0.42488 4.03429,20.26138 -1.10256,0.27906"
        " -1.20857,0.42861 2.87234,21.98968 -1.06528,0.26636 -1.13218,0.39924"
        " 1.48622,23.60323 -0.96906,0.23612 -1.00228,0.34443 -0.10492,25.05051"
        " -0.81429,0.19205 -0.82629,0.27224 -1.8332,26.27656 -0.60552,0.13321"
        " -0.60801,0.19046 -3.57496,27.23788 -0.40095,0.07869 -0.40638,0.11919"
        " -5.37347,27.90228 -0.24125,0.03768 -0.25116,0.06511 -7.25052,28.24378"
        " -0.15408,0.01676 -0.16752,0.03452 -9.21121,28.24378");
}

LoogSynthEditor::~LoogSynthEditor() {}

void LoogSynthEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xFF1A1A2E));

    auto bounds = getLocalBounds();

    // Logo in bottom right
    if (!logoPath.isEmpty())
    {
        juce::Graphics::ScopedSaveState state(g);
        g.setColour(juce::Colour(0xFF2A3A5C));

        // Get path bounds and compute transform to fit desired area
        auto pathBounds = logoPath.getBoundsTransformed(juce::AffineTransform());
        float targetW = 350.0f;
        float targetH = 320.0f;
        float x = (float)bounds.getWidth() - targetW + 40.0f;
        float y = (float)bounds.getHeight() - targetH + 20.0f;

        // Scale to fit, then translate to position, then rotate slightly
        auto t = juce::AffineTransform::scale(
            targetW / pathBounds.getWidth(),
            targetH / pathBounds.getHeight(),
            pathBounds.getX(), pathBounds.getY())
            .translated(x - pathBounds.getX(), y - pathBounds.getY())
            .rotated(-0.1f, x + targetW * 0.5f, y + targetH * 0.5f);

        g.fillPath(logoPath, t);
    }

    // Section dividers
    g.setColour(juce::Colour(0xFF0F3460));
    g.drawLine(320.0f, 50.0f, 320.0f, (float)bounds.getHeight() - 10, 1.0f);
    g.drawLine(620.0f, 50.0f, 620.0f, (float)bounds.getHeight() - 10, 1.0f);

    // Title
    g.setColour(juce::Colour(0xFFEAEAEA));
    g.setFont(juce::Font(juce::FontOptions(20.0f, juce::Font::bold)));
    g.drawText("LOOGSYNTH", 15, 8, 200, 30, juce::Justification::centredLeft);
}

void LoogSynthEditor::resized()
{
    const int knobSize = 48;
    const int labelH = 14;
    const int topY = 55;

    auto placeKnob = [&](juce::Slider& slider, juce::Label& label, int x, int y, int size)
    {
        slider.setBounds(x, y, size, size);
        label.setBounds(x, y + size + 2, size, labelH);
    };

    // ── EDIT Section (0-320) ────────────────────────────────────────────────
    editSectionLabel.setBounds(10, topY, 100, 20);

    // Modulator envelope (row 1)
    placeKnob(modAttackSlider, modAttackLabel, 15, topY + 30, knobSize);
    placeKnob(modDecaySlider, modDecayLabel, 75, topY + 30, knobSize);

    // Carrier envelope (row 1)
    placeKnob(carAttackSlider, carAttackLabel, 155, topY + 30, knobSize);
    placeKnob(carDecaySlider, carDecayLabel, 215, topY + 30, knobSize);

    // Algorithm
    algorithmLabel.setBounds(15, topY + 115, 80, 14);
    algorithmBox.setBounds(15, topY + 130, 120, 22);

    // Randomize button
    randomizeButton.setBounds(145, topY + 130, 60, 22);

    // LFO
    placeKnob(lfoRateSlider, lfoRateLabel, 15, topY + 170, knobSize);
    placeKnob(lfoPDepthSlider, lfoPDepthLabel, 75, topY + 170, knobSize);

    // ── CONTROLS Section (320-620) ──────────────────────────────────────────
    controlSectionLabel.setBounds(330, topY, 100, 20);

    placeKnob(transposeSlider, transposeLabel, 335, topY + 30, knobSize);
    placeKnob(velocitySlider, velocityLabel, 395, topY + 30, knobSize);
    placeKnob(octaveSlider, octaveLabel, 455, topY + 30, knobSize);

    // Arp
    arpTypeLabel.setBounds(335, topY + 115, 80, 14);
    arpTypeBox.setBounds(335, topY + 130, 100, 22);
    arpDivLabel.setBounds(445, topY + 115, 80, 14);
    arpDivBox.setBounds(445, topY + 130, 100, 22);

    // Effects
    placeKnob(chorusMixSlider, chorusMixLabel, 335, topY + 170, knobSize);
    placeKnob(reverbMixSlider, reverbMixLabel, 395, topY + 170, knobSize);

    // ── Synth Controls (620+) ───────────────────────────────────────────────

    // Filter
    placeKnob(cutoffSlider, cutoffLabel, 640, topY + 30, 60);
    placeKnob(resonanceSlider, resonanceLabel, 640, topY + 120, knobSize);
    placeKnob(filterOverdriveSlider, filterOverdriveLabel, 700, topY + 120, knobSize);

    // Amp Envelope
    placeKnob(ampAttackSlider, ampAttackLabel, 640, topY + 200, knobSize);
    placeKnob(ampDecaySlider, ampDecayLabel, 700, topY + 200, knobSize);
    placeKnob(ampSustainSlider, ampSustainLabel, 760, topY + 200, knobSize);
    placeKnob(ampReleaseSlider, ampReleaseLabel, 820, topY + 200, knobSize);

    // FM / Volume / Pan
    placeKnob(fmDepthSlider, fmDepthLabel, 760, topY + 30, knobSize);
    placeKnob(volumeSlider, volumeLabel, 820, topY + 30, knobSize);
    placeKnob(panSlider, panLabel, 820, topY + 120, knobSize);
}

void LoogSynthEditor::setupKnob(juce::Slider& slider, juce::Label& label, const juce::String& text,
                                 const juce::String& paramId)
{
    slider.setSliderStyle(juce::Slider::RotaryHorizontalDrag);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 14);
    slider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xFFE94560));
    slider.setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0xFF3D3D50));
    slider.setColour(juce::Slider::thumbColourId, juce::Colour(0xFFEAEAEA));
    slider.setColour(juce::Slider::textBoxTextColourId, juce::Colour(0xFFEAEAEA));
    slider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(0xFF2C2C3E));
    slider.setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0xFF3D3D50));
    addAndMakeVisible(slider);

    label.setText(text, juce::dontSendNotification);
    label.setFont(juce::Font(juce::FontOptions(9.0f)));
    label.setColour(juce::Label::textColourId, juce::Colour(0xFF8B8B8B));
    label.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(label);

    auto* attachment = new juce::AudioProcessorValueTreeState::SliderAttachment(processorRef.apvts, paramId, slider);
    (void)attachment;
}
