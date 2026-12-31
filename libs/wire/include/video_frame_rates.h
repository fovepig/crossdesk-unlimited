/*
 * @Author: DI JUNKUN
 * @Date: 2026-11-30
 * Copyright (c) 2026 by DI JUNKUN, All Rights Reserved.
 */

#ifndef _VIDEO_FRAME_RATES_H_
#define _VIDEO_FRAME_RATES_H_

#include <algorithm>
#include <array>
#include <cstdint>

namespace crossdesk {

// CrossDesk-Unlimited: added 165 / 240 / 300 fps tiers after upstream's 144.
// Keep this order in sync with the Slint option lists (stream window video
// settings and DeskHub gallery settings), which map by index.
inline constexpr std::array<int, 7> kVideoFrameRates{30,   60,  120, 144,
                                                    165,  240, 300};

inline bool IsVideoFrameRate(int64_t fps) {
  return std::find(kVideoFrameRates.begin(), kVideoFrameRates.end(), fps) !=
         kVideoFrameRates.end();
}

}  // namespace crossdesk

#endif
