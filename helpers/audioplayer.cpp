#include "audioplayer.hpp"
#include <QUrl>


AudioPlayer::AudioPlayer() {
    QSoundEffect *click_sound = new QSoundEffect(this);
    click_sound->setSource(QUrl::fromLocalFile("res/click_sound.wav"));
    sounds.push_back(click_sound);

    QSoundEffect *error_sound = new QSoundEffect(this);
    error_sound->setSource(QUrl::fromLocalFile("res/error.wav"));
    sounds.push_back(error_sound);
}

void AudioPlayer::play_sound(unsigned short int sound_id) {
    if (sound_id < sounds.size()) {
        sounds[sound_id]->play();
    }
}
