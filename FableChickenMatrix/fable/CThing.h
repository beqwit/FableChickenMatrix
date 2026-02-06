#pragma once
#include "CTCBase.h"

class CTCGraphicAppearance;

class CThing {
public:
	CTCBase* GetTC(ETCInterfaceType id);
    void SetNewBrain(int brain_def);
	void Kill(bool perform);
};

class CTCGraphicAppearance
{
public:
    void SetAsHighlighted(float width_world_space, float width_screen_space, CRGBAColour* col, bool effect_carried_items, int effect_weapons, int priority, void* key);
    void ClearHighlighted(void* key);
    void SetAlpha(unsigned int alpha);
    void SetColor(CRGBAColour* color, void* key);
    void SetScale(float scale);
    void SetLightingChannel(CThing* channel, bool effect_carried_items, int effect_weapons);
};

struct CreatureAI
{
	int field_0;
	int field_4;
	CCharString* name;
	CCharString* str;
	bool IsPlayer;
	bool Draw;
	bool unk[2];
	int homeBuilding;
	int workBuilding;
};

int GetThingID(char* name);
CThing* __fastcall CreateCreature(int id, CVector* pos, int plr);