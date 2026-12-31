/*
 * /dev/hakios-mfc: the Exynos 9810/9820 hardware video codec for user space (bsd/dev/hakios.exynos_mfc.c, boot-arg mfc=5).
 * One client at a time:
 *   Decode: HAKIOS_MFC_OPEN + HAKIOS_MFC_DECODE.
 *   Encode: HAKIOS_MFC_ENC_OPEN (returns Annex B SPS+PPS) + HAKIOS_MFC_ENC_ENCODE (NV12 -> Annex B access unit).
 */
#ifndef _SYS_HAKIOS_MFC_H_
#define _SYS_HAKIOS_MFC_H_

#include <stdint.h>
#include <sys/ioccom.h>

#define HAKIOS_MFC_H264 0
#define HAKIOS_MFC_HEVC 1

struct hakios_mfc_open {
	uint32_t codec;                 /* in */
	uint32_t header_bytes;          /* in: Annex B with the parameter sets */
	uint64_t header;                /* in */
	uint32_t width, height;         /* out: the shown size */
	uint32_t flags;                 /* in: HAKIOS_MFC_ZERO_COPY to ask; out: HAKIOS_MFC_ZERO_COPY if frames are to be the client's surfaces */
	uint32_t stride;                /* out, zero copy: the bytes a row a surface must have, both planes */
	uint32_t rows;                  /* out, zero copy: the rows of luma it must have (with the extended pixels); half of them of chroma */
	uint32_t reserved;
};

struct hakios_mfc_decode {
	uint64_t stream;                /* in: one access unit, Annex B */
	uint32_t bytes;                 /* in: 0: drain */
	uint32_t tag;                   /* in: comes back with its frame */
	uint64_t y, uv;                 /* in: where a shown frame's planes go */
	uint32_t y_stride, uv_stride;   /* in */
	uint32_t shown;                 /* out: a frame was written */
	uint32_t shown_tag;             /* out */
	uint32_t width, height;         /* out */
	uint32_t finished;              /* out: drained */
	uint32_t room_width;            /* in: the most the planes above can hold; ERANGE if the picture is larger */
	uint32_t room_height;           /* in */
	uint32_t surface;               /* in, zero copy: the IOSurface (of the block's memory) this frame is decoded into */
	int32_t slot;                   /* out, zero copy: the slot it went to, -1 none. The client keeps a slot's surface until `used` no longer has its bit */
	int32_t shown_slot;             /* out, zero copy: the slot of the shown frame, instead of a copy into y and uv */
	uint32_t used;                  /* out, zero copy: the slots the firmware keeps */
};

struct hakios_mfc_enc_open {
	uint32_t codec;                 /* in: HAKIOS_MFC_H264 */
	uint32_t width;                 /* in: picture width (may be non-16-aligned, e.g. 886) */
	uint32_t height;                /* in: picture height (e.g. 1920) */
	uint32_t fps;                   /* in: frame rate (0 -> 30) */
	uint32_t bitrate;               /* in: target bitrate in bps (0 -> 8000000) */
	uint32_t gop;                   /* in: key frame interval (0 -> 60) */
	uint32_t profile;               /* in: 0=Baseline, 1=Main, 2=High */
	uint32_t level;                 /* in: H.264 level * 10 (e.g. 42, 51; 0 -> 51) */
	uint64_t header;                /* in: user buffer receiving Annex B SPS+PPS */
	uint32_t header_room;           /* in: capacity of header buffer */
	uint32_t header_bytes;          /* out: actual Annex B SPS+PPS size */
};

struct hakios_mfc_enc_frame {
	uint64_t y;                     /* in: NV12 luma plane user pointer */
	uint64_t uv;                    /* in: NV12 chroma plane user pointer */
	uint32_t y_stride;              /* in: luma bytes per row */
	uint32_t uv_stride;             /* in: chroma bytes per row */
	uint32_t flags;                 /* in: HAKIOS_MFC_ENC_FORCE_IDR */
	uint32_t tag;                   /* in: frame tag */
	uint64_t stream;                /* in: user buffer for Annex B output */
	uint32_t stream_room;           /* in: capacity of stream buffer */
	uint32_t stream_bytes;          /* out: actual Annex B bytes written */
	uint32_t slice_type;            /* out: 1=I, 2=P, 3=B, 4=SKIP */
	uint32_t ret_tag;               /* out: returned frame tag */
	uint32_t reserved;
};

#define HAKIOS_MFC_ZERO_COPY    1u
#define HAKIOS_MFC_DECODE_ORDER 2u      /* H.264 display_delay = 0: emit in decode order */
#define HAKIOS_MFC_ENC_FORCE_IDR 1u

#define HAKIOS_MFC_OPEN         _IOWR('M', 1, struct hakios_mfc_open)
#define HAKIOS_MFC_DECODE       _IOWR('M', 2, struct hakios_mfc_decode)
#define HAKIOS_MFC_ENC_OPEN     _IOWR('M', 3, struct hakios_mfc_enc_open)
#define HAKIOS_MFC_ENC_ENCODE   _IOWR('M', 4, struct hakios_mfc_enc_frame)

#endif /* _SYS_HAKIOS_MFC_H_ */
