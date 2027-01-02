#include "media/LaunchSoundPlayer.h"

#include <QFile>

using namespace Qt::StringLiterals;

#ifdef Q_OS_WIN
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <mmsystem.h>
#endif

namespace {

QByteArray loadWav(const QString &resourcePath)
{
    QFile file(resourcePath);
    if (!file.open(QIODevice::ReadOnly))
        return {};
    return file.readAll();
}

} // namespace

LaunchSoundPlayer::LaunchSoundPlayer(QObject *parent)
    : QObject(parent)
{
#ifdef Q_OS_WIN
    m_airBuffer = loadWav(u":/qt/qml/OpenNOW/res/sounds/launch-air.wav"_s);
    m_openBuffer = loadWav(u":/qt/qml/OpenNOW/res/sounds/launch-open.wav"_s);
#endif
}

LaunchSoundPlayer::~LaunchSoundPlayer()
{
    stopAll();
}

bool LaunchSoundPlayer::playBuffer(const QByteArray &buffer)
{
#ifdef Q_OS_WIN
    if (buffer.isEmpty())
        return false;
    // SND_MEMORY: pszSound points at the WAV image in memory; the buffer is a
    // member kept alive for the application's lifetime. winmm requests are
    // serviced asynchronously, so this never blocks the GUI thread beyond a
    // fast validation/copy. SND_NODEFAULT keeps silent failure when the
    // buffer cannot be played instead of substituting the default sound.
    return ::PlaySoundW(reinterpret_cast<LPCWSTR>(buffer.constData()), nullptr,
                        SND_MEMORY | SND_ASYNC | SND_NODEFAULT) != FALSE;
#else
    Q_UNUSED(buffer);
    return false;
#endif
}

void LaunchSoundPlayer::playAir()
{
    (void)playBuffer(m_airBuffer);
}

void LaunchSoundPlayer::playOpen()
{
    (void)playBuffer(m_openBuffer);
}

void LaunchSoundPlayer::stopAll()
{
#ifdef Q_OS_WIN
    ::PlaySoundW(nullptr, nullptr, 0);
#endif
}
