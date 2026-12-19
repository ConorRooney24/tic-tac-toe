#pragma once

#include <QObject>
#include <QtMultimedia/QSoundEffect>
#include <vector>

#define AUDIO_CLICK 0
#define AUDIO_ERROR 1

class AudioPlayer : public QObject {
    public:
        AudioPlayer();

        void play_sound(unsigned short int sound_id);

    private:
        std::vector<QSoundEffect*> sounds;
};
