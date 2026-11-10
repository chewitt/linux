// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright (C) 2018 BayLibre, SAS
 * Author: Maxime Jourdan <mjourdan@baylibre.com>
 *
 * Per-compatible decoder capabilities and firmware.
 */

#include "amvdec_platform.h"
#include "amvdec_tee.h"
#include "amvdec.h"

#include "amvdec_1.h"
#include "amvdec_hevc.h"
#include "codec_av1.h"
#include "codec_mpeg12.h"
#include "codec_vc1.h"
#include "codec_h264.h"
#include "codec_hevc.h"
#include "codec_vp9.h"

#define AMVDEC_H264_PROFILES (BIT(V4L2_MPEG_VIDEO_H264_PROFILE_BASELINE) | \
	BIT(V4L2_MPEG_VIDEO_H264_PROFILE_CONSTRAINED_BASELINE) | \
	BIT(V4L2_MPEG_VIDEO_H264_PROFILE_MAIN) | \
	BIT(V4L2_MPEG_VIDEO_H264_PROFILE_HIGH))

#define AMVDEC_VC1_PROFILES (BIT(V4L2_MPEG_VIDEO_VC1_PROFILE_SIMPLE) | \
	BIT(V4L2_MPEG_VIDEO_VC1_PROFILE_MAIN) | \
	BIT(V4L2_MPEG_VIDEO_VC1_PROFILE_ADVANCED))

static const struct amvdec_format amvdec_formats_gxbb[] = {
	{
		.pixfmt = V4L2_PIX_FMT_H264_SLICE,
		.profile_ctrl = V4L2_CID_MPEG_VIDEO_H264_PROFILE,
		.default_profile = V4L2_MPEG_VIDEO_H264_PROFILE_MAIN,
		.level_ctrl = V4L2_CID_MPEG_VIDEO_H264_LEVEL,
		.default_level = V4L2_MPEG_VIDEO_H264_LEVEL_4_1,
		.profiles = AMVDEC_H264_PROFILES,
		.max_level = V4L2_MPEG_VIDEO_H264_LEVEL_4_2,
		.max_bit_depth = 8,
		.min_buffers = 16,
		.max_buffers = 32,
		.max_width = 1920,
		.max_height = 1088,
		.vdec_ops = &meson_amvdec_1_ops,
		.codec_ops = &meson_amvdec_codec_h264_multi_ops,
		.firmware_path = "meson/vdec/gxl_h264_multi.bin",
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	}, {
		.pixfmt = V4L2_PIX_FMT_HEVC_SLICE,
		.profile_ctrl = V4L2_CID_MPEG_VIDEO_HEVC_PROFILE,
		.default_profile = V4L2_MPEG_VIDEO_HEVC_PROFILE_MAIN,
		.profiles = BIT(V4L2_MPEG_VIDEO_HEVC_PROFILE_MAIN) |
			    BIT(V4L2_MPEG_VIDEO_HEVC_PROFILE_MAIN_10),
		.min_buffers = 16,
		.max_buffers = 24,
		.max_width = 4096,
		.max_height = 2304,
		.max_bit_depth = 10,
		.vdec_ops = &meson_amvdec_hevc_ops,
		.codec_ops = &meson_amvdec_codec_hevc_ops,
		.firmware_path = "meson/vdec/gxl_hevc.bin",
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	}, {
		.pixfmt = V4L2_PIX_FMT_MPEG2_SLICE,
		.min_buffers = 2,
		.max_buffers = 24,
		.max_width = 1920,
		.max_height = 1088,
		.vdec_ops = &meson_amvdec_1_ops,
		.codec_ops = &meson_amvdec_codec_mpeg12_sl_ops,
		.firmware_path = "meson/vdec/gxl_mpeg12_multi.bin",
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	}, {
		.pixfmt = V4L2_PIX_FMT_VC1_SLICE,
		.profile_ctrl = V4L2_CID_MPEG_VIDEO_VC1_PROFILE,
		.default_profile = V4L2_MPEG_VIDEO_VC1_PROFILE_ADVANCED,
		.level_ctrl = V4L2_CID_MPEG_VIDEO_VC1_LEVEL,
		.default_level = V4L2_MPEG_VIDEO_VC1_LEVEL_3,
		.profiles = AMVDEC_VC1_PROFILES,
		.max_level = V4L2_MPEG_VIDEO_VC1_LEVEL_3,
		.min_buffers = 4,
		.max_buffers = 24,
		.max_width = 1920,
		.max_height = 1088,
		.vdec_ops = &meson_amvdec_1_ops,
		.codec_ops = &meson_amvdec_codec_vc1_ops,
		.firmware_path = "amrisc/amrisc_vc1.bin",
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	},
};

static const struct amvdec_format amvdec_formats_gxl[] = {
	{
		.pixfmt = V4L2_PIX_FMT_H264_SLICE,
		.profile_ctrl = V4L2_CID_MPEG_VIDEO_H264_PROFILE,
		.default_profile = V4L2_MPEG_VIDEO_H264_PROFILE_MAIN,
		.level_ctrl = V4L2_CID_MPEG_VIDEO_H264_LEVEL,
		.default_level = V4L2_MPEG_VIDEO_H264_LEVEL_4_1,
		.profiles = AMVDEC_H264_PROFILES,
		.max_level = V4L2_MPEG_VIDEO_H264_LEVEL_5_1,
		.max_bit_depth = 8,
		.min_buffers = 16,
		.max_buffers = 32,
		.max_width = 3840,
		.max_height = 2160,
		.vdec_ops = &meson_amvdec_1_ops,
		.codec_ops = &meson_amvdec_codec_h264_multi_ops,
		.firmware_path = "meson/vdec/gxl_h264_multi.bin",
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	}, {
		.pixfmt = V4L2_PIX_FMT_HEVC_SLICE,
		.profile_ctrl = V4L2_CID_MPEG_VIDEO_HEVC_PROFILE,
		.default_profile = V4L2_MPEG_VIDEO_HEVC_PROFILE_MAIN,
		.profiles = BIT(V4L2_MPEG_VIDEO_HEVC_PROFILE_MAIN) |
			    BIT(V4L2_MPEG_VIDEO_HEVC_PROFILE_MAIN_10),
		.min_buffers = 16,
		.max_buffers = 24,
		.max_width = 4096,
		.max_height = 2304,
		.max_bit_depth = 10,
		.vdec_ops = &meson_amvdec_hevc_ops,
		.codec_ops = &meson_amvdec_codec_hevc_ops,
		.firmware_path = "meson/vdec/gxl_hevc.bin",
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M,
				 V4L2_PIX_FMT_AM21B, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	}, {
		.pixfmt = V4L2_PIX_FMT_MPEG2_SLICE,
		.min_buffers = 2,
		.max_buffers = 24,
		.max_width = 1920,
		.max_height = 1088,
		.vdec_ops = &meson_amvdec_1_ops,
		.codec_ops = &meson_amvdec_codec_mpeg12_sl_ops,
		.firmware_path = "meson/vdec/gxl_mpeg12_multi.bin",
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	}, {
		.pixfmt = V4L2_PIX_FMT_VC1_SLICE,
		.profile_ctrl = V4L2_CID_MPEG_VIDEO_VC1_PROFILE,
		.default_profile = V4L2_MPEG_VIDEO_VC1_PROFILE_ADVANCED,
		.level_ctrl = V4L2_CID_MPEG_VIDEO_VC1_LEVEL,
		.default_level = V4L2_MPEG_VIDEO_VC1_LEVEL_3,
		.profiles = AMVDEC_VC1_PROFILES,
		.max_level = V4L2_MPEG_VIDEO_VC1_LEVEL_3,
		.min_buffers = 4,
		.max_buffers = 24,
		.max_width = 1920,
		.max_height = 1088,
		.vdec_ops = &meson_amvdec_1_ops,
		.codec_ops = &meson_amvdec_codec_vc1_ops,
		.firmware_path = "amrisc/amrisc_vc1.bin",
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	}, {
		.pixfmt = V4L2_PIX_FMT_VP9_FRAME,
		.profile_ctrl = V4L2_CID_MPEG_VIDEO_VP9_PROFILE,
		.default_profile = V4L2_MPEG_VIDEO_VP9_PROFILE_0,
		.profiles = BIT(V4L2_MPEG_VIDEO_VP9_PROFILE_0) |
			    BIT(V4L2_MPEG_VIDEO_VP9_PROFILE_2),
		.max_bit_depth = 10,
		.min_buffers = 16,
		.max_buffers = 24,
		.max_width = 3840,
		.max_height = 2160,
		.vdec_ops = &meson_amvdec_hevc_ops,
		.codec_ops = &meson_amvdec_codec_vp9_ops,
		.firmware_path = "meson/vdec/gxl_vp9.bin",
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M,
				 V4L2_PIX_FMT_AM21B, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	},
};

static const struct amvdec_format amvdec_formats_gxlx[] = {
	{
		.pixfmt = V4L2_PIX_FMT_H264_SLICE,
		.profile_ctrl = V4L2_CID_MPEG_VIDEO_H264_PROFILE,
		.default_profile = V4L2_MPEG_VIDEO_H264_PROFILE_MAIN,
		.level_ctrl = V4L2_CID_MPEG_VIDEO_H264_LEVEL,
		.default_level = V4L2_MPEG_VIDEO_H264_LEVEL_4_1,
		.profiles = AMVDEC_H264_PROFILES,
		.max_level = V4L2_MPEG_VIDEO_H264_LEVEL_4_2,
		.max_bit_depth = 8,
		.min_buffers = 16,
		.max_buffers = 32,
		.max_width = 1920,
		.max_height = 1088,
		.vdec_ops = &meson_amvdec_1_ops,
		.codec_ops = &meson_amvdec_codec_h264_multi_ops,
		.firmware_path = "meson/vdec/gxl_h264_multi.bin",
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	}, {
		.pixfmt = V4L2_PIX_FMT_HEVC_SLICE,
		.profile_ctrl = V4L2_CID_MPEG_VIDEO_HEVC_PROFILE,
		.default_profile = V4L2_MPEG_VIDEO_HEVC_PROFILE_MAIN,
		.profiles = BIT(V4L2_MPEG_VIDEO_HEVC_PROFILE_MAIN) |
			    BIT(V4L2_MPEG_VIDEO_HEVC_PROFILE_MAIN_10),
		.min_buffers = 16,
		.max_buffers = 24,
		.max_width = 4096,
		.max_height = 2304,
		.max_bit_depth = 10,
		.vdec_ops = &meson_amvdec_hevc_ops,
		.codec_ops = &meson_amvdec_codec_hevc_ops,
		.firmware_path = "meson/vdec/gxl_hevc.bin",
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	}, {
		.pixfmt = V4L2_PIX_FMT_MPEG2_SLICE,
		.min_buffers = 2,
		.max_buffers = 24,
		.max_width = 1920,
		.max_height = 1088,
		.vdec_ops = &meson_amvdec_1_ops,
		.codec_ops = &meson_amvdec_codec_mpeg12_sl_ops,
		.firmware_path = "meson/vdec/gxl_mpeg12_multi.bin",
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	}, {
		.pixfmt = V4L2_PIX_FMT_VC1_SLICE,
		.profile_ctrl = V4L2_CID_MPEG_VIDEO_VC1_PROFILE,
		.default_profile = V4L2_MPEG_VIDEO_VC1_PROFILE_ADVANCED,
		.level_ctrl = V4L2_CID_MPEG_VIDEO_VC1_LEVEL,
		.default_level = V4L2_MPEG_VIDEO_VC1_LEVEL_3,
		.profiles = AMVDEC_VC1_PROFILES,
		.max_level = V4L2_MPEG_VIDEO_VC1_LEVEL_3,
		.min_buffers = 4,
		.max_buffers = 24,
		.max_width = 1920,
		.max_height = 1088,
		.vdec_ops = &meson_amvdec_1_ops,
		.codec_ops = &meson_amvdec_codec_vc1_ops,
		.firmware_path = "amrisc/amrisc_vc1.bin",
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	},
};

static const struct amvdec_format amvdec_formats_gxm[] = {
	{
		.pixfmt = V4L2_PIX_FMT_H264_SLICE,
		.profile_ctrl = V4L2_CID_MPEG_VIDEO_H264_PROFILE,
		.default_profile = V4L2_MPEG_VIDEO_H264_PROFILE_MAIN,
		.level_ctrl = V4L2_CID_MPEG_VIDEO_H264_LEVEL,
		.default_level = V4L2_MPEG_VIDEO_H264_LEVEL_4_1,
		.profiles = AMVDEC_H264_PROFILES,
		.max_level = V4L2_MPEG_VIDEO_H264_LEVEL_5_1,
		.max_bit_depth = 8,
		.min_buffers = 16,
		.max_buffers = 32,
		.max_width = 3840,
		.max_height = 2160,
		.vdec_ops = &meson_amvdec_1_ops,
		.codec_ops = &meson_amvdec_codec_h264_multi_ops,
		.firmware_path = "meson/vdec/gxm_h264_multi.bin",
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	}, {
		.pixfmt = V4L2_PIX_FMT_HEVC_SLICE,
		.profile_ctrl = V4L2_CID_MPEG_VIDEO_HEVC_PROFILE,
		.default_profile = V4L2_MPEG_VIDEO_HEVC_PROFILE_MAIN,
		.profiles = BIT(V4L2_MPEG_VIDEO_HEVC_PROFILE_MAIN) |
			    BIT(V4L2_MPEG_VIDEO_HEVC_PROFILE_MAIN_10),
		.min_buffers = 16,
		.max_buffers = 24,
		.max_width = 4096,
		.max_height = 2304,
		.max_bit_depth = 10,
		.vdec_ops = &meson_amvdec_hevc_ops,
		.codec_ops = &meson_amvdec_codec_hevc_ops,
		.firmware_path = "meson/vdec/gxl_hevc.bin",
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M,
				 V4L2_PIX_FMT_AM21B, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	}, {
		.pixfmt = V4L2_PIX_FMT_MPEG2_SLICE,
		.min_buffers = 2,
		.max_buffers = 24,
		.max_width = 1920,
		.max_height = 1088,
		.vdec_ops = &meson_amvdec_1_ops,
		.codec_ops = &meson_amvdec_codec_mpeg12_sl_ops,
		.firmware_path = "meson/vdec/gxl_mpeg12_multi.bin",
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	}, {
		.pixfmt = V4L2_PIX_FMT_VC1_SLICE,
		.profile_ctrl = V4L2_CID_MPEG_VIDEO_VC1_PROFILE,
		.default_profile = V4L2_MPEG_VIDEO_VC1_PROFILE_ADVANCED,
		.level_ctrl = V4L2_CID_MPEG_VIDEO_VC1_LEVEL,
		.default_level = V4L2_MPEG_VIDEO_VC1_LEVEL_3,
		.profiles = AMVDEC_VC1_PROFILES,
		.max_level = V4L2_MPEG_VIDEO_VC1_LEVEL_3,
		.min_buffers = 4,
		.max_buffers = 24,
		.max_width = 1920,
		.max_height = 1088,
		.vdec_ops = &meson_amvdec_1_ops,
		.codec_ops = &meson_amvdec_codec_vc1_ops,
		.firmware_path = "amrisc/amrisc_vc1.bin",
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	}, {
		.pixfmt = V4L2_PIX_FMT_VP9_FRAME,
		.profile_ctrl = V4L2_CID_MPEG_VIDEO_VP9_PROFILE,
		.default_profile = V4L2_MPEG_VIDEO_VP9_PROFILE_0,
		.profiles = BIT(V4L2_MPEG_VIDEO_VP9_PROFILE_0) |
			    BIT(V4L2_MPEG_VIDEO_VP9_PROFILE_2),
		.max_bit_depth = 10,
		.min_buffers = 16,
		.max_buffers = 24,
		.max_width = 3840,
		.max_height = 2160,
		.vdec_ops = &meson_amvdec_hevc_ops,
		.codec_ops = &meson_amvdec_codec_vp9_ops,
		.firmware_path = "meson/vdec/gxl_vp9.bin",
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M,
				 V4L2_PIX_FMT_AM21B, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	},
};

static const struct amvdec_format amvdec_formats_g12a[] = {
	{
		.pixfmt = V4L2_PIX_FMT_H264_SLICE,
		.profile_ctrl = V4L2_CID_MPEG_VIDEO_H264_PROFILE,
		.default_profile = V4L2_MPEG_VIDEO_H264_PROFILE_MAIN,
		.level_ctrl = V4L2_CID_MPEG_VIDEO_H264_LEVEL,
		.default_level = V4L2_MPEG_VIDEO_H264_LEVEL_4_1,
		.profiles = AMVDEC_H264_PROFILES,
		.max_level = V4L2_MPEG_VIDEO_H264_LEVEL_5_1,
		.max_bit_depth = 8,
		.min_buffers = 16,
		.max_buffers = 32,
		.max_width = 3840,
		.max_height = 2160,
		.vdec_ops = &meson_amvdec_1_ops,
		.codec_ops = &meson_amvdec_codec_h264_multi_ops,
		.firmware_path = "meson/vdec/g12a_h264_multi.bin",
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	}, {
		.pixfmt = V4L2_PIX_FMT_HEVC_SLICE,
		.profile_ctrl = V4L2_CID_MPEG_VIDEO_HEVC_PROFILE,
		.default_profile = V4L2_MPEG_VIDEO_HEVC_PROFILE_MAIN,
		.profiles = BIT(V4L2_MPEG_VIDEO_HEVC_PROFILE_MAIN) |
			    BIT(V4L2_MPEG_VIDEO_HEVC_PROFILE_MAIN_10),
		.max_bit_depth = 10,
		.min_buffers = 16,
		.max_buffers = 24,
		.max_width = 4096,
		.max_height = 2304,
		.vdec_ops = &meson_amvdec_hevc_ops,
		.codec_ops = &meson_amvdec_codec_hevc_ops,
		.firmware_path = "meson/vdec/g12a_hevc_mmu.bin",
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M,
				 V4L2_PIX_FMT_AM21C, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	}, {
		.pixfmt = V4L2_PIX_FMT_MPEG2_SLICE,
		.min_buffers = 2,
		.max_buffers = 24,
		.max_width = 1920,
		.max_height = 1088,
		.vdec_ops = &meson_amvdec_1_ops,
		.codec_ops = &meson_amvdec_codec_mpeg12_sl_ops,
		.firmware_path = "meson/vdec/gxl_mpeg12_multi.bin",
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	}, {
		.pixfmt = V4L2_PIX_FMT_VC1_SLICE,
		.profile_ctrl = V4L2_CID_MPEG_VIDEO_VC1_PROFILE,
		.default_profile = V4L2_MPEG_VIDEO_VC1_PROFILE_ADVANCED,
		.level_ctrl = V4L2_CID_MPEG_VIDEO_VC1_LEVEL,
		.default_level = V4L2_MPEG_VIDEO_VC1_LEVEL_3,
		.profiles = AMVDEC_VC1_PROFILES,
		.max_level = V4L2_MPEG_VIDEO_VC1_LEVEL_3,
		.min_buffers = 4,
		.max_buffers = 24,
		.max_width = 1920,
		.max_height = 1088,
		.vdec_ops = &meson_amvdec_1_ops,
		.codec_ops = &meson_amvdec_codec_vc1_ops,
		.firmware_path = "amrisc/amrisc_vc1.bin",
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	}, {
		.pixfmt = V4L2_PIX_FMT_VP9_FRAME,
		.profile_ctrl = V4L2_CID_MPEG_VIDEO_VP9_PROFILE,
		.default_profile = V4L2_MPEG_VIDEO_VP9_PROFILE_0,
		.profiles = BIT(V4L2_MPEG_VIDEO_VP9_PROFILE_0) |
			    BIT(V4L2_MPEG_VIDEO_VP9_PROFILE_2),
		.max_bit_depth = 10,
		.min_buffers = 16,
		.max_buffers = 24,
		.max_width = 3840,
		.max_height = 2160,
		.vdec_ops = &meson_amvdec_hevc_ops,
		.codec_ops = &meson_amvdec_codec_vp9_ops,
		.firmware_path = "meson/vdec/g12a_vp9.bin",
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M,
				 V4L2_PIX_FMT_AM21C, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	},
};

static const struct amvdec_format amvdec_formats_sm1[] = {
	{
		.pixfmt = V4L2_PIX_FMT_H264_SLICE,
		.profile_ctrl = V4L2_CID_MPEG_VIDEO_H264_PROFILE,
		.default_profile = V4L2_MPEG_VIDEO_H264_PROFILE_MAIN,
		.level_ctrl = V4L2_CID_MPEG_VIDEO_H264_LEVEL,
		.default_level = V4L2_MPEG_VIDEO_H264_LEVEL_4_1,
		.profiles = AMVDEC_H264_PROFILES,
		.max_level = V4L2_MPEG_VIDEO_H264_LEVEL_5_1,
		.max_bit_depth = 8,
		.min_buffers = 16,
		.max_buffers = 32,
		.max_width = 3840,
		.max_height = 2160,
		.vdec_ops = &meson_amvdec_1_ops,
		.codec_ops = &meson_amvdec_codec_h264_multi_ops,
		.firmware_path = "meson/vdec/sm1_h264_multi.bin",
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	}, {
		.pixfmt = V4L2_PIX_FMT_HEVC_SLICE,
		.profile_ctrl = V4L2_CID_MPEG_VIDEO_HEVC_PROFILE,
		.default_profile = V4L2_MPEG_VIDEO_HEVC_PROFILE_MAIN,
		.profiles = BIT(V4L2_MPEG_VIDEO_HEVC_PROFILE_MAIN) |
			    BIT(V4L2_MPEG_VIDEO_HEVC_PROFILE_MAIN_10),
		.max_bit_depth = 10,
		.min_buffers = 16,
		.max_buffers = 24,
		.max_width = 4096,
		.max_height = 2304,
		.vdec_ops = &meson_amvdec_hevc_ops,
		.codec_ops = &meson_amvdec_codec_hevc_ops,
		.firmware_path = "meson/vdec/sm1_hevc_mmu.bin",
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M,
				 V4L2_PIX_FMT_AM21C, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	}, {
		.pixfmt = V4L2_PIX_FMT_MPEG2_SLICE,
		.min_buffers = 2,
		.max_buffers = 24,
		.max_width = 1920,
		.max_height = 1088,
		.vdec_ops = &meson_amvdec_1_ops,
		.codec_ops = &meson_amvdec_codec_mpeg12_sl_ops,
		.firmware_path = "meson/vdec/gxl_mpeg12_multi.bin",
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	}, {
		.pixfmt = V4L2_PIX_FMT_VC1_SLICE,
		.profile_ctrl = V4L2_CID_MPEG_VIDEO_VC1_PROFILE,
		.default_profile = V4L2_MPEG_VIDEO_VC1_PROFILE_ADVANCED,
		.level_ctrl = V4L2_CID_MPEG_VIDEO_VC1_LEVEL,
		.default_level = V4L2_MPEG_VIDEO_VC1_LEVEL_3,
		.profiles = AMVDEC_VC1_PROFILES,
		.max_level = V4L2_MPEG_VIDEO_VC1_LEVEL_3,
		.min_buffers = 4,
		.max_buffers = 24,
		.max_width = 1920,
		.max_height = 1088,
		.vdec_ops = &meson_amvdec_1_ops,
		.codec_ops = &meson_amvdec_codec_vc1_ops,
		.firmware_path = "amrisc/amrisc_vc1.bin",
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	}, {
		.pixfmt = V4L2_PIX_FMT_VP9_FRAME,
		.profile_ctrl = V4L2_CID_MPEG_VIDEO_VP9_PROFILE,
		.default_profile = V4L2_MPEG_VIDEO_VP9_PROFILE_0,
		.profiles = BIT(V4L2_MPEG_VIDEO_VP9_PROFILE_0) |
			    BIT(V4L2_MPEG_VIDEO_VP9_PROFILE_2),
		.max_bit_depth = 10,
		.min_buffers = 16,
		.max_buffers = 24,
		.max_width = 3840,
		.max_height = 2160,
		.vdec_ops = &meson_amvdec_hevc_ops,
		.codec_ops = &meson_amvdec_codec_vp9_ops,
		.firmware_path = "meson/vdec/sm1_vp9_mmu.bin",
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M,
				 V4L2_PIX_FMT_AM21C, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	},
};

static const struct amvdec_format amvdec_formats_s4[] = {
	{
		.pixfmt = V4L2_PIX_FMT_H264_SLICE,
		.profile_ctrl = V4L2_CID_MPEG_VIDEO_H264_PROFILE,
		.default_profile = V4L2_MPEG_VIDEO_H264_PROFILE_MAIN,
		.level_ctrl = V4L2_CID_MPEG_VIDEO_H264_LEVEL,
		.default_level = V4L2_MPEG_VIDEO_H264_LEVEL_4_1,
		.profiles = AMVDEC_H264_PROFILES,
		.max_level = V4L2_MPEG_VIDEO_H264_LEVEL_5_1,
		.max_bit_depth = 8,
		.min_buffers = 16,
		.max_buffers = 32,
		.max_width = 3840,
		.max_height = 2160,
		.vdec_ops = &meson_amvdec_1_ops,
		.codec_ops = &meson_amvdec_codec_h264_multi_ops,
		.tee_format = AMVDEC_TEE_FW_H264_MULTI,
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	}, {
		.pixfmt = V4L2_PIX_FMT_MPEG2_SLICE,
		.min_buffers = 2,
		.max_buffers = 24,
		.max_width = 1920,
		.max_height = 1088,
		.vdec_ops = &meson_amvdec_1_ops,
		.codec_ops = &meson_amvdec_codec_mpeg12_sl_ops,
		.tee_format = AMVDEC_TEE_FW_MPEG12_MULTI,
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	}, {
		.pixfmt = V4L2_PIX_FMT_HEVC_SLICE,
		.profile_ctrl = V4L2_CID_MPEG_VIDEO_HEVC_PROFILE,
		.default_profile = V4L2_MPEG_VIDEO_HEVC_PROFILE_MAIN,
		.profiles = BIT(V4L2_MPEG_VIDEO_HEVC_PROFILE_MAIN) |
			    BIT(V4L2_MPEG_VIDEO_HEVC_PROFILE_MAIN_10),
		.max_bit_depth = 10,
		.min_buffers = 16,
		.max_buffers = 24,
		.max_width = 4096,
		.max_height = 2304,
		.vdec_ops = &meson_amvdec_hevc_ops,
		.codec_ops = &meson_amvdec_codec_hevc_ops,
		.tee_format = AMVDEC_TEE_FW_HEVC_MMU,
		.tee_format_swap = AMVDEC_TEE_FW_HEVC_MMU_SWAP,
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M,
				 V4L2_PIX_FMT_AM21C, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	}, {
		.pixfmt = V4L2_PIX_FMT_VP9_FRAME,
		.profile_ctrl = V4L2_CID_MPEG_VIDEO_VP9_PROFILE,
		.default_profile = V4L2_MPEG_VIDEO_VP9_PROFILE_0,
		.profiles = BIT(V4L2_MPEG_VIDEO_VP9_PROFILE_0) |
			    BIT(V4L2_MPEG_VIDEO_VP9_PROFILE_2),
		.max_bit_depth = 10,
		.min_buffers = 16,
		.max_buffers = 24,
		.max_width = 3840,
		.max_height = 2160,
		.vdec_ops = &meson_amvdec_hevc_ops,
		.codec_ops = &meson_amvdec_codec_vp9_ops,
		.tee_format = AMVDEC_TEE_FW_VP9_MMU,
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M,
				 V4L2_PIX_FMT_AM21C, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	}, {
		.pixfmt = V4L2_PIX_FMT_AV1_FRAME,
		.profile_ctrl = V4L2_CID_MPEG_VIDEO_AV1_PROFILE,
		.default_profile = V4L2_MPEG_VIDEO_AV1_PROFILE_MAIN,
		.profiles = BIT(V4L2_MPEG_VIDEO_AV1_PROFILE_MAIN),
		.level_ctrl = V4L2_CID_MPEG_VIDEO_AV1_LEVEL,
		.default_level = V4L2_MPEG_VIDEO_AV1_LEVEL_5_1,
		.max_level = V4L2_MPEG_VIDEO_AV1_LEVEL_5_1,
		.max_bit_depth = 10,
		.min_buffers = 10,
		.max_buffers = 16,
		.max_width = 4096,
		.max_height = 2304,
		.vdec_ops = &meson_amvdec_hevc_ops,
		.codec_ops = &meson_amvdec_codec_av1_ops,
		.tee_format = AMVDEC_TEE_FW_AV1_MMU,
		.pixfmts_cap = { V4L2_PIX_FMT_NV12M,
				 V4L2_PIX_FMT_AM21C, 0 },
		.flags = V4L2_FMT_FLAG_COMPRESSED,
	},
};

const struct amvdec_platform meson_amvdec_platform_gxbb = {
	.formats = amvdec_formats_gxbb,
	.num_formats = ARRAY_SIZE(amvdec_formats_gxbb),
	.revision = AMVDEC_REVISION_GXBB,
};

const struct amvdec_platform meson_amvdec_platform_gxl = {
	.formats = amvdec_formats_gxl,
	.num_formats = ARRAY_SIZE(amvdec_formats_gxl),
	.revision = AMVDEC_REVISION_GXL,
};

const struct amvdec_platform meson_amvdec_platform_gxlx = {
	.formats = amvdec_formats_gxlx,
	.num_formats = ARRAY_SIZE(amvdec_formats_gxlx),
	.revision = AMVDEC_REVISION_GXLX,
};

const struct amvdec_platform meson_amvdec_platform_gxm = {
	.formats = amvdec_formats_gxm,
	.num_formats = ARRAY_SIZE(amvdec_formats_gxm),
	.revision = AMVDEC_REVISION_GXM,
};

const struct amvdec_platform meson_amvdec_platform_g12a = {
	.formats = amvdec_formats_g12a,
	.num_formats = ARRAY_SIZE(amvdec_formats_g12a),
	.revision = AMVDEC_REVISION_G12A,
};

const struct amvdec_platform meson_amvdec_platform_sm1 = {
	.formats = amvdec_formats_sm1,
	.num_formats = ARRAY_SIZE(amvdec_formats_sm1),
	.revision = AMVDEC_REVISION_SM1,
};

const struct amvdec_platform meson_amvdec_platform_s4 = {
	.formats = amvdec_formats_s4,
	.num_formats = ARRAY_SIZE(amvdec_formats_s4),
	.revision = AMVDEC_REVISION_S4,
};

MODULE_FIRMWARE("amrisc/amrisc_vc1.bin");
MODULE_FIRMWARE("meson/vdec/g12a_h264_multi.bin");
MODULE_FIRMWARE("meson/vdec/g12a_hevc_mmu.bin");
MODULE_FIRMWARE("meson/vdec/g12a_vp9.bin");
MODULE_FIRMWARE("meson/vdec/gxl_h264_multi.bin");
MODULE_FIRMWARE("meson/vdec/gxl_hevc.bin");
MODULE_FIRMWARE("meson/vdec/gxl_vp9.bin");
MODULE_FIRMWARE("meson/vdec/gxl_mpeg12_multi.bin");
MODULE_FIRMWARE("meson/vdec/gxm_h264_multi.bin");
MODULE_FIRMWARE("meson/vdec/sm1_h264_multi.bin");
MODULE_FIRMWARE("meson/vdec/sm1_hevc_mmu.bin");
MODULE_FIRMWARE("meson/vdec/sm1_vp9_mmu.bin");
