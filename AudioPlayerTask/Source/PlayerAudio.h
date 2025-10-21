#pragma once
#include <JuceHeader.h>

class PlayerAudio
{
public:
    PlayerAudio();
    ~PlayerAudio();

    bool loadFile(const juce::File& file);
    void play();
    void pause();
    void stop();
    void restart();
    void toggleMute();
    void setLooping(bool shouldLoop);
    void setSpeed(double ratio);
    void setPosition(double pos);
    double getPosition() const;
    double getLength() const;
    void setGain(float gain);

    void prepareToPlay(int samplesPerBlockExpected, double sampleRate);
    void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill);
    void releaseResources();

private:
    juce::AudioFormatManager formatManager;
    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    juce::AudioTransportSource transportSource;
    juce::ResamplingAudioSource resampler{ &transportSource, false, 2 };

    bool muted = false;
    float lastGain = 1.0f;
};
