#include "Characters/DamagePipeline.h"

FDamagePipeline& FDamagePipeline::Add(FName stepName, FStep step)
{
	steps.Add({ stepName, MoveTemp(step) });
	return *this;
}

bool FDamagePipeline::Run(FDamageContext& context) const
{
	for (const FNamedStep& entry : steps)
	{
		if (entry.step && entry.step(context) == EDamageStepResult::Reject)
		{
			context.rejectedBy = entry.name;
			return false;
		}
	}

	return true;
}