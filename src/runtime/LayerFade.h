#pragma once

#include "config/Settings.h"

#include <algorithm>
#include <cmath>

namespace slacs
{
	struct LayerFade
	{
		float all{ 1.0F };
		float top{ 1.0F };
		bool operator==(const LayerFade&) const = default;

		static LayerFade calculate(const ActorState& actor, Region id, const Settings& settings, double now)
		{
			const auto& region = actor.regions[RegionIndex(id)];
			if (!settings.gradualFade || !settings.overlaysEnabled || region.layers.empty()) return {};
			// Quantize writes to 5% steps. Removal remains the scheduler's job.
			const auto scale = [](double remaining) {
				return static_cast<float>(std::ceil(std::clamp(remaining, 0.0, 1.0) * 20.0) / 20.0);
			};
			LayerFade fade;
			if (actor.timedClearAt && settings.timedClear != TimedClearMode::Disabled) {
				fade.all = scale((*actor.timedClearAt - now) / (settings.timedClearSeconds * 0.2));
			}
			fade.top = settings.naturalDecay ?
				std::min(fade.all, scale(1.0 - region.decayRemainderGameHours / settings.intervalFor(id))) : fade.all;
			return fade;
		}
	};
}
