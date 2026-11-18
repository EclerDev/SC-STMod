#pragma once
#include "stdafx.h"

struct SArtefactInfo
{
    shared_str section;
    bool slot_used = false;
    u32 obj_id = -1;
    // Позже добавить сюда другие элементы
};