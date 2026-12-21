#ifndef TES3MP_EXTERN_OSG_FFMPEG_VIDEOPLAYER_LIBAVFORMATDEFINES_H
#define TES3MP_EXTERN_OSG_FFMPEG_VIDEOPLAYER_LIBAVFORMATDEFINES_H

extern "C"
{

#include <libavformat/version.h>

}

// The AVIO write_packet callback takes a const buffer starting with libavformat 61 (FFmpeg 7).
#define TES3MP_FFMPEG_CONST_WRITEPACKET (LIBAVFORMAT_VERSION_INT >= AV_VERSION_INT(61, 0, 100))

#endif
