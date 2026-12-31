/*
 * @Author: DI JUNKUN
 * @Date: 2026-10-13
 * Copyright (c) 2026 by DI JUNKUN, All Rights Reserved.
 */

#ifndef _PREVIEW_BANDWIDTH_H_
#define _PREVIEW_BANDWIDTH_H_

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

#include <minirtc.h>

namespace crossdesk::gallery {
struct PreviewBandwidthDemand {
  int width = 0;
  int height = 0;
  int fps = 0;  // Zero excludes this stream from the shared budget.
  MiniRtcVideoQuality quality = MiniRtcVideoQualityLow;
  bool foreground = false;

  bool operator==(const PreviewBandwidthDemand& other) const {
    return width == other.width && height == other.height && fps == other.fps &&
           quality == other.quality && foreground == other.foreground;
  }

  int Estimate() const {
    if (fps <= 0) return 0;
    const bool sized = width > 0 && height > 0;
    const auto rates = MiniRtcEstimateVideoBitrate(
        MiniRtcVideoContentTypeScreenContent, quality,
        sized ? width : 0, sized ? height : 0, fps);
    // CrossDesk-Unlimited: reserve 25% over the payload ceiling for RTP and
    // repair, rounded up to the next 50 kbps, with the per-stream ceiling
    // raised from 100 Mbps to 1 Gbps (int64 math avoids overflow at 4K).
    const int64_t demand =
        (int64_t(rates.maximum_bps) * 5 / 4 + 49'999) / 50'000 * 50'000;
    return static_cast<int>(
        std::clamp<int64_t>(demand, 150'000, 1'000'000'000));
  }
};

inline std::vector<int> AllocatePreviewBandwidth(
    const std::vector<PreviewBandwidthDemand>& demands, int budget_bps) {
  // CrossDesk-Unlimited: the shared DeskHub video budget is ignored. Every
  // stream receives its full estimated demand (no weighted max-min capping).
  (void)budget_bps;
  std::vector<int> desired(demands.size(), 0);
  for (std::size_t i = 0; i < demands.size(); ++i)
    desired[i] = demands[i].Estimate();
  return desired;
}

// Compare inputs before querying MiniRTC so an unchanged UI refresh skips
// both bitrate estimation and allocation.
class PreviewBandwidthAllocator {
 public:
  const std::vector<int>& Allocate(
      const std::vector<PreviewBandwidthDemand>& demands, int budget_bps) {
    if (budget_bps_ != budget_bps || demands_ != demands) {
      demands_ = demands;
      budget_bps_ = budget_bps;
      allocations_ = AllocatePreviewBandwidth(demands, budget_bps);
    }
    return allocations_;
  }

 private:
  int budget_bps_ = -1;
  std::vector<PreviewBandwidthDemand> demands_;
  std::vector<int> allocations_;
};
}  // namespace crossdesk::gallery

#endif
