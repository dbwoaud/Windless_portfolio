#include "UI/ViewModel/WindlessViewModel.h"

void UWindlessViewModel::BroadcastAll() const
{
	for (uint8 field = 0; field < GetFieldCount(); ++field)
		onFieldChanged.Broadcast(field);
}
