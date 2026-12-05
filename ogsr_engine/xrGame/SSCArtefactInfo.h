#pragma once
#include "stdafx.h"

struct SArtefactInfo
{
    shared_str section = "none";
    float artefact_power = 0.f;
    u8 artefact_upgrade = 0;
    float artefact_cond = 0.0f;
    bool slot_used = false;
    u32 obj_id = -1;
    // Позже добавить сюда другие элементы
};