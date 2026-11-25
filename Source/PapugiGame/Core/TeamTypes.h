#pragma once

#include "CoreMinimal.h"
#include "GenericTeamAgentInterface.h"
#include "TeamTypes.generated.h"

UENUM(BlueprintType)
enum class ETeam : uint8
{
	Players = 0,
	Enemies = 1,
	Neutral = 255
};

namespace TeamUtils
{
	inline FGenericTeamId ToGenericTeamId(ETeam Team)
	{
		return FGenericTeamId(static_cast<uint8>(Team));
	}

	inline ETeam FromGenericTeamId(const FGenericTeamId& TeamId)
	{
		return static_cast<ETeam>(TeamId.GetId());
	}
}