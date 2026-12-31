#include "uofiles_enums.h"
#include "CUOMapMeter.h"

bool CUOMapMeter::IsTerrainNull( word wTerrainIndex )
{
    switch ( wTerrainIndex )
    {
        case 0x244: //580
            return true;
    }
    return false;
}

bool CUOMapMeter::IsTerrainHole( word wTerrainIndex )
{
    return (wTerrainIndex == TERRAIN_HOLE) || (wTerrainIndex == TERRAIN_HOLE2);
}
