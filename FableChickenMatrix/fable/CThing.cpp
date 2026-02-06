#include "CThing.h"
#include "../core.h"

CTCBase* CThing::GetTC(ETCInterfaceType id)
{
    int v29 = id;
    int v5 = CallMethodAndReturn<int, 0x40F020, int, int*>((int)((int)this + 68), &v29);
    if (v5 == *(int*)(this + 72) || *(int*)v5 > id)
        v5 = *(int*)(this + 72);
    return *(CTCBase**)(v5 + 4);
}

void CThing::SetNewBrain(int brain_def)
{
	CallMethod<0x833010, CThing*, int>(this, brain_def);
}

void CThing::Kill(bool perform)
{
    CallMethod<0x4C9B80, CThing*, bool>(this, perform);
}

int GetThingID(char* name)
{
    int id = -1;
    int manager = CallAndReturn<int, 0x44C6B0>();
    if (manager)
    {
        CCharString str(name);
        id = CallMethodAndReturn<int, 0x9AD410, int, CCharString*>(manager, &str);
    }
    return id;
}

CThing* __fastcall CreateCreature(int id, CVector* pos, int plr)
{
    CreatureAI ai = {};
    ai.IsPlayer = false;
    ai.Draw = true;
    ai.unk[0] = true;

    return FASTCallAndReturn<CThing*, 0x833800, int, CVector*, int, CreatureAI*>(id, pos, plr, &ai);
}

void CTCGraphicAppearance::SetAsHighlighted(float width_world_space, float width_screen_space, CRGBAColour* col, bool effect_carried_items, int effect_weapons, int priority, void* key)
{
	CallMethod<0x4C04C0, CTCGraphicAppearance*, float, float, CRGBAColour*, bool, int, int, void*>(this, width_world_space, width_screen_space, col, effect_carried_items, effect_weapons, priority, key);
}

void CTCGraphicAppearance::SetAlpha(unsigned int alpha)
{
	CallMethod<0x4BFAC0, CTCGraphicAppearance*, unsigned int>(this, alpha);
}

void CTCGraphicAppearance::ClearHighlighted(void* key)
{
	CallMethod<0x4BFFC0, CTCGraphicAppearance*, void*>(this, key);
}

void CTCGraphicAppearance::SetScale(float scale)
{
	CallMethod<0x4BFA50, CTCGraphicAppearance*, float>(this, scale);
}

void CTCGraphicAppearance::SetLightingChannel(CThing* channel, bool effect_carried_items, int effect_weapons)
{
	CallMethod<0x4BFB40, CTCGraphicAppearance*, CThing*, bool, int>(this, channel, effect_carried_items, effect_weapons);
}

void CTCGraphicAppearance::SetColor(CRGBAColour* color, void* key)
{
	CallMethod<0x4C00B0, CTCGraphicAppearance*, CRGBAColour*, void*>(this, color, key);
}