#include "Characters/BodyPartText.h"

#define LOCTEXT_NAMESPACE "WindlessBodyPart"

FText WindlessBodyPart::GetDisplayName(EBodyPart part)
{
	switch (part)
	{
	case EBodyPart::EBP_Head:     return LOCTEXT("Head", "머리");
	case EBodyPart::EBP_Chest:    return LOCTEXT("Chest", "가슴");
	case EBodyPart::EBP_LeftArm:  return LOCTEXT("LeftArm", "왼팔");
	case EBodyPart::EBP_RightArm: return LOCTEXT("RightArm", "오른팔");
	case EBodyPart::EBP_LeftLeg:  return LOCTEXT("LeftLeg", "왼다리");
	case EBodyPart::EBP_RightLeg: return LOCTEXT("RightLeg", "오른다리");
	default:                      return LOCTEXT("None", "-");
	}
}

#undef LOCTEXT_NAMESPACE