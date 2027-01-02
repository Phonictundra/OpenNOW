#pragma once

#include <QByteArray>
#include <QObject>

// Plays the two short launch-animation WAVs on Windows via winmm PlaySound
// (SND_MEMORY | SND_ASYNC | SND_NODEFAULT). This avoids creating QSoundEffect
// objects, whose first access enumerates audio endpoints through QtMultimedia
// on the GUI thread and can stall startup for seconds on machines with slow
// audio endpoints (observed with VB-Audio Virtual Cable).
// On other platforms these methods are no-ops; the QML side falls back to
// SoundEffect there. WAV buffers are loaded once and kept alive for the whole
// application lifetime, as required for asynchronous SND_MEMORY playback.
class LaunchSoundPlayer final : public QObject
{
    Q_OBJECT

public:
    explicit LaunchSoundPlayer(QObject *parent = nullptr);
    ~LaunchSoundPlayer() override;

    Q_INVOKABLE void playAir();
    Q_INVOKABLE void playOpen();
    Q_INVOKABLE void stopAll();

private:
    [[nodiscard]] bool playBuffer(const QByteArray &buffer);

    QByteArray m_airBuffer;
    QByteArray m_openBuffer;
};
