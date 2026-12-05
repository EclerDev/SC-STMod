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
#include "SC_UI_Utils.h"
#include "ui/UIInventoryWnd.h"

#define ITEM_BIG_INFO "ui_sc_test_wnd.xml"
#define UI_CONTAINER_CELL_1 "ui_sc_item_art_cell.xml"
#define UI_CONTAINER_CELL_2 "ui_sc_item_art_cell_2.xml"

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
    //auto* common_group = xr_new<CUIItemInfoGroup>();
    //common_group->Init(uiXml, "common_group", 0);
    //common_group->SetAutoDelete(true);

    //UI_main_group.AddGroup(EItemInfoCommonGroup, common_group);
    //m_stats_scroll->AddWindow(common_group, true);

    //common_group->AddRow(uiXml, "item_common_static", "rank", "newbie");
   // common_group->AddRow(uiXml, "item_common_static", "class", "Bag");
   // common_group->AddRow(uiXml, "item_common_static", "weight", "1.0");
   // common_group->AddRow(uiXml, "item_common_static", "owner", "name");

    // Общая информация о контейнер
    //auto* container_group = xr_new<CUIItemInfoGroup>();
    //container_group->Init(uiXml, "container_group", 0);
    //container_group->SetAutoDelete(true);

    //UI_main_group.AddGroup(EItemInfoContainerGroup, container_group);
    //m_stats_scroll->AddWindow(container_group, true);

   // container_group->AddRow(uiXml, "item_common_static", "type", "bag");
    //container_group->AddRow(uiXml, "item_common_static", "defence", "100%");
    //container_group->AddRow(uiXml, "item_common_static", "effecty", "100%");
    //container_group->AddRow(uiXml, "item_common_static", "slots", "0");

    // Информация о заражениях, которые защищает контейнер. Так как он может и не иметь защиты, то на момент инита создадим только саму группу
    //auto* infection_group = xr_new<CUIItemInfoGroup>();
    //infection_group->Init(uiXml, "infection_group", 0);
    //infection_group->SetAutoDelete(true);
   // infection_group->Show(false);

   // UI_main_group.AddGroup(EItemInfoContainerInfectionGroup, infection_group);
   // m_stats_scroll->AddWindow(infection_group, true);

    //Информация об артефактах
    //auto* artefacts_group = xr_new<CUIItemInfoGroup>();
   // artefacts_group->Init(uiXml, "infection_group", 0);
   // infection_group->SetAutoDelete(true);
   // infection_group->Show(false);

   // UI_main_group.AddGroup(EItemInfoArtefactGroup, artefacts_group);
    //m_stats_scroll->AddWindow(artefacts_group, true);

    // Информация о характеристиках контейнера. Так как он может и не иметь характеристик, то на момент инита создадим только саму группу
   // auto* char_group = xr_new<CUIItemInfoGroup>();
   // char_group->Init(uiXml, "char_group", 0);
   // char_group->SetAutoDelete(true);
   // char_group->Show(false);

   // UI_main_group.AddGroup(EItemInfoContainerCharGroup, char_group);
    //m_stats_scroll->AddWindow(char_group, true);
    
    //Описание предмета, если таковая есть


    
};

void CUIItemContainerInfo::ReinitInfo()
{
    SetCommonInfo(active_item);
    SetArtefactInfo(active_item);

}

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
    CUIXml uiXml;
    bool result = uiXml.Init(CONFIG_PATH, UI_PATH, ITEM_BIG_INFO);
    R_ASSERT3(result, "file parsing error", uiXml.m_xml_file_name);

    auto common_group = xr_new<CUIItemInfoGroup>();
    common_group->Init(uiXml, "common_group", 0);
    common_group->SetAutoDelete(true);


    shared_str item_name = smart_cast<CInventoryItem*>(item)->Name();
    shared_str rank = item->GetItemRank();
    shared_str cls = item->GetItemClass().c_str();
    float weight = item->Weight();
    shared_str owner_name = Actor()->Name();

    UI_item_name.SetText(item_name.c_str());

    LPCSTR rank_str = rank.c_str();
    if (rank_str)
    {
        auto* rank_row = common_group->AddRow(uiXml, "common_group");

        // Позже здесь создадим строку, если ее нет, но пока ничегно не делаем
        rank_row->SetName(*CStringTable().translate("sc_st_rank_name"));

        string256 buff;
        xr_sprintf(buff, "sc_%s", rank_str);
        rank_str = buff;

        rank_row->SetValue(*CStringTable().translate(rank_str));
        rank_row->SetNameColor(GRAY_COLOR);

        Rank rank = ParseRank(item->m_ItemRank);
        rank_row->SetValueColor(GetRankColor(rank));
    }

    LPCSTR cls_str = cls.c_str();
    if (cls_str)
    {
        auto* cls_row = common_group->AddRow(uiXml, "item_common_static", "class", cls_str);
        // Позже здесь создадим строку, если ее нет, но пока ничегно не делаем
        cls_row->SetName(*CStringTable().translate("sc_st_class_name"));
        cls_row->SetNameColor(GRAY_COLOR);
        cls_row->SetValue(cls_str);
        cls_row->SetValueColor(GRAY_COLOR);
    }

    if (weight)
    {
        shared_str str = ValueToString(weight).c_str();
        auto* weight_row = common_group->AddRow(uiXml, "item_common_static", "weight", str.c_str());
        // Позже здесь создадим строку, если ее нет, но пока ничегно не делаем
        weight_row->SetName(*CStringTable().translate("sc_st_weight_name"));
        weight_row->SetValue(str.c_str());
        weight_row->SetNameColor(GRAY_COLOR);
        weight_row->SetValueColor(GRAY_COLOR);
    }

    LPCSTR owner_str = owner_name.c_str();
    if (owner_str)
    {
        auto* owner_row = common_group->AddRow(uiXml, "item_common_static", "owner", owner_str);
        // Позже здесь создадим строку, если ее нет, но пока ничегно не делаем
        owner_row->SetName(*CStringTable().translate("sc_st_owner_name"));
        owner_row->SetValue(owner_str);
        owner_row->SetNameColor(GRAY_COLOR);
        owner_row->SetValueColor(WHITE_COLOR);
    }

    if (common_group->GetGroupSize() > 0)
    {
        common_group->Show(true);
        m_stats_scroll->ForceUpdate();
    }

    common_group->RecalculateLayout();
    m_stats_scroll->AddWindow(common_group, true);
}

void CUIItemContainerInfo::ClearCommonInfo()
{
    CUIWindow* wnd = UI_main_group.GetGroup(EItemInfoCommonGroup);
    if (!wnd)
    {
        //Msg("CUIItemContainerInfo::ClearCommonInfo: common group is nullptr");
        return;
    }

    CUIItemInfoGroup* group = smart_cast<CUIItemInfoGroup*>(wnd);
    
    group->ClearAllRows();
    UI_main_group.RemoveGroup(EItemInfoCommonGroup);
    m_stats_scroll->RemoveWindow(wnd);
    wnd->DetachFromParent();
}

void CUIItemContainerInfo::SetContainerInfo(CSCArtefactContainer* item)
{
    CUIXml uiXml;
    bool result = uiXml.Init(CONFIG_PATH, UI_PATH, ITEM_BIG_INFO);
    R_ASSERT3(result, "file parsing error", uiXml.m_xml_file_name);

    CUIItemInfoGroup* group = xr_new<CUIItemInfoGroup>();
    group->Init(uiXml, "common_group", 0);
    group->SetAutoDelete(true);

    shared_str subclass = item->GetItemSubClass();
    const auto& defence = item->GetContainerDefence();
    const auto& effect = item->GetContainerEffective();
    const auto& slots = item->GetContainerArtSlots();

    LPCSTR subclass_str = subclass.c_str();
    if (subclass_str)
    {
        auto* type_row = group->AddRow(uiXml, "item_common_static", "type", subclass_str);
        type_row->SetName(*CStringTable().translate(subclass_str));
        type_row->SetNameColor(GRAY_COLOR);
    }

    if (defence)
    {
        shared_str str = ValueToString(defence).c_str();
        auto* defence_row = group->AddRow(uiXml, "item_common_static", "defence", str.c_str());

        defence_row->SetName(*CStringTable().translate("sc_st_cont_defence"));
        defence_row->SetNameColor(GRAY_COLOR);

        std::string res;
        res += str;
        res+= "%";

        defence_row->SetValue(res.c_str());
        defence_row->SetBackColor(GRAY_COLOR);
    }

    if (effect)
    {
        shared_str str = ValueToString(effect).c_str();
        auto* effect_row = group->AddRow(uiXml, "item_common_static", "effect", str.c_str());

        effect_row->SetName(*CStringTable().translate("sc_st_cont_effect"));
        effect_row->SetNameColor(GRAY_COLOR);


        std::string res;
        res += str;
        res += "%";

        effect_row->SetValue(res.c_str());
    }

    if (slots)
    {
        shared_str str = ValueToString(slots).c_str();
        auto* slots_row = group->AddRow(uiXml, "item_common_static", "slots", str.c_str());

        slots_row->SetName(*CStringTable().translate("sc_st_cont_slots"));
        slots_row->SetNameColor(GRAY_COLOR);

        std::string res;
        res += ValueToString(item->GetSize()).c_str();
        res += "/";
        res += str.c_str();

        slots_row->SetValue(res.c_str());
        slots_row->SetBackColor(subst_alpha(GRAY_COLOR, 60));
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
        //Msg("CUIItemContainerInfo::ClearContainerInfo: container group is nullptr");
        return;
    }

    CUIItemInfoGroup* group = smart_cast<CUIItemInfoGroup*>(wnd);
    group->ClearAllRows();
    UI_main_group.RemoveGroup(EItemInfoContainerGroup);
    m_stats_scroll->RemoveWindow(group);
    group->DetachFromParent();
}

void CUIItemContainerInfo::SetInfectionInfo(CSCArtefactContainer* item)
{
    CUIXml uiXml;
    bool result = uiXml.Init(CONFIG_PATH, UI_PATH, ITEM_BIG_INFO);
    R_ASSERT3(result, "file parsing error", uiXml.m_xml_file_name);

    CUIItemInfoGroup* group = xr_new<CUIItemInfoGroup>();
    group->Init(uiXml, "common_group", 0);
    group->SetAutoDelete(true);

    for (int i = ERadiation_inf; i < EInfectionMax; ++i)
    {
        EInfection type = static_cast<EInfection>(i);
        const float* pValue = item->GetInfection(type);
        if (!pValue)
            continue;

        shared_str str = ValueToString(*pValue).c_str();

        auto* row = group->AddRow(uiXml, "infection_static", _imm_infection_name[i], str.c_str());
        row->SetName(*CStringTable().translate(_imm_infection_name[i]));
        row->SetNameColor(GRAY_COLOR);

        //Пока что просто ноль, потому что артефакты не влияют на итоговую защиту. Так что 0 заражения < максимум защиты
        std::string res;
        res += "%c[green]";
        res += " 0";
        res += "%c[default]";
        res += " /";
        res += str.c_str();

        row->SetValue(res.c_str());
        row->AdjsutHeight();

        if ((i % 2) != 0)
            row->SetBackColor(subst_alpha(GRAY_COLOR, 60));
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
        //Msg("CUIItemContainerInfo::ClearInfectionDefence: infection group is nullptr");
        return;
    }
    CUIItemInfoGroup* group = smart_cast<CUIItemInfoGroup*>(wnd);
    group->ClearAllRows();
    UI_main_group.RemoveGroup(EItemInfoContainerInfectionGroup);
    m_stats_scroll->RemoveWindow(group);
    group->DetachFromParent();
}

void CUIItemContainerInfo::SetFinalCharInfo(CSCArtefactContainer* item)
{
    CUIXml uiXml;
    bool result = uiXml.Init(CONFIG_PATH, UI_PATH, ITEM_BIG_INFO);
    R_ASSERT3(result, "file parsing error", uiXml.m_xml_file_name);

    CUIItemInfoGroup* group = xr_new<CUIItemInfoGroup>();
    group->Init(uiXml, "common_group", 0);
    group->SetAutoDelete(true);


    auto* final_char_str = group->AddRow(uiXml, "static_char");
    final_char_str->SetName(*CStringTable().translate("sc_final_char_string"));
    final_char_str->SetNameColor(GRAY_COLOR);
    final_char_str->SetValue("");

    for (int i = EJivuchest; i < EItemCharMax; ++i)
    {
        EItemChar type = static_cast<EItemChar>(i);
        const float* value = item->GetChar(type);
        if (!value)
            continue;

        shared_str str = ValueToString(*value).c_str();

        auto* row = group->AddRow(uiXml, "static_char", _imm_char_names[i], str.c_str());
        row->SetName(*CStringTable().translate(_imm_char_names[i]));
        row->SetValue(str.c_str());

        if (*value >= 0)
        {
            row->SetNameColor(GREEN_COLOR);
            row->SetValueColor(GREEN_COLOR);
        }
        else
        {
            row->SetNameColor(RED_COLOR);
            row->SetValueColor(RED_COLOR);
        }
        row->AdjsutHeight();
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
        //Msg("CUIItemContainerInfo::ClearFinalChar: char group is nullptr");
        return;
    }
    CUIItemInfoGroup* group = smart_cast<CUIItemInfoGroup*>(wnd);

    group->ClearAllRows();
    UI_main_group.RemoveGroup(EItemInfoContainerCharGroup);
    m_stats_scroll->RemoveWindow(group);
    group->DetachFromParent();
}

void CUIItemContainerInfo::SetArtefactInfo(CSCArtefactContainer* item)
{
    if (!item)
        return;

    if (item->GetSize() <= 0)
        return;

    CUIXml uiXml;
    bool result = uiXml.Init(CONFIG_PATH, UI_PATH, ITEM_BIG_INFO);
    R_ASSERT3(result, "file parsing error", uiXml.m_xml_file_name);

    CUIItemInfoGroup* group = xr_new<CUIItemInfoGroup>();
    group->Init(uiXml, "common_group", 0);
    group->SetAutoDelete(true);

    auto* final_char_str = group->AddRow(uiXml, "static_char");
    final_char_str->SetName(*CStringTable().translate("sc_artefacts_text"));
    final_char_str->SetNameColor(GRAY_COLOR);
    final_char_str->SetValue("");


    for (u32 i = 0; i != item->GetSize(); ++i)
    {
        auto info = item->GetArtefactInfo(i);
        shared_str sec = info.section;

        if (!pSettings->section_exist(sec))
            return;

        shared_str name = *CStringTable().translate(pSettings->r_string(sec, "inv_name"));
        //Пока читаем дефолт ранг, потом будем читать сохранение
        Rank rank = ParseRank(pSettings->r_string(sec, "item_rank"));
        //Позже здесь будем читать также и заточку, состояние

        auto* row = group->AddRow(uiXml, "static_char");
        std::string res;
        res += name.c_str();

        if (info.artefact_upgrade > 0)
        {
            res += " | +";
            res += ValueToString(static_cast<int>(info.artefact_upgrade)).c_str();
        }

        row->SetName(res.c_str());
        std::string value_res;
        value_res += ValueToString(info.artefact_cond * 100).c_str();
        value_res += "%";
        row->SetValue(value_res.c_str());
        

        row->SetNameColor(GetRankColor(rank));
        row->SetValueColor(GetRankColor(rank));
    }
}

void CUIItemContainerInfo::ClearArtefactInfo()
{
    CUIWindow* wnd = UI_main_group.GetGroup(EItemInfoArtefactGroup);
    if (!wnd)
    {
        //Msg("CUIItemContainerInfo::ClearArtefactInfo: artefact group is nullptr");
        return;
    }
    CUIItemInfoGroup* group = smart_cast<CUIItemInfoGroup*>(wnd);
    
    group->ClearAllRows();
    UI_main_group.RemoveGroup(EItemInfoArtefactGroup);
    m_stats_scroll->RemoveWindow(group);
    group->DetachFromParent();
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
            cell->SetArtefact(item->GetArtefactInfo(i));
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

    for (const auto& it : inventory_owner->inventory().m_all)
    {
        if (it->object().getDestroy())
            continue;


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
        info.artefact_power = art->m_artefact_power;
        info.artefact_cond = art->GetCondition();
        info.artefact_upgrade = art->m_artefact_upgrade;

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
    SetArtefactInfo(active_item);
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
    ClearArtefactInfo();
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

        SetCommonInfo(active_item);
        SetContainerInfo(active_item);
        SetArtefactInfo(active_item);
        
        m_stats_scroll->ForceUpdate();
    }
}

void CUIItemContainerInfo::ReinitCells() 
{ 
    auto inventory_owner = smart_cast<CInventoryOwner*>(Actor());
    if (!inventory_owner)
        return;
    ClearArtefactInfo();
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

    if (msg == STATIC_FOCUS_RECEIVED)
    {
        auto art_cell = smart_cast<CUIItemContainerArtCell*>(pWnd);
        auto offer_cell = smart_cast<CUIitemContainerCellOffer*>(pWnd);

        CUIInventoryWnd* inv_wnd = smart_cast<CUIInventoryWnd*>(GetParent());

        if (art_cell && art_cell->GetArtefact())
            inv_wnd->UI_small_info_box.ShowByInfo(art_cell->GetArtefact());
        else if (offer_cell && offer_cell->GetArtefact())
            inv_wnd->UI_small_info_box.ShowByInfo(offer_cell->GetArtefact());

        inv_wnd->UI_small_info_box.BringAllToTop();

    }
    else if (msg == STATIC_FOCUS_LOST)
    {
        auto art_cell = smart_cast<CUIItemContainerArtCell*>(pWnd);
        auto offer_cell = smart_cast<CUIitemContainerCellOffer*>(pWnd);
          
        CUIInventoryWnd* inv_wnd = smart_cast<CUIInventoryWnd*>(GetParent());

        if (art_cell || offer_cell)
          inv_wnd->UI_small_info_box.Hide();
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
    if (!m_active_cell->HasItem())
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
    if (!offer_cell || !active_item || !m_active_cell)
        return;

    bool offer_has_item = offer_cell->HasItem();
    bool cell_has_item = m_active_cell->HasItem();

    //замена артефакта
    if (offer_has_item && cell_has_item)
    {
        SArtefactInfo offer_info = *offer_cell->GetArtefact();
        SArtefactInfo cell_info = *m_active_cell->GetArtefact();

        if (!active_item->RemoveItem(cell_info))
        {
            Msg("CUIItemContainerInfo::OnOfferCellClick: Offer and Cell: Remove cell info was falsed");
            return;
        }
            

        if (!active_item->PutItem(offer_info))
        {
            Msg("CUIItemContainerInfo::OnOfferCellClick: Offer and Cell: Put offer was falled");
            active_item->PutItem(cell_info);
            return;
        }

        m_active_cell->SetArtefact(offer_info);
    }
    else if (offer_has_item && !cell_has_item)
    {
        SArtefactInfo offer_info = *offer_cell->GetArtefact();

        if (!active_item->PutItem(offer_info))
        {
            Msg("CUIItemContainerInfo::OnOfferCellClick: Offer only: Put offer was falled");
            return;
        }
           

        m_active_cell->SetArtefact(offer_info);
    }
    else if (!offer_has_item && cell_has_item)
    {
        SArtefactInfo cell_info = *m_active_cell->GetArtefact();

        if (!active_item->RemoveItem(cell_info))
        {
            Msg("CUIItemContainerInfo::OnOfferCellClick: Cell only: Remove cell was faield");
            return;
        }
            

        m_active_cell->RemoveArtefact();
    }

    m_art_offer_cell_x = 0.f;
    m_need_reinit = true;
}


CUIItemContainerArtCell::CUIItemContainerArtCell() {};

CUIItemContainerArtCell::~CUIItemContainerArtCell() {};

void CUIItemContainerArtCell::Init()
{
    CUIXml uiXml;
    bool xml_result = uiXml.Init(CONFIG_PATH, UI_PATH, UI_CONTAINER_CELL_1);
    R_ASSERT3(xml_result, " file parsing error ", uiXml.m_xml_file_name);

    CUIXmlInit xml_init;

    xml_init.InitWindow(uiXml, "main", 0, this);

    AttachChild(&UI_back);
    xml_init.InitStatic(uiXml, "back", 0, &UI_back);
    Register(&UI_back);
    AddCallback(UI_back.WindowName().c_str(), STATIC_FOCUS_RECEIVED, fastdelegate::MakeDelegate(this, &CUIItemContainerArtCell::OnCellFocus));
    AddCallback(UI_back.WindowName().c_str(), STATIC_FOCUS_LOST, fastdelegate::MakeDelegate(this, &CUIItemContainerArtCell::OnCellFocusLost));

    AttachChild(&UI_color_back);
    xml_init.InitStatic(uiXml, "color_back", 0, &UI_color_back);
    UI_color_back.Show(false);

    AttachChild(&UI_corner);
    xml_init.InitStatic(uiXml, "corner", 0, &UI_corner);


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

void CUIItemContainerArtCell::OnCellFocus(CUIWindow* w, void* d) 
{ GetParent()->SendMessage(this, STATIC_FOCUS_RECEIVED); }

void CUIItemContainerArtCell::OnCellFocusLost(CUIWindow* w, void* d) 
{ 
    GetParent()->SendMessage(this, STATIC_FOCUS_LOST); 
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

void CUIItemContainerArtCell::SetArtefact(const SArtefactInfo& info)
{
    m_item_info = info;
    m_has_item = true;

    shared_str tex_name = pSettings->r_string(info.section, "icon_name");

    Rank rank = ParseRank(pSettings->r_string(info.section, "item_rank"));
    u32 color = GetRankColor(rank);

    UI_item_icon.InitTexture(tex_name.c_str());
    UI_item_icon.Show(true);
    UI_up_btn.Show(true);
    UI_corner.Show(true);
    UI_color_back.Show(true);

    UI_corner.SetColor(color);
    UI_color_back.SetColor(subst_alpha(color, 25));
}

void CUIItemContainerArtCell::RemoveArtefact()
{   
    m_has_item = false;
    UI_item_icon.Show(false);
    UI_up_btn.Show(false);
    UI_corner.SetColor(GRAY_COLOR);
    UI_color_back.Show(false);
}


CUIitemContainerCellOffer::CUIitemContainerCellOffer() {};
CUIitemContainerCellOffer::~CUIitemContainerCellOffer() {};

void CUIitemContainerCellOffer::Init()
{
    CUIXml uiXml;
    bool xml_result = uiXml.Init(CONFIG_PATH, UI_PATH, UI_CONTAINER_CELL_2);
    R_ASSERT3(xml_result, " file parsing error ", uiXml.m_xml_file_name);

    CUIXmlInit xml_init;

    xml_init.InitWindow(uiXml, "main", 0, this);

    AttachChild(&UI_back);
    xml_init.InitStatic(uiXml, "back", 0, &UI_back);
    Register(&UI_back);
    AddCallback(UI_back.WindowName().c_str(), STATIC_FOCUS_RECEIVED, fastdelegate::MakeDelegate(this, &CUIitemContainerCellOffer::OnCellFocus));
    AddCallback(UI_back.WindowName().c_str(), STATIC_FOCUS_LOST, fastdelegate::MakeDelegate(this, &CUIitemContainerCellOffer::OnCellFocusLost));

    AttachChild(&UI_color_back);
    xml_init.InitStatic(uiXml, "color_back", 0, &UI_color_back);
    UI_color_back.Show(false);

    AttachChild(&UI_corner);
    xml_init.InitStatic(uiXml, "corner", 0, &UI_corner);

    AttachChild(&UI_item_icon);
    xml_init.InitStatic(uiXml, "item_icon", 0, &UI_item_icon);
    UI_item_icon.Show(false);

    AttachChild(&UI_btn);
    xml_init.InitButton(uiXml, "main_btn", 0, &UI_btn);
    AddCallback(UI_btn.WindowName().c_str(), BUTTON_CLICKED, fastdelegate::MakeDelegate(this, &CUIitemContainerCellOffer::OnBtn));

}

void CUIitemContainerCellOffer::OnCellFocus(CUIWindow* w, void* d)
{
    return;
    GetParent()->SendMessage(this, STATIC_FOCUS_RECEIVED);
}

void CUIitemContainerCellOffer::OnCellFocusLost(CUIWindow* w, void* d)
{
    return;
    GetParent()->SendMessage(this, STATIC_FOCUS_LOST);
}

void CUIitemContainerCellOffer::SendMessage(CUIWindow* pWnd, s16 msg, void* pData) { CUIWndCallback::OnEvent(pWnd, msg, pData); }

void CUIitemContainerCellOffer::SetNullCell()
{   
    m_has_item = false;
    UI_corner.SetColor(GRAY_COLOR);
    UI_color_back.Show(false);
    UI_item_icon.Show(false);
    UI_corner.Show(false);
}

void CUIitemContainerCellOffer::PrepareCell(const SArtefactInfo& info)
{
    if (!pSettings->section_exist(info.section))
        return;

    m_item_info = info;
    m_has_item = true;

    shared_str tex_name = pSettings->r_string(info.section, "icon_name");
    Rank rank = ParseRank(pSettings->r_string(info.section, "item_rank"));
    u32 color = GetRankColor(rank);

    UI_item_icon.InitTexture(tex_name.c_str());
    UI_item_icon.Show(true);
    UI_color_back.Show(true);
    UI_corner.Show(true);

    UI_color_back.SetColor(subst_alpha(color, 25));
    UI_corner.SetColor(color);
}

void CUIitemContainerCellOffer::OnBtn(CUIWindow* w, void* d) { GetParent()->SendMessage(this, CONTAINER_INFO_OFFER_CELL_CLICK); }


