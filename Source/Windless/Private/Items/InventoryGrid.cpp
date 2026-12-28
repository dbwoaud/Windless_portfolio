#include "Items/InventoryGrid.h"

void FInventoryGrid::Init(int32 inWidth, int32 inHeight)
{
	width = FMath::Max(0, inWidth);
	height = FMath::Max(0, inHeight);
	cells.Init(false, width * height);
}

bool FInventoryGrid::IsInside(int32 x, int32 y) const
{
	return x >= 0 && y >= 0 && x < width && y < height;
}

bool FInventoryGrid::IsOccupied(int32 x, int32 y) const
{
	return !IsInside(x, y) || cells[ToIndex(x, y)];
}

bool FInventoryGrid::CanPlace(int32 x, int32 y, int32 w, int32 h) const
{
	return CanPlaceIgnoring(x, y, w, h, 0, 0, 0, 0);
}

bool FInventoryGrid::CanPlaceIgnoring(int32 x, int32 y, int32 w, int32 h, int32 ignoreX, int32 ignoreY, int32 ignoreW, int32 ignoreH) const
{
	if (x < 0 || y < 0 || x + w > width || y + h > height)
		return false;

	for (int32 cy = y; cy < y + h; ++cy)
	{
		for (int32 cx = x; cx < x + w; ++cx)
		{
			if (!cells[ToIndex(cx, cy)])
				continue;

			const bool bInIgnore = cx >= ignoreX && cx < ignoreX + ignoreW && cy >= ignoreY && cy < ignoreY + ignoreH;
			if (!bInIgnore)
				return false;
		}
	}

	return true;
}

void FInventoryGrid::Fill(int32 x, int32 y, int32 w, int32 h)
{
	SetRect(x, y, w, h, true);
}

void FInventoryGrid::Clear(int32 x, int32 y, int32 w, int32 h)
{
	SetRect(x, y, w, h, false);
}

void FInventoryGrid::SetRect(int32 x, int32 y, int32 w, int32 h, bool bOccupied)
{
	for (int32 cy = y; cy < y + h; ++cy)
	{
		for (int32 cx = x; cx < x + w; ++cx)
		{
			if (IsInside(cx, cy))
				cells[ToIndex(cx, cy)] = bOccupied;
		}
	}
}

bool FInventoryGrid::FindFirstFit(int32 w, int32 h, int32& outX, int32& outY) const
{
	for (int32 y = 0; y < height; ++y) // Y축 우선
	{
		for (int32 x = 0; x < width; ++x) // X축 차순
		{
			if (CanPlace(x, y, w, h))
			{
				outX = x;
				outY = y;
				return true;
			}
		}
	}
	return false;
}

bool FInventoryGrid::FindAutoPlacement(int32 w, int32 h, bool bAllowRotate, int32& outX, int32& outY, bool& bOutRotated) const
{
	if (FindFirstFit(w, h, outX, outY))
	{
		bOutRotated = false;
		return true;
	}

	if (bAllowRotate && w != h && FindFirstFit(h, w, outX, outY))
	{
		bOutRotated = true;
		return true;
	}
	return false;
}

int32 FInventoryGrid::CountFree() const
{
	int32 freeCount = 0;
	for (const bool bOccupied : cells)
	{
		if (!bOccupied)
			++freeCount;
	}
	return freeCount;
}

int32 FInventoryGrid::CountPlacements(int32 w, int32 h, bool bAllowRotate) const
{
	if (w <= 0 || h <= 0)
		return 0;

	FInventoryGrid simulated = *this;
	int32 count = 0, x = 0, y = 0;
	bool bRotated = false;

	while (simulated.FindAutoPlacement(w, h, bAllowRotate, x, y, bRotated))
	{
		simulated.Fill(x, y, bRotated ? h : w, bRotated ? w : h);
		++count;
	}

	return count;
}
