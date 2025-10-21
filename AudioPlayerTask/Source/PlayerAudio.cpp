#include "PlayerAudio.h"

PlayerAudio::PlayerAudio()
{
    formatManager.registerBasicFormats();
}

PlayerAudio::~PlayerAudio()
{
    transportSource.stop();
    transportSource.setSource(nullptr);
}

bool PlayerAudio::loadFile(const juce::File& file)
{
    auto* reader = formatManager.createReaderFor(file);
    if (reader != nullptr)
    {
        readerSource.reset(new juce::AudioFormatReaderSource(reader, true));
        transportSource.setSource(readerSource.get(), 0, nullptr, reader->sampleRate);
        return true;
    }
    return false;
}

void PlayerAudio::play() { transportSource.start(); }
void PlayerAudio::pause() { transportSource.stop(); }
void PlayerAudio::stop() { transportSource.stop(); transportSource.setPosition(0.0); }
void PlayerAudio::restart() { transportSource.setPosition(0.0); transportSource.start(); }

void PlayerAudio::toggleMute()
{
    if (!muted) { lastGain = transportSource.getGain(); transportSource.setGain(0.0f); }
    else { transportSource.setGain(lastGain); }
    muted = !muted;
}

void PlayerAudio::setLooping(bool shouldLoop)
{
    if (readerSource) readerSource->setLooping(shouldLoop);
}

void PlayerAudio::setSpeed(double ratio)
{
    resampler.setResamplingRatio(1.0 / ratio);
}

void PlayerAudio::setPosition(double pos)
{
    transportSource.setPosition(pos);
}

double PlayerAudio::getPosition() const { return transportSource.getCurrentPosition(); }
double PlayerAudio::getLength() const { return transportSource.getLengthInSeconds(); }

void PlayerAudio::setGain(float gain) { transportSource.setGain(gain); }

void PlayerAudio::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
    resampler.prepareToPlay(samplesPerBlockExpected, sampleRate);
}

void PlayerAudio::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    resampler.getNextAudioBlock(bufferToFill);
}

void PlayerAudio::releaseResources()
{
    resampler.releaseResources();
}
