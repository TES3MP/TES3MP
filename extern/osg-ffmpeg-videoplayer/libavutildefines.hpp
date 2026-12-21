#ifndef TES3MP_EXTERN_OSG_FFMPEG_VIDEOPLAYER_LIBAVUTILDEFINES_H
#define TES3MP_EXTERN_OSG_FFMPEG_VIDEOPLAYER_LIBAVUTILDEFINES_H

extern "C"
{

#include <libavutil/version.h>

}

// FFmpeg 5.1 replaced the 64-bit channel layout masks with AVChannelLayout.
#define TES3MP_FFMPEG_5_OR_GREATER (LIBAVUTIL_VERSION_INT >= AV_VERSION_INT(57, 28, 100))


#if TES3MP_FFMPEG_5_OR_GREATER
#define TES3MP_NB_CHANNELS(layout) ((layout).nb_channels)
#else
#define TES3MP_NB_CHANNELS(layout) (av_get_channel_layout_nb_channels(layout))
#endif

#endif
