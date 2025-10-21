#include "PlayerGUI.h"

PlayerGUI::PlayerGUI()
{
    for (auto* b : { &loadButton, &playButton, &pauseButton, &stopButton, &muteButton })
    {
        addAndMakeVisible(b);
        b->addListener(this);
    }

    addAndMakeVisible(volumeSlider);
    volumeSlider.setRange(0.0, 1.0, 0.01);
    volumeSlider.setValue(0.5);
    volumeSlider.addListener(this);

    addAndMakeVisible(speedSlider);
    speedSlider.setRange(0.5, 2.0, 0.1);
    speedSlider.setValue(1.0);
    speedSlider.addListener(this);
}

PlayerGUI::~PlayerGUI() {}

void PlayerGUI::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
    playerAudio.prepareToPlay(samplesPerBlockExpected, sampleRate);
}

void PlayerGUI::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    playerAudio.getNextAudioBlock(bufferToFill);
}

void PlayerGUI::releaseResources()
{
    playerAudio.releaseResources();
}

void PlayerGUI::resized()
{
    int y = 20;
    loadButton.setBounds(20, y, 80, 30);
    playButton.setBounds(110, y, 60, 30);
    pauseButton.setBounds(180, y, 60, 30);
    stopButton.setBounds(250, y, 60, 30);
    muteButton.setBounds(320, y, 60, 30);

    y += 50;
    volumeSlider.setBounds(20, y, getWidth() - 40, 30);
    y += 50;
    speedSlider.setBounds(20, y, getWidth() - 40, 30);
}

void PlayerGUI::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colours::darkslategrey);
}

void PlayerGUI::buttonClicked(juce::Button* b)
{
    if (b == &loadButton)
    {
         chooser.reset(new juce::FileChooser("Select Audio File", juce::File(), "*.wav;*.mp3"));
        chooser->launchAsync(juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
            [this](const juce::FileChooser& fc)
            {
                auto file = fc.getResult();
                playerAudio.loadFile(file);
            });
    }
    else if (b == &playButton) playerAudio.play();
    else if (b == &pauseButton) playerAudio.pause();
    else if (b == &stopButton) playerAudio.stop();
    else if (b == &muteButton) playerAudio.toggleMute();
}

void PlayerGUI::sliderValueChanged(juce::Slider* s)
{
    if (s == &volumeSlider)
        playerAudio.setGain((float)s->getValue());
    else if (s == &speedSlider)
        playerAudio.setSpeed(s->getValue());
}
