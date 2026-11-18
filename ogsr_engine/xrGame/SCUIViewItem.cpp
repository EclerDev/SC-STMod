#include "stdafx.h"
#include "SCUIViewItem.h"
#include "ui/UIDialogWnd.h"
#include "ui/UIStatic.h"
#include "Container.h"
#include <sstream>
#include <iomanip>
#include <xrstring.h>
#include "SC_UI.h"
#include "string_table.h"
#include "Actor.h"
#include "inventory_item.h"
#include "Artifact.h"
#include "ui/UIScrollBar.h"
#include "ui/UIScrollView.h"
#include "physic_item.h"
#include "InventoryBox.h"
#include "inventory_item_object.h"
#include "ui/UIWindow.h"
#include "Inventory.h"
#include "ui/UIButton.h"

#define ITEM_BIG_INFO "ui_sc_test_wnd.xml"
#define UI_CONTAINER_CELL_1 "ui_sc_item_art_cell.xml"
#define UI_CONTAINER_CELL_2 "ui_sc_item_art_cell_2.xml"

LPCSTR _imm_infection_name[] = {"radiation_infection", "biological_infection", "psi_infection", "temperature_infection", "cold_infection"};

LPCSTR _imm_char_names[] = {
    "char_jivuchest",           "char_temperature",   "char_gorenie",           "char_blast_defence", "char_power",          "char_weight",         "char_bio_v",
    "char_psi_defence",         "char_react_on_elec", "char_health_v",          "char_power_v",       "char_bullet_defence", "char_wound_v",        "char_wound_defence",
    "char_radiation_v",         "char_run_speed",     "char_move_speed",        "char_fire_defence",  "char_recoil",         "char_mutant_defence", "char_react_on_mutant",
    "char_electro_defence",     "char_heal_power",    "char_bio_defence",       "char_react_on_chem", "char_stoykost",       "char_perioud_heal",   "char_react_on_fire",
    "char_temperature_defence", "char_psi_defence",   "char_radiation_defence", "char_pokachivanie"};

CUIItemContainerInfo::CUIItemContainerInfo()
{
    m_need_reinit = false;
    m_need_update_scroll = true;

    Init();

    Hide();
};

CUIItemContainerInfo::~CUIItemContainerInfo()
{
    ClearCommonInfo();
    ClearContainerInfo();
    ClearInfectionInfo();
    ClearFinalCharInfo();
    ClearArtCells();
    ClearArtCells2();
    m_active_cell = nullptr;
    active_item = nullptr;
    owner = nullptr;
    m_is_offer_cells_show = false;
};

void CUIItemContainerInfo::Init()
{
    CUIXml uiXml;
    bool xml_result = uiXml.Init(CONFIG_PATH, UI_PATH, ITEM_BIG_INFO);
    R_ASSERT3(xml_result, " file parsing error ", uiXml.m_xml_file_name);

    CUIXmlInit xml_init;

    xml_init.InitWindow(uiXml, "main", 0, this);

    AttachChild(&UI_back);
    xml_init.InitStatic(uiXml, "back", 0, &UI_back);

    AttachChild(&UI_item_name);
    xml_init.InitStatic(uiXml, "item_name", 0, &UI_item_name);

    AttachChild(&m_stats_scroll_back);
    xml_init.InitStatic(uiXml, "stats_scroll_back", 0, &m_stats_scroll_back);

    m_stats_scroll = xr_new<CUIScrollView>();
    UI_back.AttachChild(m_stats_scroll);
    m_stats_scroll->SetAutoDelete(true);
    xml_init.InitScrollView(uiXml, "stats_scroll", 0, m_stats_scroll);

    // Общая информация об предмете
    auto* common_group = xr_new<CUIItemInfoCommonGroup>();
    common_group->Init(uiXml, "common_group", 0);
    common_group->SetAutoDelete(true);

    UI_main_group.AddGroup(EItemInfoCommonGroup, common_group);
    m_stats_scroll->AddWindow(common_group, true);

    common_group->AddRow(uiXml, "item_common_static", EItemInfoCommonRank, "rank", "newbie");
    common_group->AddRow(uiXml, "item_common_static", EItemInfoCommonClass, "class", "Bag");
    common_group->AddRow(uiXml, "item_common_static", EItemInfoCommonWeight, "weight", "1.0");
    common_group->AddRow(uiXml, "item_common_static", EItemInfoCommonOwner, "owner", "name");

    // Общая информация о контейнер
    auto* container_group = xr_new<CUIIteminfoContainerGroup>();
    container_group->Init(uiXml, "container_group", 0);
    container_group->SetAutoDelete(true);

    UI_main_group.AddGroup(EItemInfoContainerGroup, container_group);
    m_stats_scroll->AddWindow(container_group, true);

    container_group->AddRow(uiXml, "item_common_static", EItemInfoContainerType, "type", "bag");
    container_group->AddRow(uiXml, "item_common_static", EItemInfoContainerDefence, "defence", "100%");
    container_group->AddRow(uiXml, "item_common_static", EItemInfoContainerEffect, "effecty", "100%");
    container_group->AddRow(uiXml, "item_common_static", EItemInfoContainerSlots, "slots", "0");

    // Информация о заражениях, которые защищает контейнер. Так как он может и не иметь защиты, то на момент инита создадим только саму группу
    auto* infection_group = xr_new<CUIItemInfoInfectionGroup>();
    infection_group->Init(uiXml, "infection_group", 0);
    infection_group->SetAutoDelete(true);
    infection_group->Show(false);

    UI_main_group.AddGroup(EItemInfoContainerInfectionGroup, infection_group);
    m_stats_scroll->AddWindow(infection_group, true);

    // Информация о характеристиках контейнера. Так как он может и не иметь характеристик, то на момент инита создадим только саму группу
    auto* char_group = xr_new<CUIItemInfoCharGroup>();
    char_group->Init(uiXml, "char_group", 0);
    char_group->SetAutoDelete(true);
    char_group->Show(false);

    UI_main_group.AddGroup(EItemInfoContainerCharGroup, char_group);
    m_stats_scroll->AddWindow(char_group, true);
};

bool CUIItemContainerInfo::OnMouse(float x, float y, EUIMessages mouse_action)
{
    CUIWindow::OnMouse(x, y, mouse_action);
    return true;

    if (mouse_action == WINDOW_LBUTTON_DOWN)
    {
        CUIItemContainerArtCell* art_cell = smart_cast<CUIItemContainerArtCell*>(GetCurrentMouseHandler());
        if (art_cell)
            return true;

        CUIitemContainerCellOffer* offer_cell = smart_cast<CUIitemContainerCellOffer*>(GetCurrentMouseHandler());
        if (offer_cell)
            return true;


        auto it_b = UI_art_cells_2.begin();
        auto it_e = UI_art_cells_2.end();
        auto it = it_b;

        for (; it != it_e; ++it)
        {
            CUIitemContainerCellOffer* cell = *it;
            if (!cell)
                continue;

            cell->Show(false);
        }
        return true;
    }

    
    return true;
}

void CUIItemContainerInfo::SetCommonInfo(CSCArtefactContainer* item)
{
    // Заместо созданных сейчас данных будут читаться данные контейнера, но его пока нет
    auto wnd = UI_main_group.GetGroup(EItemInfoCommonGroup);
    CUIItemInfoCommonGroup* group = smart_cast<CUIItemInfoCommonGroup*>(wnd);

    CUIXml uiXml;
    bool result = uiXml.Init(CONFIG_PATH, UI_PATH, ITEM_BIG_INFO);
    R_ASSERT3(result, "file parsing error", uiXml.m_xml_file_name);

    shared_str item_name = ""; // item->Name();
    shared_str rank = item->GetItemRank();
    shared_str cls = item->GetItemClass().c_str();
    float weight = item->Weight();
    shared_str owner_name = Actor()->Name();

    UI_item_name.SetText(item_name.c_str());

    LPCSTR rank_str = rank.c_str();
    if (rank_str)
    {
        auto* rank_row = group->GetRow(EItemInfoCommonRank);
        if (!rank_row)
        {
            rank_row = group->AddRow(uiXml, "item_common_static", EItemInfoCommonRank, "rank", rank_str);
        }

        // Позже здесь создадим строку, если ее нет, но пока ничегно не делаем
        rank_row->SetName(*CStringTable().translate("sc_st_rank_name"));
        rank_row->SetValue(rank_str);
    }

    LPCSTR cls_str = cls.c_str();
    if (cls_str)
    {
        auto* cls_row = group->GetRow(EItemInfoCommonClass);
        if (!cls_row)
        {
            cls_row = group->AddRow(uiXml, "item_common_static", EItemInfoCommonClass, "class", cls_str);
        }
        // Позже здесь создадим строку, если ее нет, но пока ничегно не делаем
        cls_row->SetName(*CStringTable().translate("sc_st_class_name"));
        cls_row->SetValue(cls_str);
    }

    if (weight)
    {
        shared_str str = ValueToString(weight);
        auto* weight_row = group->GetRow(EItemInfoCommonWeight);
        if (!weight_row)
        {
            weight_row = group->AddRow(uiXml, "item_common_static", EItemInfoCommonWeight, "weight", str.c_str());
        }
        // Позже здесь создадим строку, если ее нет, но пока ничегно не делаем
        weight_row->SetName(*CStringTable().translate("sc_st_weight_name"));
        weight_row->SetValue(str.c_str());
    }

    LPCSTR owner_str = owner_name.c_str();
    if (owner_str)
    {
        auto* owner_row = group->GetRow(EItemInfoCommonOwner);
        if (!owner_row)
        {
            owner_row = group->AddRow(uiXml, "item_common_static", EItemInfoCommonOwner, "owner", owner_str);
        }
        // Позже здесь создадим строку, если ее нет, но пока ничегно не делаем
        owner_row->SetName(*CStringTable().translate("sc_st_owner_name"));
        owner_row->SetValue(owner_str);
    }

    if (group->GetGroupSize() > 0)
    {
        group->Show(true);
        m_stats_scroll->ForceUpdate();
    }
}

void CUIItemContainerInfo::ClearCommonInfo()
{
    CUIWindow* wnd = UI_main_group.GetGroup(EItemInfoCommonGroup);
    if (!wnd)
    {
        Msg("CUIItemContainerInfo::ClearCommonInfo: common group is nullptr");
        return;
    }

    CUIItemInfoCommonGroup* group = smart_cast<CUIItemInfoCommonGroup*>(wnd);
    if (group)
        group->ClearAllRows();

    wnd->Show(false);
}

void CUIItemContainerInfo::SetContainerInfo(CSCArtefactContainer* item)
{
    // контейнера пока нет, так что пока просто создаем заглушку
    CUIWindow* wnd = UI_main_group.GetGroup(EItemInfoContainerGroup);
    if (!wnd)
        return;

    CUIIteminfoContainerGroup* group = smart_cast<CUIIteminfoContainerGroup*>(wnd);
    if (!group)
        return;

    shared_str subclass = item->GetItemSubClass();
    const auto& defence = item->GetContainerDefence();
    const auto& effect = item->GetContainerEffective();
    const auto& slots = item->GetContainerArtSlots();

    CUIXml uiXml;
    bool result = uiXml.Init(CONFIG_PATH, UI_PATH, ITEM_BIG_INFO);
    R_ASSERT3(result, "file parsing error", uiXml.m_xml_file_name);

    LPCSTR subclass_str = subclass.c_str();
    if (subclass_str)
    {
        auto* type_row = group->GetRow(EItemInfoContainerType);
        if (!type_row)
        {
            type_row = group->AddRow(uiXml, "item_common_static", EItemInfoContainerType, "type", subclass_str);
        }
        type_row->SetName(*CStringTable().translate("sc_st_subclass_name"));
        type_row->SetValue(subclass_str);
    }

    if (defence)
    {
        auto* defence_row = group->GetRow(EItemInfoContainerDefence);
        shared_str str = ValueToString(defence);
        if (!defence_row)
        {
            defence_row = group->AddRow(uiXml, "item_common_static", EItemInfoContainerDefence, "defence", str.c_str());
        }
        defence_row->SetName(*CStringTable().translate("sc_st_cont_defence"));
        defence_row->SetValue(str.c_str());
    }

    if (effect)
    {
        auto* effect_row = group->GetRow(EItemInfoContainerEffect);
        shared_str str = ValueToString(effect);
        if (!effect_row)
        {
            effect_row = group->AddRow(uiXml, "item_common_static", EItemInfoContainerEffect, "effect", str.c_str());
        }
        effect_row->SetName(*CStringTable().translate("sc_st_cont_effect"));
        effect_row->SetValue(str.c_str());
    }

    if (slots)
    {
        auto* slots_row = group->GetRow(EItemInfoContainerSlots);
        shared_str str = ValueToString(slots);
        if (!slots_row)
        {
            slots_row = group->AddRow(uiXml, "item_common_static", EItemInfoContainerSlots, "slots", str.c_str());
        }
        slots_row->SetName(*CStringTable().translate("sc_st_cont_slots"));
        slots_row->SetValue(str.c_str());
    }

    if (group->GetGroupSize() > 0)
    {
        group->Show(true);
        m_stats_scroll->ForceUpdate();
    }
}

void CUIItemContainerInfo::ClearContainerInfo()
{
    CUIWindow* wnd = UI_main_group.GetGroup(EItemInfoContainerGroup);
    if (!wnd)
    {
        Msg("CUIItemContainerInfo::ClearContainerInfo: container group is nullptr");
        return;
    }

    CUIIteminfoContainerGroup* group = smart_cast<CUIIteminfoContainerGroup*>(wnd);
    if (group)
        group->ClearAllRows();
    wnd->Show(false);
}

void CUIItemContainerInfo::SetInfectionInfo(CSCArtefactContainer* item)
{
    CUIWindow* wnd = UI_main_group.GetGroup(EItemInfoContainerInfectionGroup);
    if (!wnd)
    {
        Msg("CUIItemContainerInfo::SetInfectionDefence: infection group is nullptr");
        return;
    }

    CUIItemInfoInfectionGroup* group = smart_cast<CUIItemInfoInfectionGroup*>(wnd);
    if (!group)
        return;

    if (group)
        group->Show(true);

    CUIXml uiXml;
    bool result = uiXml.Init(CONFIG_PATH, UI_PATH, ITEM_BIG_INFO);
    R_ASSERT3(result, "file parsing error", uiXml.m_xml_file_name);

    for (int i = ERadiation_inf; i < EInfectionMax; ++i)
    {
        EInfection type = static_cast<EInfection>(i);
        const float* pValue = item->GetInfection(type);
        if (!pValue)
            continue;

        shared_str str = ValueToString(*pValue);

        auto* row = group->GetRow(type);
        if (!row)
        {
            row = group->AddRow(uiXml, "infection_static", type, _imm_infection_name[i], str.c_str());
        }
        row->SetName(*CStringTable().translate(_imm_infection_name[i]));
        row->SetValue(str.c_str());
    }

    if (group->GetGroupSize() > 0)
    {
        group->Show(true);
        m_stats_scroll->ForceUpdate();
    }
}

void CUIItemContainerInfo::ClearInfectionInfo()
{
    CUIWindow* wnd = UI_main_group.GetGroup(EItemInfoContainerInfectionGroup);
    if (!wnd)
    {
        Msg("CUIItemContainerInfo::ClearInfectionDefence: infection group is nullptr");
        return;
    }
    CUIItemInfoInfectionGroup* group = smart_cast<CUIItemInfoInfectionGroup*>(wnd);
    if (group)
        group->ClearAllRows();
    wnd->Show(false);
}

void CUIItemContainerInfo::SetFinalCharInfo(CSCArtefactContainer* item)
{
    CUIWindow* wnd = UI_main_group.GetGroup(EItemInfoContainerCharGroup);
    if (!wnd)
    {
        Msg("CUIItemContainerInfo::SetFinalChar: char group is nullptr");
        return;
    }
    CUIItemInfoCharGroup* group = smart_cast<CUIItemInfoCharGroup*>(wnd);
    if (!group)
        return;

    if (group)
        group->Show(true);

    CUIXml uiXml;
    bool result = uiXml.Init(CONFIG_PATH, UI_PATH, ITEM_BIG_INFO);
    R_ASSERT3(result, "file parsing error", uiXml.m_xml_file_name);

    for (int i = EJivuchest; i < EItemCharMax; ++i)
    {
        EItemChar type = static_cast<EItemChar>(i);
        const float* value = item->GetChar(type);
        if (!value)
            continue;

        shared_str str = ValueToString(*value);

        auto* row = group->GetRow(type);
        if (!row)
        {
            row = group->AddRow(uiXml, "static_char", type, _imm_char_names[i], str.c_str());
        }
        row->SetName(*CStringTable().translate(_imm_char_names[i]));
        row->SetValue(str.c_str());
    }

    if (group->GetGroupSize() > 0)
    {
        group->Show(true);
        m_stats_scroll->ForceUpdate();
    }
}

void CUIItemContainerInfo::ClearFinalCharInfo()
{
    CUIWindow* wnd = UI_main_group.GetGroup(EItemInfoContainerCharGroup);
    if (!wnd)
    {
        Msg("CUIItemContainerInfo::ClearFinalChar: char group is nullptr");
        return;
    }
    CUIItemInfoCharGroup* group = smart_cast<CUIItemInfoCharGroup*>(wnd);
    if (group)
        group->ClearAllRows();
    wnd->Show(false);
}


void CUIItemContainerInfo::SetArtCells(CSCArtefactContainer* item)
{
    if (!item)
        return;

    for (u32 i = 0; i < u32(item->GetContainerArtSlots()); ++i)
    {
        CUIItemContainerArtCell* cell = xr_new<CUIItemContainerArtCell>();
        cell->SetAutoDelete(true);
        AttachChild(cell);
        cell->Init();

        Fvector2 wnd_size = cell->GetWndSize();
        Fvector2 wnd_pos = cell->GetWndPos();
        
        cell->SetWndPos(Fvector2(wnd_pos.x + m_art_cell_x, wnd_pos.y));

        m_art_cell_x += wnd_size.x + 2.0f;

        if (i < item->GetSize())
        {
            auto info = item->GetArtefactInfo(i);
            cell->SetArtefact(info);
        }

        UI_art_cells.push_back(cell);
    }
}

void CUIItemContainerInfo::ClearArtCells() 
{
    
    auto it_b = UI_art_cells.begin();
    auto it_e = UI_art_cells.end();
    auto it = it_b;

    for (; it != it_e; ++it)
    {
        CUIItemContainerArtCell* cell = *it;
        if (!cell)
            continue;
        cell->RemoveArtefact();
        cell->DetachFromParent();
    }

    m_art_cell_x = 0.f;
    UI_art_cells.clear();
    
}

void CUIItemContainerInfo::SetArtCells2()
{
    auto inventory_owner = smart_cast<CInventoryOwner*>(Actor());
    if (!inventory_owner)
        return;

    int i = 0;

    if (m_active_cell && m_active_cell->HasItem())
    {
        CUIitemContainerCellOffer* offer_cell = xr_new<CUIitemContainerCellOffer>();
        offer_cell->SetAutoDelete(true);
        AttachChild(offer_cell);
        offer_cell->Init();
        offer_cell->Show(false);

        Fvector2 wnd_size = offer_cell->GetWndSize();
        Fvector2 wnd_pos = offer_cell->GetWndPos();

        UI_art_cells_2.push_back(offer_cell);
        offer_cell->SetNullCell();
        m_art_offer_cell_x += wnd_size.x + 5.0f;

        ++i;
    }

    for (const auto& it : inventory_owner->inventory().m_all)
    {
        CArtefact* art = smart_cast<CArtefact*>(it);
        if (!art)
            continue;

        CUIitemContainerCellOffer* offer_cell = xr_new<CUIitemContainerCellOffer>();
        offer_cell->SetAutoDelete(true);
        AttachChild(offer_cell);
        offer_cell->Init();
        offer_cell->Show(false);

        Fvector2 wnd_size = offer_cell->GetWndSize();
        Fvector2 wnd_pos = offer_cell->GetWndPos();

        UI_art_cells_2.push_back(offer_cell);

        SArtefactInfo info;
        info.section = art->cNameSect();
        info.obj_id = art->ID();

        offer_cell->PrepareCell(info);
        offer_cell->SetWndPos(Fvector2(wnd_pos.x + m_art_offer_cell_x, wnd_pos.y));

        m_art_offer_cell_x += wnd_size.x + 5.0f;
        ++i;
    }
}

void CUIItemContainerInfo::ClearArtCells2()
{
    auto it_b = UI_art_cells_2.begin();
    auto it_e = UI_art_cells_2.end();
    auto it = it_b;

    for (; it != it_e; ++it)
    {
        CUIitemContainerCellOffer* cell = *it;
        if (!cell)
            continue;

        cell->SetNullCell();
        cell->DetachFromParent();
    }

    m_art_offer_cell_x = 0.f;
    UI_art_cells_2.clear();
}
// Временно добавил обьект на который нажали
void CUIItemContainerInfo::Show(CSCItemContainer* item)
{
    inherited::Show();

    if (!owner)
        owner = smart_cast<CActor*>(Level().CurrentEntity());

    if (!item)
    {
        Msg("CUIItemContainerInfo::Show item is not exist");
        return;
    }

    active_item = smart_cast<CSCArtefactContainer*>(item);


    SetCommonInfo(active_item);
    SetContainerInfo(active_item);
    SetInfectionInfo(active_item);
    SetFinalCharInfo(active_item);
    SetArtCells(active_item);
    SetArtCells2();


    if (m_need_reinit)
    {
        Init();
        m_need_reinit = false;
    }
    if (m_need_update_scroll)
    {
        m_stats_scroll->ForceUpdate();
        m_need_update_scroll = false;
    }
}





void CUIItemContainerInfo::Hide()
{
    ClearCommonInfo();
    ClearContainerInfo();
    ClearInfectionInfo();
    ClearFinalCharInfo();
    ClearArtCells();
    ClearArtCells2();

    m_is_offer_cells_show = false;
    active_item = nullptr;
    m_active_cell = nullptr;
    inherited::Hide();
}

void CUIItemContainerInfo::Draw() 
{ 
    CUIWindow::Draw(); 

    if (m_need_reinit)
    {
        m_need_reinit = false;
        ReinitCells();


    }
}

void CUIItemContainerInfo::ReinitCells() 
{ 
    auto inventory_owner = smart_cast<CInventoryOwner*>(Actor());
    if (!inventory_owner)
        return;

    ClearArtCells2();
    SetArtCells2();
    m_active_cell = nullptr;
}



void CUIItemContainerInfo::SendMessage(CUIWindow* pWnd, s16 msg, void* pData)
{
    if (msg == CONTAINER_INFO_ART_CELL_CLICK)
    {
        auto art_cell = smart_cast<CUIItemContainerArtCell*>(pWnd);
        if (art_cell)
        {
            m_active_cell = art_cell;

            OnArtCellClick();
        }
    }
    if (msg == CONTAINER_INFO_OFFER_CELL_CLICK)
    {
        auto offer_cell = smart_cast<CUIitemContainerCellOffer*>(pWnd);
        if (offer_cell)
            OnOfferCellClick(offer_cell);
    }

    if (msg == WINDOW_LBUTTON_DOWN && m_is_offer_cells_show)
    {
        m_active_cell = nullptr;
        m_is_offer_cells_show = false;
        ClearArtCells2();
    }

    inherited::SendMessage(pWnd, msg, pData);
}



void CUIItemContainerInfo::OnArtCellClick()
{
    if (UI_art_cells_2.empty())
        return;

    auto it_b = UI_art_cells_2.begin();
    auto it_e = UI_art_cells_2.end();

    auto it = it_b;
    if (m_active_cell->HasItem())
        auto it = it_b + 1;


    for (; it != it_e; ++it)
    {
        CUIitemContainerCellOffer* cell = *it;
        if (!cell)
            continue;

        cell->Show(!cell->IsShown());
    }

    m_is_offer_cells_show = true;
}

void CUIItemContainerInfo::OnOfferCellClick(CUIitemContainerCellOffer* offer_cell)
{
    if (!offer_cell)
    {
        Msg("CUIItemContainerInfo::OnOfferCellClick: No offer item");
        return;
    }

    if (!active_item)
    {
        Msg("CUIItemContainerInfo::onOfferCellClick: No active item!");
        return;
    }

    if (!m_active_cell)
    {
        Msg("CUIItemContainerInfo::onOfferCellClick: No active cell!");
        return;
    }

    //Замена артефакта
    if (offer_cell->HasItem() && m_active_cell->HasItem())
    {
        SArtefactInfo* offer_info = offer_cell->GetArtefact();
        SArtefactInfo* cell_info = m_active_cell->GetArtefact();

        active_item->RemoveItem(*cell_info);
        active_item->PutItem(*offer_info);
        m_active_cell->SetArtefact(*offer_info);
        //Msg("CUIItemContainerInfo::onOfferCellClick: Offer and cell has item");
    }
    //Установка артефакта
    else if (offer_cell->HasItem() && !m_active_cell->HasItem())
    {
        SArtefactInfo* offer_info = offer_cell->GetArtefact();
        active_item->PutItem(*offer_info);
        m_active_cell->SetArtefact(*offer_info);
        //Msg("CUIItemContainerInfo::onOfferCellClick: Offer has item but not cell");
    }
    //Снятие артефакта
    else if (!offer_cell->HasItem() && m_active_cell->HasItem())
    {
        SArtefactInfo* cell_info = m_active_cell->GetArtefact();
        active_item->RemoveItem(*cell_info);
        m_active_cell->RemoveArtefact();
        //Msg("CUIItemContainerInfo::onOfferCellClick: Offer has not item but active cell has");
    }

    m_art_offer_cell_x = 0.f;
    m_need_reinit = true;
}


CUIItemContainerArtCell::CUIItemContainerArtCell() {};

CUIItemContainerArtCell::~CUIItemContainerArtCell() { m_item_info = nullptr; };

void CUIItemContainerArtCell::Init()
{
    CUIXml uiXml;
    bool xml_result = uiXml.Init(CONFIG_PATH, UI_PATH, UI_CONTAINER_CELL_1);
    R_ASSERT3(xml_result, " file parsing error ", uiXml.m_xml_file_name);

    CUIXmlInit xml_init;

    xml_init.InitWindow(uiXml, "main", 0, this);

    AttachChild(&UI_back);
    xml_init.InitStatic(uiXml, "back", 0, &UI_back);

    AttachChild(&UI_corner);
    xml_init.InitStatic(uiXml, "corner", 0, &UI_corner);


    AttachChild(&UI_color_back);
    xml_init.InitStatic(uiXml, "color_back", 0, &UI_color_back);
    UI_color_back.Show(false);

    AttachChild(&UI_item_icon);
    xml_init.InitStatic(uiXml, "item_icon", 0, &UI_item_icon);
    UI_item_icon.Show(false);

    AttachChild(&UI_main_btn);
    xml_init.InitButton(uiXml, "main_btn", 0, &UI_main_btn);
    Register(&UI_main_btn);
    AddCallback(UI_main_btn.WindowName().c_str(), BUTTON_CLICKED, fastdelegate::MakeDelegate(this, &CUIItemContainerArtCell::OnMainButton));


    AttachChild(&UI_up_btn);
    xml_init.InitButton(uiXml, "up_btn", 0, &UI_up_btn);
    UI_up_btn.Show(false);
    Register(&UI_up_btn);
    AddCallback(UI_up_btn.WindowName().c_str(), BUTTON_CLICKED, fastdelegate::MakeDelegate(this, &CUIItemContainerArtCell::OnUpButton));


}

void CUIItemContainerArtCell::OnMainButton(CUIWindow* w, void* d) 
{ 
    GetParent()->SendMessage(this, CONTAINER_INFO_ART_CELL_CLICK);
}

void CUIItemContainerArtCell::OnUpButton(CUIWindow* w, void* d) 
{ 
    GetParent()->SendMessage(this, CONTAINER_INFO_ART_CELL_UP_BTN_CLICK); 
}

void CUIItemContainerArtCell::SendMessage(CUIWindow* pWnd, s16 msg, void* pData) { CUIWndCallback::OnEvent(pWnd, msg, pData); }

void CUIItemContainerArtCell::SetArtefact(SArtefactInfo info)
{
    shared_str section = info.section;
    if (!pSettings->section_exist(section))
        return;

    shared_str tex_name = pSettings->r_string(section, "icon_name");
    m_item_info = &info;
    UI_item_icon.InitTexture(tex_name.c_str());
    UI_item_icon.Show(true);
    UI_up_btn.Show(true);
    UI_main_btn.Enable(true);
}

void CUIItemContainerArtCell::RemoveArtefact()
{
    if (!m_item_info)
        return;

    UI_item_icon.Show(false);
    m_item_info = nullptr;
}


CUIitemContainerCellOffer::CUIitemContainerCellOffer() {};
CUIitemContainerCellOffer::~CUIitemContainerCellOffer() { m_item_info = nullptr; };

void CUIitemContainerCellOffer::Init()
{
    CUIXml uiXml;
    bool xml_result = uiXml.Init(CONFIG_PATH, UI_PATH, UI_CONTAINER_CELL_2);
    R_ASSERT3(xml_result, " file parsing error ", uiXml.m_xml_file_name);

    CUIXmlInit xml_init;

    xml_init.InitWindow(uiXml, "main", 0, this);

    AttachChild(&UI_back);
    xml_init.InitStatic(uiXml, "back", 0, &UI_back);

    AttachChild(&UI_corner);
    xml_init.InitStatic(uiXml, "corner", 0, &UI_corner);

    AttachChild(&UI_color_back);
    xml_init.InitStatic(uiXml, "color_back", 0, &UI_color_back);
    UI_color_back.Show(false);

    AttachChild(&UI_item_icon);
    xml_init.InitStatic(uiXml, "item_icon", 0, &UI_item_icon);
    UI_item_icon.Show(false);

    AttachChild(&UI_btn);
    xml_init.InitButton(uiXml, "main_btn", 0, &UI_btn);
    AddCallback(UI_btn.WindowName().c_str(), BUTTON_CLICKED, fastdelegate::MakeDelegate(this, &CUIitemContainerCellOffer::OnBtn));

}

void CUIitemContainerCellOffer::SendMessage(CUIWindow* pWnd, s16 msg, void* pData) { CUIWndCallback::OnEvent(pWnd, msg, pData); }

void CUIitemContainerCellOffer::SetNullCell()
{   
    m_item_info = nullptr;
    UI_corner.SetColor(15000000);
    UI_color_back.Show(false);
    UI_item_icon.Show(false);
}

void CUIitemContainerCellOffer::PrepareCell(SArtefactInfo info) 
{ 
    shared_str section = info.section;
    if (!pSettings->section_exist(section))
        return;

    shared_str tex_name = pSettings->r_string(section, "icon_name");
    m_item_info= &info;
    UI_item_icon.InitTexture(tex_name.c_str());
    UI_item_icon.Show(true);
}

void CUIitemContainerCellOffer::OnBtn(CUIWindow* w, void* d) { GetParent()->SendMessage(this, CONTAINER_INFO_OFFER_CELL_CLICK); }


